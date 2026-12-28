#pragma once

// Variables of unk_0050bda0.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

typedef struct Unk_009cf3bc_s { // size 0x18
  union {
    char f_0[24]; // 0x0
    struct {
      char tile[16]; // 0x0
      char f_10;     // 0x10
      char f_11;     // 0x11
      char f_12[2];  // 0x12
      f32 f_14;      // 0x14
    };
  };
} Unk_009cf3bc_s;
// GLOBAL: LEGOBATMAN 0x009cf3bc
extern Unk_009cf3bc_s g_unk009cf3bc;
