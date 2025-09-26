#include <stdio.h>

//////////////////////////////
// ~geb: .h includes

#include "base.h"
#include "linalg.h"
#include "surface.h"

//////////////////////////////
// ~geb: thirdparty 
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "thirdparty/stb_image_write.h"

//////////////////////////////
// ~geb: .c includes

#include "base.c"
#include "linalg.c"
#include "surface.c"

#define WIDTH  1280
#define HEIGHT 800
#define ASPECT_RATIO ((f32)WIDTH / (f32)HEIGHT)

internal void 
print_progress(int current, int total) {
  static int last_percent = -1;
  int percent = (current * 100) / total;

  if (percent != last_percent) {
    printf("\rProgress: %3d%% [", percent);
    int bar_width = 50;
    int filled = (percent * bar_width) / 100;

    for (int i = 0; i < bar_width; i++) {
      if (i < filled) printf("█");
      else printf("░");
    }
    printf("] %d/%d", current, total);
    fflush(stdout);
    last_percent = percent;
  }
}

int main() {
  Arena arena = arena_new(MB(128));
  Surface target = surface_new(&arena, WIDTH, HEIGHT, Format_RGB8);

  
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
  
      f32 x_n = ((f32) x / WIDTH) * 2.0 - 1.0;
      f32 y_n = 1.0 - ((f32) y / HEIGHT) * 2.0;

      v3 ray_dir = normalize_v3((v3){x_n * ASPECT_RATIO, y_n, -1.0});

      if (ray_dir.x < 0) { ray_dir.x = 0; }
      if (ray_dir.y < 0) { ray_dir.y = 0; }
      if (ray_dir.z < 0) { ray_dir.z = 0; }

      Pixel_RGB8 *pixel = surface_pixel_t(&target, x, y, Pixel_RGB8);
      pixel->r = (u8)(ray_dir.x * 255);
      pixel->g = (u8)(ray_dir.y * 255);
      pixel->b = (u8)(ray_dir.z * 255);
    }
    print_progress(y, HEIGHT);
  }
  printf("\n");

  usize pixel_size = pixel_size_bytes(target.format);
  stbi_write_png("./output.png", target.width, target.height, 3, target.data, pixel_size * target.width);

  arena_delete(&arena);
}
