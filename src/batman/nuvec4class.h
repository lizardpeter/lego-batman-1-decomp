#pragma once

#include "../nu2api/nucore/common.h"

struct nuvec_s;

// The aligned C++ vector with operators, as in saga-pc's nuvec4.h. The name is
// made up: the original has it as VuVec (nu2api/nucore/nuvuvec.h), still to be
// merged.
struct __declspec(align(16)) VUVEC4 {
  f32 x; // 0x0
  f32 y; // 0x4
  f32 z; // 0x8
  f32 w; // 0xc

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
  VUVEC4 *Rot(const VUVEC4 *o);
};
