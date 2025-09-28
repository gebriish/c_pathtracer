#include "linalg.h"
#include <math.h>

internal  v2 
add_v2(v2 a, v2 b) {
  return (v2){a.x + b.x, a.y + b.y};
}

internal  v2 
sub_v2(v2 a, v2 b) {
  return (v2){a.x - b.x, a.y - b.y};
}

internal  v2 
mul_v2(v2 a, f32 s) {
  return (v2){a.x * s, a.y * s};
}

internal  v2 
div_v2(v2 a, f32 s) {
  f32 inv = 1.0f / s;
  return (v2){a.x * inv, a.y * inv};
}

internal  v2 
neg_v2(v2 a) {
  return (v2){-a.x, -a.y};
}

internal  f32 
dot_v2(v2 a, v2 b) {
  return a.x * b.x + a.y * b.y;
}

internal  f32 
length_sq_v2(v2 a) {
  return a.x * a.x + a.y * a.y;
}

internal  f32 
length_v2(v2 a) {
  return sqrtf(length_sq_v2(a));
}

internal  v2 
normalize_v2(v2 a) {
  f32 len = length_v2(a);
  if (len < EPSILON_F32) return (v2){0, 0};
  return div_v2(a, len);
}

internal  v2 
lerp_v2(v2 a, v2 b, f32 t) {
  return add_v2(mul_v2(a, 1.0f - t), mul_v2(b, t));
}

internal  v2 
reflect_v2(v2 v, v2 n) {
  return sub_v2(v, mul_v2(n, 2.0f * dot_v2(v, n)));
}

internal  v2 
perp_v2(v2 a) {
  return (v2){-a.y, a.x};
}

internal  v3 
add_v3(v3 a, v3 b) {
  return (v3){a.x + b.x, a.y + b.y, a.z + b.z};
}

internal  v3 
sub_v3(v3 a, v3 b) {
  return (v3){a.x - b.x, a.y - b.y, a.z - b.z};
}

internal  v3 
mul_v3(v3 a, f32 s) {
  return (v3){a.x * s, a.y * s, a.z * s};
}

internal  v3 
div_v3(v3 a, f32 s) {
  f32 inv = 1.0f / s;
  return (v3){a.x * inv, a.y * inv, a.z * inv};
}

internal  v3 
neg_v3(v3 a) {
  return (v3){-a.x, -a.y, -a.z};
}

