#pragma once

// Variables of nulgt_unk.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "nucore/common.h"

// GLOBAL: LEGOBATMAN 0x00b0bab8
extern i32 g_unk00b0bab8[16];

struct Unk007213d0;
typedef struct Unk_029f4018_s { // size 0x404
  i32 PCDisplaySceneList;       // 0x0
  Unk007213d0 *f_4[256];        // 0x4
} Unk_029f4018_s;
// GLOBAL: LEGOBATMAN 0x029f4018
extern Unk_029f4018_s g_unk029f4018;

typedef struct Unk_029ee7f0_s { // size 0x50
  i32 f_0;                      // 0x0
  f32 f_4;                      // 0x4
  f32 f_8;                      // 0x8
  f32 f_c;                      // 0xc
  f32 f_10;                     // 0x10
  u8 pad_14[0x3c];
} Unk_029ee7f0_s;
// GLOBAL: LEGOBATMAN 0x029ee7f0
extern Unk_029ee7f0_s g_unk029ee7f0;

struct DynItem732a40;
struct DynList732a40;
struct Unk71fe90Obj;
typedef struct Unk_029f441c_s { // size 0x90
  union {
    char f_0[144]; // 0x0
    struct {
      u8 pad1_0[0x8];
      DynItem732a40 *f_8; // 0x8
      u8 pad1_c[0x40];
      u32 f_4c;             // 0x4c
      Unk71fe90Obj **f_50;  // 0x50
      DynList732a40 **f_54; // 0x54
      u8 pad1_58[0x8];
      i32 f_60; // 0x60
      u8 pad1_64[0x10];
      unsigned int f_74; // 0x74
      u8 pad1_78[0x4];
      int f_7c; // 0x7c
    };
  };
} Unk_029f441c_s;
// GLOBAL: LEGOBATMAN 0x029f441c
extern Unk_029f441c_s g_unk029f441c;
