#pragma once

// Variables of doors_unk.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

// GLOBAL: LEGOBATMAN 0x00acb084
extern void *g_unk00acb084;

typedef struct MiniCam_vars { // size 0x540
  char f_0[0x540];            // 0x0
} MiniCam_vars;
// GLOBAL: LEGOBATMAN 0x00acb130
extern MiniCam_vars MiniCam;
