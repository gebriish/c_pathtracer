#ifndef LINALG_H
#define LINALG_H

#include "base.h"

typedef struct v2 v2;
struct v2 {
  f32 x, y;
};

typedef struct v3 v3;
struct v3 {
  f32 x, y, z;
};

typedef struct v4 v4;
struct v4 {
  f32 x, y, z, w;
};

typedef struct m4 m4;
struct m4 {
  f32 m[16]; // column-major
};

#define PI_F32         3.14159265358979323846f
#define DEG_TO_RAD_F32 (PI_F32 / 180.0f)
#define RAD_TO_DEG_F32 (180.0f / PI_F32)
#define EPSILON_F32    1e-6f

///////////////////////////
// ~geb: 2D vector functions
internal v2 add_v2(v2 a, v2 b);
internal v2 sub_v2(v2 a, v2 b);
internal v2 mul_v2(v2 a, f32 s);
internal v2 div_v2(v2 a, f32 s);
internal v2 neg_v2(v2 a);
internal f32 dot_v2(v2 a, v2 b);
internal f32 length_sq_v2(v2 a);
internal f32 length_v2(v2 a);
internal v2 normalize_v2(v2 a);
internal v2 lerp_v2(v2 a, v2 b, f32 t);
internal v2 reflect_v2(v2 v, v2 n);
internal v2 perp_v2(v2 a);

///////////////////////////
// ~geb: 3D vector functions
internal v3 add_v3(v3 a, v3 b);
internal v3 sub_v3(v3 a, v3 b);
internal v3 mul_v3(v3 a, f32 s);
internal v3 div_v3(v3 a, f32 s);
internal v3 neg_v3(v3 a);
internal f32 dot_v3(v3 a, v3 b);
internal v3 cross_v3(v3 a, v3 b);
internal f32 length_sq_v3(v3 a);
internal f32 length_v3(v3 a);
internal v3 normalize_v3(v3 a);
internal v3 lerp_v3(v3 a, v3 b, f32 t);
internal v3 reflect_v3(v3 v, v3 n);

///////////////////////////
// ~geb: 4D vector functions
internal v4 add_v4(v4 a, v4 b);
internal v4 sub_v4(v4 a, v4 b);
internal v4 mul_v4(v4 a, f32 s);
internal v4 div_v4(v4 a, f32 s);
internal v4 neg_v4(v4 a);
internal f32 dot_v4(v4 a, v4 b);
internal f32 length_sq_v4(v4 a);
internal f32 length_v4(v4 a);
internal v4 normalize_v4(v4 a);
internal v4 lerp_v4(v4 a, v4 b, f32 t);

///////////////////////////
// ~geb: 4x4 matrix functions
internal m4 identity_m4(void);
internal m4 translate_m4(v3 t);
internal m4 scale_m4(v3 s);
internal m4 rotate_x_m4(f32 angle);
internal m4 rotate_y_m4(f32 angle);
internal m4 rotate_z_m4(f32 angle);
internal m4 mul_m4(const m4 *a, const m4 *b);
internal v4 mul_m4v4(const m4 *m, const v4 v);
internal m4 perspective_m4(f32 fovy, f32 aspect, f32 near, f32 far);
internal m4 look_at_m4(v3 eye, v3 center, v3 up);

///////////////////////////
// ~geb: Utility functions
internal f32 degrees_f32(f32 radians);
internal f32 radians_f32(f32 degrees);

#define add(a, b)   \
  _Generic((a),     \
    v2: add_v2,     \
    v3: add_v3,     \
    v4: add_v4      \
  )(a, b)

#define sub(a, b)   \
  _Generic((a),     \
    v2: sub_v2,     \
    v3: sub_v3,     \
    v4: sub_v4      \
  )(a, b)

#define mul(v1, s) \
  _Generic((v1),   \
    v2: mul_v2,    \
    v3: mul_v3,    \
    v4: mul_v4     \
  )(v1, s)

#define div(v1, s) \
  _Generic((v1),   \
    v2: div_v2,    \
    v3: div_v3,    \
    v4: div_v4     \
  )(v1, s)

#define neg(v)   \
  _Generic((v),  \
    v2: neg_v2,  \
    v3: neg_v3,  \
    v4: neg_v4   \
  )(v)

#define dot(a, b)   \
  _Generic((a),     \
    v2: dot_v2,     \
    v3: dot_v3,     \
    v4: dot_v4      \
  )(a, b)

#define length_sq(v)  \
  _Generic((v),       \
    v2: length_sq_v2, \
    v3: length_sq_v3, \
    v4: length_sq_v4  \
  )(v)

#define length(v)  \
  _Generic((v),    \
    v2: length_v2, \
    v3: length_v3, \
    v4: length_v4  \
  )(v)

#define normalize(v)  \
  _Generic((v),       \
    v2: normalize_v2, \
    v3: normalize_v3, \
    v4: normalize_v4  \
  )(v)

#endif
