#pragma once

// Variables of screen_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"
#include "fade_unk.h"

// GLOBAL: LEGOBATMAN 0x00a97d6c
extern FadeSystem g_unk00a97d6c;

typedef struct GameFog_vars { // size 0x40
  f32 colour_channels[4];     // 0x0
  f32 f_10;                   // 0x10
  f32 f_14;                   // 0x14
  f32 f_18;                   // 0x18
  union {
    i32 f_1c;   // 0x1c
    u32 colour; // 0x1c
  };
  f32 low_quality_density;            // 0x20
  f32 low_quality_colour_channels[4]; // 0x24
  u32 low_quality_colour;             // 0x34
  f32 f_38;                           // 0x38
  f32 f_3c;                           // 0x3c
} GameFog_vars;
// GLOBAL: LEGOBATMAN 0x00a97ca0
extern GameFog_vars GameFog;
