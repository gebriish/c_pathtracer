#ifndef RAY_H
#define RAY_H

#include "linalg.h"

typedef struct Ray Ray;
struct Ray {
  v3 from;
  v3 to;
};

typedef struct Ray_Hit Ray_Hit;
struct Ray_Hit {
  v3   normal;
  f32  t;
  bool check;
  f32  u, v, w; // baycentric coords
};

typedef struct Triangle Triangle;
struct Triangle {
  v3 vertex0;
  v3 vertex1;
  v3 vertex2;
  v3 normal0;
  v3 normal1;
  v3 normal2;
};

typedef struct Mesh Mesh;
struct Mesh {
  Triangle *triangles;
  usize    num_triangles;
};

internal v3   ray_at(const Ray ray, f32 t);
internal Ray_Hit ray_vs_triangle(const Ray ray, const Triangle tri);
internal Ray_Hit ray_vs_mesh(const Ray ray, const Mesh mesh);

#endif
