#include <stdio.h>

//////////////////////////////
// ~geb: .h includes
#include "base.h"
#include "linalg.h"
#include "surface.h"
#include "primitives.h"
#include "obj_loader.h"

//////////////////////////////
// ~geb: thirdparty 
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "thirdparty/stb_image_write.h"

//////////////////////////////
// ~geb: .c includes
#include "base.c"
#include "linalg.c"
#include "surface.c"
#include "primitives.c"
#include "obj_loader.c"

#define WIDTH  512
#define HEIGHT 512
#define ASPECT_RATIO ((f32)WIDTH / (f32)HEIGHT)
#define OPT_FILE_NAME "output.png"

internal void 
print_progress(int current, int total) {
  static int last_percent = -1;
  int percent = (current * 100) / total;
  if (percent != last_percent) {
    printf("\rProgress: %3d%% [", percent);
    int bar_width = 50;
    int filled = (percent * bar_width) / 100;
    for (int i = 0; i < bar_width; i++) {
      if (i < filled) printf("#");
      else printf("-");
    }
    printf("] %d/%d", current, total);
    fflush(stdout);
    last_percent = percent;
  }
}

internal Mesh 
mesh_create_cube(Arena *arena, v3 center, f32 size) {
  Mesh mesh = {0};
  mesh.num_triangles = 12;
  mesh.triangles = arena_push_array(arena, Triangle, mesh.num_triangles);
  
  f32 h = size / 2.0f; 
  
  v3 vtx0 = {center.x - h, center.y - h, center.z - h}; 
  v3 vtx1 = {center.x + h, center.y - h, center.z - h}; 
  v3 vtx2 = {center.x + h, center.y + h, center.z - h}; 
  v3 vtx3 = {center.x - h, center.y + h, center.z - h}; 
  v3 vtx4 = {center.x - h, center.y - h, center.z + h}; 
  v3 vtx5 = {center.x + h, center.y - h, center.z + h}; 
  v3 vtx6 = {center.x + h, center.y + h, center.z + h}; 
  v3 vtx7 = {center.x - h, center.y + h, center.z + h}; 
  
  mesh.triangles[0] = (Triangle){vtx0, vtx2, vtx1};
  mesh.triangles[1] = (Triangle){vtx0, vtx3, vtx2};
  
  mesh.triangles[2] = (Triangle){vtx5, vtx7, vtx4};
  mesh.triangles[3] = (Triangle){vtx5, vtx6, vtx7};
  
  mesh.triangles[4] = (Triangle){vtx4, vtx3, vtx0};
  mesh.triangles[5] = (Triangle){vtx4, vtx7, vtx3};
  
  mesh.triangles[6] = (Triangle){vtx1, vtx6, vtx5};
  mesh.triangles[7] = (Triangle){vtx1, vtx2, vtx6};
  
  mesh.triangles[8] = (Triangle){vtx3, vtx6, vtx2};
  mesh.triangles[9] = (Triangle){vtx3, vtx7, vtx6};

  mesh.triangles[10] = (Triangle){vtx4, vtx1, vtx5};
  mesh.triangles[11] = (Triangle){vtx4, vtx0, vtx1};
  
  return mesh;
}

int main() {
  Arena arena = arena_new(MB(64));
  Surface target = surface_new(&arena, WIDTH, HEIGHT, Format_RGB8);
  
  v3 cam_pos     = {2.0f, 2.3f, 3.3f};
  v3 look_at     = {0.0f, -0.1f, 0.0f};
  v3 cam_forward = normalize(sub(look_at, cam_pos));
  v3 world_up    = {0.0f, 1.0f, 0.0f};
  v3 cam_right   = normalize(cross_v3(cam_forward, world_up));
  v3 cam_up      = cross_v3(cam_right, cam_forward);
  
  f32 fov = 45.0f;
  f32 tan_fov = tanf(fov * 0.5f * 3.14159265f / 180.0f);

  v3 sun_dir  = (v3){1.3,2,1};
  sun_dir = normalize(sun_dir);

  Mesh mesh = mesh_create_cube(&arena,(v3){0,0,0}, 2);
  
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      f32 x_n = (((f32)(x + 0.5f) / WIDTH) * 2.0f - 1.0f) * ASPECT_RATIO * tan_fov;
      f32 y_n = (1.0f - ((f32)(y + 0.5f) / HEIGHT) * 2.0f) * tan_fov;
      
      v3 ray_dir = add(cam_forward, add(mul(cam_right, x_n), mul(cam_up, y_n)));
      ray_dir = normalize(ray_dir);
      
      Ray pixel_ray = {
        .from = cam_pos,
        .to = add(cam_pos, ray_dir)
      };
      
      Ray_Hit hit = ray_vs_mesh(pixel_ray, mesh);
      
      Pixel_RGB8 *pixel = surface_pixel_t(&target, x, y, Pixel_RGB8);

      if (hit.check) {
        v3 norm = ray_at(pixel_ray, hit.t);
        
        pixel->r = (u8)(CLAMP(norm.x, 0.0f, 1.0f) * 255);
        pixel->g = (u8)(CLAMP(norm.y, 0.0f, 1.0f) * 255);
        pixel->b = (u8)(CLAMP(norm.z, 0.0f, 1.0f) * 255);
        pixel->b = (u8)(CLAMP(norm.z, 0.0f, 1.0f) * 255);
      }
    }
    print_progress(y, HEIGHT);
  }
  printf("\n");
  
  //////////////////
  // ~geb: Image dumping
  usize pixel_size = pixel_size_bytes(target.format);
  stbi_write_png(OPT_FILE_NAME, target.width, target.height, pixel_size, target.data, pixel_size * target.width);
  
  arena_delete(&arena);
  
  return 0;
}
