#pragma once

// Variables of charconfig_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

struct CCEntry00621e10;
typedef struct charconfig_vars { // size 0x14
  u8 pad_0[0xc];
  CCEntry00621e10 *f_c; // 0xc
  u32 f_10;             // 0x10
} charconfig_vars;
// GLOBAL: LEGOBATMAN 0x00acb864
extern charconfig_vars charconfig;
