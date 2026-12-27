#pragma once

// Variables of arcade_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

typedef struct Unk_00aca448_s { // size 0x8
  union {
    i32 f_0[2];   // 0x0
    u32 f_0_2[2]; // 0x0
    struct {
      i32 f_0_3; // 0x0
      i32 f_4;   // 0x4
    };
  };
} Unk_00aca448_s;
// GLOBAL: LEGOBATMAN 0x00aca448
extern Unk_00aca448_s g_unk00aca448;

struct ARCADE_MODE_s {
  i16 *text;  // 0x0
  u32 target; // 0x4
  u32 flags;  // 0x8
};
// Made-up name.
// GLOBAL: LEGOBATMAN 0x0093f4f0
extern ARCADE_MODE_s ArcadeModes[7];

struct HubArcadeEntry {
  i16 *text; // 0x0
  i8 index;  // 0x4
  u8 count;  // 0x5
};
// GLOBAL: LEGOBATMAN 0x0093f544
extern HubArcadeEntry HubArcadeEntries[5];
