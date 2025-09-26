#ifndef SURFACE_H
#define SURFACE_H

#include "base.h"

typedef u32 Pixel_Format;
enum {
  Format_RGB8,
  Format_RGBA8,
  Format_RGBAF32,
};

typedef struct Pixel_RGB8 Pixel_RGB8;
struct Pixel_RGB8 {
  u8 r, g, b;
};

typedef struct Pixel_RGBA8 Pixel_RGBA8;
struct Pixel_RGBA8 {
  u8 r, g, b, a;
};

typedef struct Pixel_RGBAF32 Pixel_RGBAF32;
struct Pixel_RGBAF32 {
  f32 r, g, b, a;
};


typedef struct Surface Surface;
struct Surface {
  u8    *data; // row major
  u32   width;
  u32   height;
  Pixel_Format format;
};


internal Surface surface_new(Arena *arena, u32 width, u32 height, Pixel_Format format);
internal usize   pixel_size_bytes(Pixel_Format format);
internal u8     *surface_pixel(Surface *surface, u32 x, u32 y);

#define surface_pixel_t(surface, x, y, type)                   \
_Generic((type){0},                                            \
  Pixel_RGB8: (Pixel_RGB8 *)surface_pixel(surface, x, y),      \
  Pixel_RGBA8: (Pixel_RGBA8 *)surface_pixel(surface, x, y),    \
  Pixel_RGBAF32: (Pixel_RGBAF32 *)surface_pixel(surface, x, y) \
)

#endif 
