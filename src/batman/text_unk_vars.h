#pragma once

// Variables of text_unk.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

// GLOBAL: LEGOBATMAN 0x00a96070
extern i32 g_unk00a96070;

typedef struct MainFrameCounters_vars { // size 0x5
  i8 warmup_frame;                      // 0x0
  i8 every_frame;                       // 0x1
  i8 alternate_frame;                   // 0x2
  i8 f_3;                               // 0x3
  i8 fourth_frame;                      // 0x4
} MainFrameCounters_vars;
// GLOBAL: LEGOBATMAN 0x00a96000
extern MainFrameCounters_vars MainFrameCounters;
