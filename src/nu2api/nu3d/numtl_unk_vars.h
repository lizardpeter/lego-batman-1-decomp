#pragma once

// Variables of numtl_unk.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../nucore/common.h"

typedef struct Unk_029e6960_s { // size 0x71c0
  u8 pad_0[0x71c0];
} Unk_029e6960_s;
// GLOBAL: LEGOBATMAN 0x029e6960
extern Unk_029e6960_s g_unk029e6960;

typedef struct Unk_00b109a8_s { // size 0x18
  u16 SceneVideoResourcesPC;    // 0x0
  u8 pad_2[0x2];
  void **f_4; // 0x4
  u16 f_8;    // 0x8
  u8 pad_a[0x2];
  void **f_c; // 0xc
  u8 pad_10[0x4];
  i32 *f_14; // 0x14
} Unk_00b109a8_s;
// GLOBAL: LEGOBATMAN 0x00b109a8
extern Unk_00b109a8_s g_unk00b109a8;

// GLOBAL: LEGOBATMAN 0x009a1e70
extern i32 g_unk009a1e70;
