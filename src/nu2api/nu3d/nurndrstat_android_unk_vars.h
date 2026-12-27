#pragma once

// Variables of nurndrstat_android_unk.cpp that other files use or that are one
// object. Names of the form f_<offset> are made up.

#include "../nucore/common.h"

typedef struct Unk_00b111d8_s { // size 0x10
  u8 pad_0[0x10];
} Unk_00b111d8_s;
// GLOBAL: LEGOBATMAN 0x00b111d8
extern Unk_00b111d8_s g_unk00b111d8;

// GLOBAL: LEGOBATMAN 0x02973770
extern char DwaBlockTable[0x400];

typedef struct Unk_029dcc34_s { // size 0xc
  u8 pad_0[0xc];
} Unk_029dcc34_s;
// GLOBAL: LEGOBATMAN 0x029dcc34
extern Unk_029dcc34_s g_unk029dcc34;

typedef struct Unk_029e3dfc_s { // size 0x2584
  u8 pad_0[0x2584];
} Unk_029e3dfc_s;
// GLOBAL: LEGOBATMAN 0x029e3dfc
extern Unk_029e3dfc_s g_unk029e3dfc;

typedef struct Unk_00b0bb00_s { // size 0x520
  u8 pad_0[0x520];
} Unk_00b0bb00_s;
// GLOBAL: LEGOBATMAN 0x00b0bb00
extern Unk_00b0bb00_s g_unk00b0bb00;

typedef struct RenderPostViewportPrefix_vars { // size 0x40
  u8 pad_0[0x30];
  f32 f_30; // 0x30
  f32 f_34; // 0x34
  f32 f_38; // 0x38
  f32 f_3c; // 0x3c
} RenderPostViewportPrefix_vars;
// GLOBAL: LEGOBATMAN 0x009a19e8
extern RenderPostViewportPrefix_vars RenderPostViewportPrefix;
