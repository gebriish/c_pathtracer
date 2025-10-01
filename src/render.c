#include "render.h"
#include <math.h>

internal v3 
random_unit_vector() {
  while (true) {
    v3 p = {
      (f32) random_range_f64(-1, 1),
      (f32) random_range_f64(-1, 1),
      (f32) random_range_f64(-1, 1)
    };

    f32 len_sq = dot(p, p);
    if (len_sq > 1e-160 && len_sq <= 1) { 
      f32 len = (f32) sqrt(len_sq);
      p.x /= len;
      p.y /= len;
      p.z /= len;
      return p;
    }
  }
}

internal v3 
random_on_hemisphere(const v3 normal) {
  v3 unit = random_unit_vector();
  if (dot(unit, normal) > 0.0) {
    return unit;
  }
  else {
    return neg(unit);
  }
}

internal v3 
ray_color(const Ray ray, const World *world, u32 depth) {
  if (depth <= 0) { return (v3) {0}; }
  
  Ray_Hit hit = ray_vs_mesh(ray, world->mesh);
  if (hit.check) {
    v3 point = ray_at(ray, hit.t);
    
    v3 light_dir = normalize(neg(world->sun.direction));
    Ray shadow_ray = {
      .from = add(point, mul(hit.normal, 0.001)),
      .to = add(point, add(mul(hit.normal, 0.001), light_dir))
    };
    
    Ray_Hit shadow_hit = ray_vs_mesh(shadow_ray, world->mesh);
    
    f32 light_intensity = 0.0;
    if (!shadow_hit.check) {
      f32 diffuse = fmaxf(0.0, dot(hit.normal, light_dir));
      light_intensity = diffuse * world->sun.strength;
    }
    
    v3 direct_light = mul(world->sun.color, light_intensity);
    
    v3 direction = random_on_hemisphere(hit.normal);
    Ray refl = {
      .from = add(point, mul(hit.normal, 0.001)),
      .to = add(add(point, mul(hit.normal, 0.001)), direction)
    };
    v3 indirect_light = mul(ray_color(refl, world, depth - 1), 0.5);
    
    return add(direct_light, indirect_light);
  }
  
  v3 unit_direction = normalize(sub(ray.to, ray.from));
  f32 a = 0.5 * (unit_direction.y + 1.0);
  
  v3 white = {1, 1, 1};
  v3 blue = {0.5, 0.7, 1.0};
  return add(mul(white, 1 - a), mul(blue, a));
}


internal v3 
tonemap_aces(v3 color)
{
  const f32 a = 2.51f;
  const f32 b = 0.03f;
  const f32 c = 2.43f;
  const f32 d = 0.59f;
  const f32 e = 0.14f;
  
  v3 result;
  result.x = (color.x * (a * color.x + b)) / (color.x * (c * color.x + d) + e);
  result.y = (color.y * (a * color.y + b)) / (color.y * (c * color.y + d) + e);
  result.z = (color.z * (a * color.z + b)) / (color.z * (c * color.z + d) + e);
  
  return result;
}

internal v3 
gamma_correct(v3 color) {
  v3 result;
  result.x = powf(color.x, 1.0f / 2.2f);
  result.y = powf(color.y, 1.0f / 2.2f);
  result.z = powf(color.z, 1.0f / 2.2f);
  return result;
}
