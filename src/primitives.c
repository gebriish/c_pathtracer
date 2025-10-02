#include "primitives.h"


internal v3 
ray_at(const Ray ray, f32 t)
{
  v3 delta = mul(sub(ray.to, ray.from), t);
  return add(ray.from, delta);
}

internal Ray_Hit
ray_vs_triangle(const Ray ray, const Triangle tri)
{
  Ray_Hit result = {0};
  v3 dir = normalize(sub(ray.to, ray.from));
  v3 edge1 = sub(tri.vertex1, tri.vertex0);
  v3 edge2 = sub(tri.vertex2, tri.vertex0);
  v3 pvec = cross_v3(dir, edge2);
  f32 det = dot(edge1, pvec);

  if (det < EPSILON_F32)  {
    result.check = false;
    return result;
  }

  f32 invDet = 1.0f / det;
  v3 tvec = sub(ray.from, tri.vertex0);
  f32 u = dot(tvec, pvec) * invDet;

  if (u < 0.0f || u > 1.0f) {
    result.check = false;
    return result;
  }

  v3 qvec = cross_v3(tvec, edge1);
  f32 v = dot(dir, qvec) * invDet;

  if (v < 0.0f || u + v > 1.0f) {
    result.check = false;
    return result;
  }

  f32 t = dot(edge2, qvec) * invDet;

  if (t > EPSILON_F32) {
    f32 w = 1.0f - u - v;

    v3 normal = add(
      add(
        mul(tri.normal0, w), 
        mul(tri.normal1, u)
      ), 
      mul(tri.normal2, v)
    );

    result.check = true;
    result.t = t;
    result.u = u;
    result.v = v;
    result.w = w;
    result.normal = normalize(normal);
  } else {
    result.check = false;
  }

  return result;
}


internal Ray_Hit 
ray_vs_mesh(const Ray ray, const Mesh mesh)
{
  if (!mesh.triangles || !mesh.num_triangles) 
    return (Ray_Hit) {0};
    
  Ray_Hit min_hit = {0};
  for (usize i = 0; i < mesh.num_triangles; i++) {
    Ray_Hit hit = ray_vs_triangle(ray, mesh.triangles[i]);
    if (hit.check) {
      if (!min_hit.check) {
        min_hit = hit;
        continue;
      }
      if (hit.t < min_hit.t) {
        min_hit = hit;
      }
    }
  }
  return min_hit;
}
