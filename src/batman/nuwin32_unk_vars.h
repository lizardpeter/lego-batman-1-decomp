#pragma once

// Variables of nuwin32_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

struct HICON__;
typedef struct g_pcWindowClass_vars { // size 0x30
  union {
    u8 f_0[48]; // 0x0
    struct {
      u8 pad1_0[0x1c];
      HICON__ *f_1c; // 0x1c
    };
  };
} g_pcWindowClass_vars;
// GLOBAL: LEGOBATMAN 0x009d1154
extern g_pcWindowClass_vars g_pcWindowClass;

typedef struct PcFrameStats_vars { // size 0x48
  union {
    char f_0[0x48]; // 0x0
    struct {
      i32 scene_gobjs;       // 0x0
      i32 scene_gobjs_drawn; // 0x4
      i32 blank_gobjs_drawn; // 0x8
      i32 geoms_drawn;       // 0xc
      u8 pad_10[0x20 - 0x10];
      i32 opaque_geoms_drawn; // 0x20
      i32 trans_geoms_drawn;  // 0x24
      i32 f_28;               // 0x28
      i32 f_2c;               // 0x2c
    };
    struct {
      u8 pad_0[0x30 - 0x0];
      i32 f_30; // 0x30
    };
    struct {
      u8 pad_0_[0x34 - 0x0];
      i32 f_34; // 0x34
    };
  };
} PcFrameStats_vars;
// GLOBAL: LEGOBATMAN 0x009d1054
#ifdef __cplusplus
extern "C"
#endif
    extern PcFrameStats_vars PcFrameStats;
