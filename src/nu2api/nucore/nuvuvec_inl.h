#pragma once

// VuVec's small members, for the files that inline them.

#include "../numath/nufloat.h"
#include "nuvuvec.h"

inline VuVec::VuVec() {}

inline VuVec::VuVec(f32 a, f32 b, f32 c) {
  x = a;
  y = b;
  z = c;
}

inline VuVec &VuVec::operator=(const VuVec &v) {
  x = v.x;
  y = v.y;
  z = v.z;
  w = v.w;
  return *this;
}

inline VuVec &VuVec::operator+=(const VuVec &v) {
  x += v.x;
  y += v.y;
  z += v.z;
  return *this;
}

inline VuVec &VuVec::operator*=(f32 s) {
  x *= s;
  y *= s;
  z *= s;
  return *this;
}

inline VuVec VuVec::operator-(const VuVec &v) const {
  return VuVec(x - v.x, y - v.y, z - v.z);
}

inline f32 VuVec::LengthSq() const { return x * x + y * y + z * z; }

inline f32 VuVec::Length() const { return NuFsqrt(LengthSq()); }
