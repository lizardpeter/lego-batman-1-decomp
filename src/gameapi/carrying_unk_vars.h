#pragma once

// Variables of carrying_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

typedef struct Unk_00ad10e0_s { // size 0x78
  u8 pad_0[0x78];
} Unk_00ad10e0_s;
// GLOBAL: LEGOBATMAN 0x00ad10e0
extern Unk_00ad10e0_s g_unk00ad10e0;

// Something two characters carry together. Names made up.
struct SUPERCARRYSLOT { // size 0x20
  u8 active;            // 0x00
  u8 f_1;               // 0x01
  u8 pad_2[2];
  f32 f_4;                          // 0x04
  struct GameObject_s *carriers[2]; // 0x08
  void *object;                     // 0x10
  NUVEC position;                   // 0x14
};
// GLOBAL: LEGOBATMAN 0x00ad1080
extern SUPERCARRYSLOT g_unk00ad1080[1];
