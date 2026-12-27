#pragma once

// Variables of unk_006f3b70.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api_types.h"
#include "../nucore/common.h"

// GLOBAL: LEGOBATMAN 0x029dcd30
extern i32 NuDebrisFrameVertexCount;

struct PrimStream_s;
struct Unk029dcd34;
// GLOBAL: LEGOBATMAN 0x029dcd34
extern Unk029dcd34 **g_unk029dcd34;

// GLOBAL: LEGOBATMAN 0x029dcd48
extern f32 NuPrimYBias;

// GLOBAL: LEGOBATMAN 0x029dcd54
extern i32 g_unk029dcd54;

typedef struct Unk_029f1920_s { // size 0x20
  u8 pad_0[0x20];
} Unk_029f1920_s;
// GLOBAL: LEGOBATMAN 0x029f1920
extern Unk_029f1920_s g_unk029f1920;

typedef struct g_movieGrabThreads_vars { // size 0x54
  i32 f_0;                               // 0x0
  u8 pad_4[0x50];
} g_movieGrabThreads_vars;
// GLOBAL: LEGOBATMAN 0x029f1ab0
extern g_movieGrabThreads_vars g_movieGrabThreads;

typedef struct vpCurrent_vars { // size 0x40
  union {
    NUVPCURRENT f_0; // 0x0
    struct {
      u8 pad1_0[0x8];
      i32 f_8;           // 0x8
      i32 f_c;           // 0xc
      f32 vpCurrentMinZ; // 0x10
      f32 f_14;          // 0x14
      f32 f_18;          // 0x18
      f32 f_1c;          // 0x1c
      u8 pad1_20[0x10];
      f32 f_30; // 0x30
      f32 f_34; // 0x34
      f32 f_38; // 0x38
      f32 f_3c; // 0x3c
    };
  };
} vpCurrent_vars;
// GLOBAL: LEGOBATMAN 0x029e3ae0
extern vpCurrent_vars vpCurrent;

// GLOBAL: LEGOBATMAN 0x009a1a74
extern f32 NuPrimYScale;

// GLOBAL: LEGOBATMAN 0x009a2080
extern f32 ClipOutcodeMinusOne[4];

// GLOBAL: LEGOBATMAN 0x009a20a0
extern f32 ClipFarLimits[4];
