#pragma once

// Variables of unk_0048eee0.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

// The indexes of a panel's parts among the area's special objects.
struct GizPanelDrawInfo {
  i32 base;        // 0x00
  i32 i4;          // 0x04
  i32 lid;         // 0x08
  i32 handle;      // 0x0c
  i32 animated;    // 0x10
  i32 i14;         // 0x14
  i32 transition;  // 0x18
  i32 state_on;    // 0x1c
  i32 state_off;   // 0x20
  i32 target;      // 0x24
  i32 arm;         // 0x28
  f32 arm_y;       // 0x2c
  f32 arm_z;       // 0x30
  char *use_sfx;   // 0x34
  char *motor_sfx; // 0x38
};
// Made-up name.
// GLOBAL: LEGOBATMAN 0x0093e714
extern GizPanelDrawInfo GizPanelModels[1];
