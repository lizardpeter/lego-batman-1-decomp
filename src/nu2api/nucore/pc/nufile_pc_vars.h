#pragma once

// Variables of nufile_pc.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../common.h"

typedef struct Unk_00b03970_s { // size 0x168
  u8 pad_0[0x168];
} Unk_00b03970_s;
// GLOBAL: LEGOBATMAN 0x00b03970
extern Unk_00b03970_s g_unk00b03970;

typedef struct g_nuPSFileHandles_vars { // size 0x100
  u8 pad_0[0x100];
} g_nuPSFileHandles_vars;
// GLOBAL: LEGOBATMAN 0x0099f6f0
extern g_nuPSFileHandles_vars g_nuPSFileHandles;
