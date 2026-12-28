#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct Blk8 {
  union {
    f32 weight; // 0x0
    i32 f0;     // 0x0
  };
  i32 f1;   // 0x4
  i32 idx;  // 0x8
  i32 next; // 0xc
  i32 a;    // 0x10
  i32 b;    // 0x14
  i32 c;    // 0x18
  i32 d;    // 0x1c
};
