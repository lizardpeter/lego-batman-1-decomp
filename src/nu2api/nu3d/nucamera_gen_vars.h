#pragma once

// Variables of nucamera_gen.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nucore/common.h"

// GLOBAL: LEGOBATMAN 0x029e3cf0
extern f32 g_unk029e3cf0[16];

typedef struct global_reflect_vars { // size 0x84
  u8 pad_0[0x84];
} global_reflect_vars;
// GLOBAL: LEGOBATMAN 0x029f3390
extern global_reflect_vars global_reflect;

typedef struct Unk_009a6ed0_s { // size 0x40
  u8 pad_0[0x40];
} Unk_009a6ed0_s;
// GLOBAL: LEGOBATMAN 0x009a6ed0
extern Unk_009a6ed0_s g_unk009a6ed0;

typedef struct Unk_009a6f50_s { // size 0x80
  u8 f_0[128];                  // 0x0
} Unk_009a6f50_s;
// GLOBAL: LEGOBATMAN 0x009a6f50
extern Unk_009a6f50_s g_unk009a6f50;

typedef struct Unk_009a7150_s { // size 0x40
  u8 pad_0[0x40];
} Unk_009a7150_s;
// GLOBAL: LEGOBATMAN 0x009a7150
extern Unk_009a7150_s g_unk009a7150;
