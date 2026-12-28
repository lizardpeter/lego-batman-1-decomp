#pragma once

// A position on a spline (utilities_unk.cpp).

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct nugspline_s;
struct SPLINEPOS_s { // size 0x20
  union {
    nugspline_s *spline; // 0x0
    void *spline_0;      // 0x0
  };
  i16 segment;        // 0x4
  i8 looping;         // 0x6
  u8 finished;        // 0x7
  f32 distance;       // 0x8
  f32 segment_length; // 0xc
  nuvec_s position;   // 0x10
  f32 along;          // 0x1c
};
