#pragma once

// Variables of lighting_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

typedef struct LevelLightingData_vars { // size 0x2ec
  union {
    char f_0[748];   // 0x0
    u8 f_0_2[0x2ec]; // 0x0
    struct {
      u8 pad1_0[0xf8];
      f32 LevelLightingAmbient[3]; // 0xf8
    };
  };
} LevelLightingData_vars;
// GLOBAL: LEGOBATMAN 0x00ad08c8
extern LevelLightingData_vars LevelLightingData;
