#pragma once

#include "../nu2api/nucore/common.h"

struct nuvec_s;

// The aligned C++ vector with operators, as in saga-pc's nuvec4.h.
struct __declspec(align(16)) NUVEC4 {
  f32 x, y, z, w;

  NUVEC4() {}
  NUVEC4(const nuvec_s &v);
  f32 Length() const;
  void NormaliseXYZ();
  NUVEC4 &operator*=(f32 s) {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  NUVEC4 &operator/=(f32 s);
  NUVEC4 operator-(const NUVEC4 &o) const;
};
