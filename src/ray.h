#ifndef RAY_H
#define RAY_H

#include "linalg.h"

typedef struct Ray Ray;
struct Ray {
  v3 from;
  v3 to;
};

typedef struct RayHit RayHit;
struct RayHit {
  v3   normal;
  f32  t;
  bool hit;
};


#endif
