#pragma once

// Variables of unk_00734e80.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nucore/common.h"

// GLOBAL: LEGOBATMAN 0x029edb20
extern i32 NuQFntModeStack[16];

// GLOBAL: LEGOBATMAN 0x029f3f38
extern u32 NuQFntMode;

// GLOBAL: LEGOBATMAN 0x029f3f40
extern i32 NuQFntModeStackIndex;

struct DynLight738df0;
typedef struct Unk_029e6380_s { // size 0x88
  union {
    DynLight738df0 *nuspecial_shadow_manager; // 0x0
    void *nuspecial_shadow_manager_2;         // 0x0
  };
  union {
    void *f_4[33]; // 0x4
    struct {
      u8 pad1_4[0x80];
      i32 f_84; // 0x84
    };
  };
} Unk_029e6380_s;
// GLOBAL: LEGOBATMAN 0x029e6380
extern Unk_029e6380_s g_unk029e6380;

struct DynItem732a40;
struct Unk6eaf10;
typedef struct Unk_029f44d0_s { // size 0x44
  union {
    u8 f_0[68]; // 0x0
    struct {
      u8 pad1_0[0x8];
      Unk6eaf10 *f_8; // 0x8
      u8 pad1_c[0x4];
      DynItem732a40 *f_10; // 0x10
      DynItem732a40 *f_14; // 0x14
    };
  };
} Unk_029f44d0_s;
// GLOBAL: LEGOBATMAN 0x029f44d0
extern Unk_029f44d0_s g_unk029f44d0;

// GLOBAL: LEGOBATMAN 0x009696a0
extern u32 g_unk009696a0[4];