internal  f32 
dot_v3(v3 a, v3 b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

internal  v3 
cross_v3(v3 a, v3 b) {
  return (v3){
    a.y * b.z - a.z * b.y,
    a.z * b.x - a.x * b.z,
    a.x * b.y - a.y * b.x
  };
}

internal  f32 
length_sq_v3(v3 a) {
  return a.x * a.x + a.y * a.y + a.z * a.z;
}

internal  f32 
length_v3(v3 a) {
  return sqrtf(length_sq_v3(a));
}

internal  v3 
normalize_v3(v3 a) {
  f32 len = length_v3(a);
  if (len < EPSILON_F32) return (v3){0, 0, 0};
  return div_v3(a, len);
}

internal  v3 
lerp_v3(v3 a, v3 b, f32 t) {
  return add_v3(mul_v3(a, 1.0f - t), mul_v3(b, t));
}

internal  v3 
reflect_v3(v3 v, v3 n) {
  return sub_v3(v, mul_v3(n, 2.0f * dot_v3(v, n)));
}

internal  v4 
add_v4(v4 a, v4 b) {
  return (v4){a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w};
}

internal  v4 
sub_v4(v4 a, v4 b) {
  return (v4){a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w};
}

internal  v4 
mul_v4(v4 a, f32 s) {
  return (v4){a.x * s, a.y * s, a.z * s, a.w * s};
}

internal  v4 
div_v4(v4 a, f32 s) {
  f32 inv = 1.0f / s;
  return (v4){a.x * inv, a.y * inv, a.z * inv, a.w * inv};
}

internal  v4 
neg_v4(v4 a) {
  return (v4){-a.x, -a.y, -a.z, -a.w};
}

internal  f32 
dot_v4(v4 a, v4 b) {
  return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

internal  f32 
length_sq_v4(v4 a) {
  return a.x * a.x + a.y * a.y + a.z * a.z + a.w * a.w;
}

internal  f32 
length_v4(v4 a) {
  return sqrtf(length_sq_v4(a));
}

internal  v4 
normalize_v4(v4 a) {
  f32 len = length_v4(a);
  if (len < EPSILON_F32) return (v4){0, 0, 0, 0};
  return div_v4(a, len);
}

internal  v4 
lerp_v4(v4 a, v4 b, f32 t) {
  return add_v4(mul_v4(a, 1.0f - t), mul_v4(b, t));
}

internal  m4 
identity_m4(void) {
  return (m4){{
    1, 0, 0, 0,
    0, 1, 0, 0,
    0, 0, 1, 0,
    0, 0, 0, 1
  }};
}

internal  m4 
translate_m4(v3 t) {
  return (m4){{
    1, 0, 0, 0,
    0, 1, 0, 0,
    0, 0, 1, 0,
    t.x, t.y, t.z, 1
  }};
}

internal  m4 
scale_m4(v3 s) {
  return (m4){{
    s.x, 0, 0, 0,
    0, s.y, 0, 0,
    0, 0, s.z, 0,
    0, 0, 0, 1
  }};
}

internal  m4 
rotate_x_m4(f32 angle) {
  f32 c = cosf(angle);
  f32 s = sinf(angle);
  return (m4){{
    1, 0, 0, 0,
    0, c, s, 0,
    0, -s, c, 0,
    0, 0, 0, 1
  }};
}

internal  m4 
rotate_y_m4(f32 angle) {
  f32 c = cosf(angle);
  f32 s = sinf(angle);
  return (m4){{
    c, 0, -s, 0,
    0, 1, 0, 0,
    s, 0, c, 0,
    0, 0, 0, 1
  }};
}

internal  m4 
rotate_z_m4(f32 angle) {
  f32 c = cosf(angle);
  f32 s = sinf(angle);
  return (m4){{
    c, s, 0, 0,
    -s, c, 0, 0,
    0, 0, 1, 0,
    0, 0, 0, 1
  }};
}

internal  m4 
mul_m4(const m4 *a, const m4 *b) {
  m4 result = {0};
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      for (int k = 0; k < 4; k++) {
        result.m[i * 4 + j] += a->m[i * 4 + k] * b->m[k * 4 + j];
      }
    }
  }
  return result;
}

internal  v4 
mul_m4v4(const m4 *m, const v4 v) {
  return (v4){
    m->m[0] * v.x + m->m[4] * v.y + m->m[8]  * v.z + m->m[12] * v.w,
    m->m[1] * v.x + m->m[5] * v.y + m->m[9]  * v.z + m->m[13] * v.w,
    m->m[2] * v.x + m->m[6] * v.y + m->m[10] * v.z + m->m[14] * v.w,
    m->m[3] * v.x + m->m[7] * v.y + m->m[11] * v.z + m->m[15] * v.w
  };
}

internal  m4 
perspective_m4(f32 fovy, f32 aspect, f32 near, f32 far) {
  f32 f = 1.0f / tanf(fovy * 0.5f);
  f32 range_inv = 1.0f / (near - far);

  return (m4){{
    f / aspect, 0, 0, 0,
    0, f, 0, 0,
    0, 0, (near + far) * range_inv, -1,
    0, 0, 2.0f * near * far * range_inv, 0
  }};
}

internal  m4 
look_at_m4(v3 eye, v3 center, v3 up) {
  v3 f = normalize_v3(sub_v3(center, eye));
  v3 s = normalize_v3(cross_v3(f, up));
  v3 u = cross_v3(s, f);

  return (m4){{
    s.x, u.x, -f.x, 0,
    s.y, u.y, -f.y, 0,
    s.z, u.z, -f.z, 0,
    -dot_v3(s, eye), -dot_v3(u, eye), dot_v3(f, eye), 1
  }};
}

internal  f32 
degrees_f32(f32 radians) {
  return radians * RAD_TO_DEG_F32;
}

internal  f32 
radians_f32(f32 degrees) {
  return degrees * DEG_TO_RAD_F32;
}
