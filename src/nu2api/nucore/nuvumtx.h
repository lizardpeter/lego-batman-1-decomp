#pragma once

// The vector unit's matrix, aligned to 16 bytes (Mac: VuMtx).

#include "common.h"

struct __declspec(align(16)) VuMtx { // size 0x40
  f32 m00, m01, m02, m03;
  f32 m10, m11, m12, m13;
  f32 m20, m21, m22, m23;
  f32 m30, m31, m32, m33;

  void SetTranslation(const struct VuVector &v);
  VuMtx(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i, f32 j,
        f32 k, f32 l, f32 m, f32 n, f32 o, f32 p);
};

inline VuMtx::VuMtx(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h,
                    f32 i, f32 j, f32 k, f32 l, f32 m, f32 n, f32 o, f32 p) {
  m00 = a;
  m01 = b;
  m02 = c;
  m03 = d;
  m10 = e;
  m11 = f;
  m12 = g;
  m13 = h;
  m20 = i;
  m21 = j;
  m22 = k;
  m23 = l;
  m30 = m;
  m31 = n;
  m32 = o;
  m33 = p;
}
