#pragma once

// Variables of nusound.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/numath/nuvec.h"

typedef struct Unk_009e7bd8_s { // size 0x3c
  union {
    NUVEC nusound_special_positions[5]; // 0x0
    struct {
      float nusound_special_positions_2[3]; // 0x0
      float f_c[9];                         // 0xc
    };
  };
} Unk_009e7bd8_s;
// GLOBAL: LEGOBATMAN 0x009e7bd8
extern Unk_009e7bd8_s g_unk009e7bd8;
