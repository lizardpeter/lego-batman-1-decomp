#pragma once

// Variables of terrain_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

typedef struct Unk_00ab39e8_s { // size 0x108
  u8 pad_0[0x108];
} Unk_00ab39e8_s;
// GLOBAL: LEGOBATMAN 0x00ab39e8
extern Unk_00ab39e8_s g_unk00ab39e8;

typedef struct Unk_00ab39d0_s { // size 0x10
  i32 f_0;                      // 0x0
  f32 f_4;                      // 0x4
  i32 f_8;                      // 0x8
  volatile i32 f_c;             // 0xc
} Unk_00ab39d0_s;
// GLOBAL: LEGOBATMAN 0x00ab39d0
extern Unk_00ab39d0_s g_unk00ab39d0;

// GLOBAL: LEGOBATMAN 0x009608a8
extern volatile i32 g_unk009608a8;
