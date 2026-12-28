#pragma once

// Variables of unk_00431950.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

typedef struct adaptivedifficulty_vars { // size 0xc
  i32 f_0;                               // 0x0
  f32 f_4;                               // 0x4
  f32 time_elapsed;                      // 0x8
} adaptivedifficulty_vars;
// GLOBAL: LEGOBATMAN 0x009c59d4
extern adaptivedifficulty_vars adaptivedifficulty;

typedef struct TempOptions_vars { // size 0x10
  union {
    char f_0[16]; // 0x0
    struct {
      i32 a;                        // 0x0
      u8 f_4;                       // 0x4
      u8 f_5;                       // 0x5
      u8 TempOptions_master_volume; // 0x6
      u8 TempOptions_music_enabled; // 0x7
      i32 c;                        // 0x8
      u8 f_c;                       // 0xc
    };
    struct {
      u8 pad_0[0x4 - 0x0];
      i32 b; // 0x4
      u8 pad_8[0xc - 0x8];
      i32 d; // 0xc
    };
  };
} TempOptions_vars;
// GLOBAL: LEGOBATMAN 0x009c59f0
extern TempOptions_vars TempOptions;
