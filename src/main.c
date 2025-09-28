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
mesh_create_demo_scene(Arena *arena) {
  Mesh mesh = {0};
  mesh.num_triangles = 8;
  mesh.triangles = arena_push_array(arena, Triangle, mesh.num_triangles);
  
  mesh.triangles[0] = (Triangle){
    {-1.5f, -1.0f, -2.0f},
    { 1.5f, -1.0f, -2.0f},
    { 0.0f,  1.2f, -2.0f}
  };
  
  mesh.triangles[1] = (Triangle){
    {-0.6f, -0.8f, -0.5f},
    { 0.6f, -0.8f, -2.5f},
    { 0.0f,  0.8f, -1.5f}
  };
  
  mesh.triangles[2] = (Triangle){
    {-1.0f,  0.2f, -0.8f},
    { 1.0f,  0.2f, -0.8f},
    { 0.0f, -0.4f, -2.2f}
  };
  
  mesh.triangles[3] = (Triangle){
    {-0.3f, -0.2f, -0.3f},
    { 0.3f, -0.2f, -0.3f},
    { 0.0f,  0.4f, -0.3f}
  };
  
  mesh.triangles[4] = (Triangle){
    {-0.8f, -0.6f, -0.4f},
    { 0.2f,  0.8f, -0.4f},
    { 0.8f, -0.4f, -2.6f}
  };
  
  mesh.triangles[5] = (Triangle){
    {-0.4f,  0.6f, -1.0f},
    { 0.7f,  0.1f, -1.8f},
    {-0.1f, -0.7f, -1.2f}
  };
  
  mesh.triangles[6] = (Triangle){
    {-1.2f,  0.5f, -1.3f},
    {-0.6f,  0.0f, -0.9f},
    {-0.9f, -0.5f, -1.7f}
  };
  
  mesh.triangles[7] = (Triangle){
    { 0.6f,  0.3f, -0.6f},
    { 1.2f, -0.2f, -1.4f},
    { 0.8f, -0.6f, -1.1f}
  };
  
  return mesh;
}

int main() {
  Arena arena = arena_new(MB(128));
  Surface target = surface_new(&arena, WIDTH, HEIGHT, Format_RGB8);

  v3 cam_pos     = {1.0, 0, 0.1};
  v3 cam_forward = {-1.0,0,-1};
  v3 cam_up      = {0, 1, 0};
  v3 cam_right   = cross_v3(cam_forward, cam_up);

  Mesh mesh = mesh_create_demo_scene(&arena);

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {

      f32 x_n = (((f32)(x + 0.5) / WIDTH) * 2.0 - 1.0) * ASPECT_RATIO;
      f32 y_n = 1.0 - ((f32)(y + 0.5) / HEIGHT) * 2.0;

      v3 ray_dir = add(cam_forward, add(mul(cam_right, x_n), mul(cam_up, y_n)));
      ray_dir = normalize(ray_dir);

      Ray pixel_ray = {
        .from = cam_pos,
        .to = add(cam_pos, ray_dir)
      };

      Ray_Hit hit = ray_vs_mesh(pixel_ray, mesh);
      if (hit.check) {
        f32 u = hit.u;
        f32 v = hit.v;
        f32 w = hit.w;

        v3 norm = {u, v, w};

        Pixel_RGB8 *pixel = surface_pixel_t(&target, x, y, Pixel_RGB8);
        pixel->r = CLAMP(norm.x, 0, 1) * 255;
        pixel->g = CLAMP(norm.y, 0, 1) * 255;
        pixel->b = CLAMP(norm.z, 0, 1) * 255;
      }
    }
    print_progress(y, HEIGHT);
  }
  printf("\n");

  //////////////////
  // ~geb: Image dumping
  usize pixel_size = pixel_size_bytes(target.format);
  stbi_write_png(OPT_FILE_NAME,  target.width, target.height, 3, target.data, pixel_size * target.width);
  
  String8 test_string = str8_lit("hello world");

  LOG_INFO("this is a %.*s string", str8_fmt(test_string));

  arena_delete(&arena);
}
