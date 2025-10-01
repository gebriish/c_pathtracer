#include <stdio.h>

//////////////////////////////
// ~geb: .h includes
#include "base.h"
#include "linalg.h"
#include "surface.h"
#include "primitives.h"
#include "obj_loader.h"
#include "render.h"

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
#include "render.c"

#define WIDTH  1280
#define HEIGHT 720
#define ASPECT_RATIO ((f32)WIDTH / (f32)HEIGHT)
#define OPT_FILE_NAME "output.png"
#define SAMPLES 256
#define MAX_RAY_DEPTH 5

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

int main() {

  Arena arena = arena_new(MB(64));
  Surface target = surface_new(&arena, WIDTH, HEIGHT, Format_RGB8);
  
  v3 cam_pos     = {3.0f, 3.3f, 5.3f};
  v3 look_at     = {0.0f, -0.1f, 0.0f};
  v3 cam_forward = normalize(sub(look_at, cam_pos));
  v3 world_up    = {0.0f, 1.0f, 0.0f};
  v3 cam_right   = normalize(cross_v3(cam_forward, world_up));
  v3 cam_up      = cross_v3(cam_right, cam_forward);
  
  f32 fov = 45.0f;
  f32 tan_fov = tanf(fov * 0.5f * 3.14159265f / 180.0f);

  v3 sun_dir  = (v3){1.3,2,1};
  sun_dir = normalize(sun_dir);

  Mesh mesh = load_mesh_obj(&arena, "model.obj");

  World world = {
    .sun = {
      .direction = {-1, -1, 0.2},
      .color = {1.0, 1.0, 0.95},
      .strength = 1.0               
    },
    .mesh = mesh,
  };
  
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      v3 accumulated_color = {0, 0, 0};

      for (int s = 0; s < SAMPLES; s++) {
        f32 rand_x = (f32)random_range_f64(-0.5, 0.5);
        f32 rand_y = (f32)random_range_f64(-0.5, 0.5);

        f32 x_n = (((f32)(x + 0.5f + rand_x) / WIDTH) * 2.0f - 1.0f) * ASPECT_RATIO * tan_fov;
        f32 y_n = (1.0f - ((f32)(y + 0.5f + rand_y) / HEIGHT) * 2.0f) * tan_fov;

        v3 ray_dir = add(cam_forward, add(mul(cam_right, x_n), mul(cam_up, y_n)));
        ray_dir = normalize(ray_dir);

        Ray pixel_ray = {
          .from = cam_pos,
          .to = add(cam_pos, ray_dir)
        };

        v3 sample_color = ray_color(pixel_ray, &world, MAX_RAY_DEPTH);

        accumulated_color = add(accumulated_color, sample_color);
      }
      accumulated_color = mul(accumulated_color, 1.0f / SAMPLES);
      accumulated_color = tonemap_aces(accumulated_color);

      Pixel_RGB8 *pixel = surface_pixel_t(&target, x, y, Pixel_RGB8);
      pixel->r = (u8)(CLAMP(accumulated_color.x, 0.0f, 1.0) * 255.0f);
      pixel->g = (u8)(CLAMP(accumulated_color.y, 0.0f, 1.0) * 255.0f);
      pixel->b = (u8)(CLAMP(accumulated_color.z, 0.0f, 1.0) * 255.0f);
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
