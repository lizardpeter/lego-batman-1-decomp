#pragma once

// Variables of d3dCore.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../../nu2api/nucore/common.h"

// GLOBAL: LEGOBATMAN 0x0094e040
extern u32 PCGraphicsMultisampleTypes[5];

typedef struct Unk_0094e200_s { // size 0x80
  u8 pad_0[0x80];
} Unk_0094e200_s;
// GLOBAL: LEGOBATMAN 0x0094e200
extern Unk_0094e200_s g_unk0094e200;
