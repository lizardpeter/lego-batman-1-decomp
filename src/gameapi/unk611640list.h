#pragma once

#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/nucore/common.h"

struct numtl_s;

struct Unk611640List {
  char pad0[0xc]; // 0x0
  NUMTL **arr;    // 0xc
  i32 count;      // 0x10
  u8 pad_14[0x1a0 - 0x14];
  u8 f1a0; // 0x1a0
};
