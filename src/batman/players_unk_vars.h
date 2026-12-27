#pragma once

// Variables of players_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nu2api_types.h"
#include "../nu2api/nucore/common.h"

typedef struct PlayerStart_vars { // size 0x80
  union {
    PLAYERSTARTENTRY f_0[8]; // 0x0
    struct {
      NUVEC *f_0_2; // 0x0
      u8 pad1_4[0x8];
      u8 f_c[116]; // 0xc
    };
  };
} PlayerStart_vars;
// GLOBAL: LEGOBATMAN 0x00ab3710
extern PlayerStart_vars PlayerStart;

typedef struct Unk_00ab399c_s { // size 0x8
  union {
    f32 f_0[2]; // 0x0
    struct {
      f32 f_0_2; // 0x0
      f32 f_4;   // 0x4
    };
  };
} Unk_00ab399c_s;
// GLOBAL: LEGOBATMAN 0x00ab399c
extern Unk_00ab399c_s g_unk00ab399c;

typedef struct Unk_00960694_s { // size 0x8
  u8 pad_0[0x8];
} Unk_00960694_s;
// GLOBAL: LEGOBATMAN 0x00960694
extern Unk_00960694_s g_unk00960694;

// GLOBAL: LEGOBATMAN 0x009607d0
extern f32 g_unk009607d0[4];

// GLOBAL: LEGOBATMAN 0x00960820
extern f32 g_unk00960820[4];
