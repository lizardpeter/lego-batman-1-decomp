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
      u8 pad1_0[0x28];
      i32 f_28; // 0x28
      i32 f_2c; // 0x2c
    };
    struct {
      u8 pad2_0[0x30];
      i32 f_30; // 0x30
    };
    struct {
      u8 pad3_0[0x34];
      i32 f_34; // 0x34
    };
  };
} PcFrameStats_vars;
// GLOBAL: LEGOBATMAN 0x009d1054
#ifdef __cplusplus
extern "C"
#endif
    extern PcFrameStats_vars PcFrameStats;
