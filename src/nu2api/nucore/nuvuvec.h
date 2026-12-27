#pragma once

// The vector unit's four-float vector, aligned to 16 bytes. Names from the Mac
// symbols (VuVec, VuVec_X and the others).

#include "nuvuvectype.h"

struct __declspec(align(16)) VuVec : _vuv_s { // size 0x10
  VuVec();
  VuVec(f32 x, f32 y, f32 z);
  VuVec(f32 x, f32 y, f32 z, f32 w);
  VuVec &operator=(const VuVec &other);
  VuVec &operator+=(const VuVec &other);
  VuVec &operator*=(f32 scale);
  VuVec operator-(const VuVec &other) const;
  VuVec operator*(const VuVec &other) const;
  void Min(const VuVec &other);
  void Max(const VuVec &other);
  VuVec &operator-=(const VuVec &other);
  VuVec operator/(f32 scale) const;
  void Set(f32 x, f32 y, f32 z, f32 w);
  void SetOrigin();
  f32 LengthSq() const;
  f32 Length() const;
};

static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
  output->x = x;
  output->y = y;
  output->z = z;
  output->w = w;
}

inline VuVec::VuVec(f32 x, f32 y, f32 z, f32 w) { VuVecSet(this, x, y, z, w); }
