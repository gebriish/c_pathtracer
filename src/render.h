#ifndef RENDER_H
#define RENDER_H

#include "base.h"
#include "linalg.h"
#include "primitives.h"

typedef struct OmniLight OmniLight;
struct OmniLight {
  v3 direction;
  v3 color;
  f32 strength;
};

typedef struct World World;
struct World {
  OmniLight sun;
  Mesh mesh; 
};

internal v3 random_unit_vector();
internal v3 random_on_hemisphere(const v3 normal);
internal v3 ray_color(const Ray ray, const World *world, u32 depth);

internal v3 tonemap_aces(v3 color);
internal v3 gamma_correct(v3 color);

#endif
