#pragma once

// Variables of unk_0041d1c0.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

typedef struct Unk_009c58a0_s { // size 0x18
  u8 pad_0[0x18];
} Unk_009c58a0_s;
// GLOBAL: LEGOBATMAN 0x009c58a0
extern Unk_009c58a0_s g_unk009c58a0;

typedef struct Unk_009c5904_s { // size 0x18
  u8 pad_0[0x18];
} Unk_009c5904_s;
// GLOBAL: LEGOBATMAN 0x009c5904
extern Unk_009c5904_s g_unk009c5904;

typedef struct Unk_009c591c_s { // size 0x18
  u8 pad_0[0x18];
} Unk_009c591c_s;
// GLOBAL: LEGOBATMAN 0x009c591c
extern Unk_009c591c_s g_unk009c591c;

typedef struct Unk_009c5934_s { // size 0x18
  u8 pad_0[0x18];
} Unk_009c5934_s;
// GLOBAL: LEGOBATMAN 0x009c5934
extern Unk_009c5934_s g_unk009c5934;

typedef struct PlayPlane_vars { // size 0x90
  u8 pad_0[0x18];
  nuvec_s f_18; // 0x18
  nuvec_s f_24; // 0x24
  nuvec_s f_30; // 0x30
  nuvec_s f_3c; // 0x3c
  nuvec_s f_48; // 0x48
  nuvec_s f_54; // 0x54
  nuvec_s f_60; // 0x60
  nuvec_s f_6c; // 0x6c
  u8 pad_78[0x18];
} PlayPlane_vars;
// GLOBAL: LEGOBATMAN 0x00a96098
extern PlayPlane_vars PlayPlane;
