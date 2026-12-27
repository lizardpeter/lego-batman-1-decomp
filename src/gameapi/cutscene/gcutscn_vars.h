#pragma once

// Variables of gcutscn.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../../nu2api/nucore/common.h"

// GLOBAL: LEGOBATMAN 0x00ad7555
extern u8 CutSceneCameraCTRL;

typedef struct Unk_00ad75f0_s { // size 0x40
  u8 pad_0[0x40];
} Unk_00ad75f0_s;
// GLOBAL: LEGOBATMAN 0x00ad75f0
extern Unk_00ad75f0_s g_unk00ad75f0;
