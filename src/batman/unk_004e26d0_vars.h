#pragma once

// Variables of unk_004e26d0.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

typedef struct Unk_009ccafc_s { // size 0x2
  union {
    short f_0;     // 0x0
    char f_0_2[2]; // 0x0
    struct {
      u8 pad1_0[0x1];
      u8 f_1; // 0x1
    };
  };
} Unk_009ccafc_s;
// GLOBAL: LEGOBATMAN 0x009ccafc
extern Unk_009ccafc_s g_unk009ccafc;
