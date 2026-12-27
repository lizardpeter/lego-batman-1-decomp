#pragma once

// Variables of unk_004aed90.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

struct FadeSystem;
// GLOBAL: LEGOBATMAN 0x009cabec
extern FadeSystem *g_unk009cabec;

typedef struct Unk_00a97bac_s { // size 0x8
  union {
    f32 f_0[2]; // 0x0
    struct {
      f32 f_0_2; // 0x0
      f32 f_4;   // 0x4
    };
  };
} Unk_00a97bac_s;
// GLOBAL: LEGOBATMAN 0x00a97bac
extern Unk_00a97bac_s g_unk00a97bac;
