#include "surface.h"

internal Surface 
surface_new(Arena *arena, u32 width, u32 height, Pixel_Format format)
{
  usize pixel_size = pixel_size_bytes(format);
  if (!pixel_size) { 
    LOG_ERROR("Invalid Pixel Format Size %ud", format);
    return (Surface) {0};
  }

  Surface s = {
    .data = (u8 *) arena_alloc(arena, width * height * pixel_size),
    .width = width,
    .height = height,
    .format = format
  };
  
  if (!s.data) {
    LOG_ERROR("Failed to allocate Surface buffer");
    return (Surface) {0};
  }

  return s;
}


internal usize
pixel_size_bytes(Pixel_Format format)
{
  switch (format) {
    case Format_RGB8    : return sizeof(u8)  * 3;
    case Format_RGBA8   : return sizeof(u8)  * 4;
    case Format_RGBAF32 : return sizeof(f32) * 4;
    default : return 0;
  }
}


internal u8 *
surface_pixel(Surface *surface, u32 x, u32 y)
{
  
  if (x >= surface->width || y >= surface->height) {
    LOG_ERROR("Surface bounds check failed");
    return NULL; 
  }
  
  usize pixel_size   = pixel_size_bytes(surface->format);
  usize linear_index = (x + y * surface->width) * pixel_size;

  return &surface->data[linear_index];
}


