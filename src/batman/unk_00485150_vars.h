#pragma once

// Variables of unk_00485150.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

typedef struct BombGenerator_PlayerBomb_vars { // size 0x8
  union {
    void *f_0[2]; // 0x0
    struct {
      i32 f_0_2; // 0x0
      i32 f_4;   // 0x4
    };
  };
} BombGenerator_PlayerBomb_vars;
// GLOBAL: LEGOBATMAN 0x009c6234
extern BombGenerator_PlayerBomb_vars BombGenerator_PlayerBomb;
