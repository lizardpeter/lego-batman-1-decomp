#pragma once

#include "../nu2api/nucore/common.h"

struct nuvec_s;

// The aligned C++ vector with operators, as in saga-pc's nuvec4.h. The name is made
// up: the original has it as VuVec (nu2api/nucore/nuvuvec.h), still to be merged.
struct __declspec(align(16)) VUVEC4 {
  f32 x, y, z, w;

  VUVEC4() {}
  VUVEC4(const nuvec_s &v);
  f32 Length() const;
  void NormaliseXYZ();
  VUVEC4 &operator*=(f32 s) {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  VUVEC4 &operator/=(f32 s);
  VUVEC4 operator-(const VUVEC4 &o) const;
};
