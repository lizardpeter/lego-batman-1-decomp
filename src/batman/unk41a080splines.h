#pragma once

#include "../nu2api/nucore/common.h"

struct Unk41a080Spline;

struct nugspline_s;
struct Unk41a080Splines {
  u8 pad0[8];                // 0x0
  Unk41a080Spline *spline8;  // 0x8
  u8 padc[0x3c - 0xc];       // 0xc
  Unk41a080Spline *spline3c; // 0x3c
  nugspline_s *outside;      // 0x40
  nugspline_s *inside;       // 0x44
  u8 pad_48[0x60 - 0x48];
  Unk41a080Spline *spline60; // 0x60
};
