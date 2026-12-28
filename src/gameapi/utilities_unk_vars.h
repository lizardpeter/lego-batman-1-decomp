#pragma once

// Variables of utilities_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

typedef struct Unk_00ab056c_s { // size 0xc
  union {
    u32 v000[3];    // 0x0
    nuvec_s v000_2; // 0x0
    struct {
      u32 f_0; // 0x0
      u32 f_4; // 0x4
      u32 f_8; // 0x8
    };
    u32 f_0_2; // 0x0
  };
} Unk_00ab056c_s;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern Unk_00ab056c_s g_unk00ab056c;

typedef struct Unk_0095fd58_s { // size 0x4
  u8 pad_0[0x4];
} Unk_0095fd58_s;
// GLOBAL: LEGOBATMAN 0x0095fd58
extern Unk_0095fd58_s g_unk0095fd58;
