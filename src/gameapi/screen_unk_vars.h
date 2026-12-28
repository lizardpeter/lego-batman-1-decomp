#pragma once

// Variables of screen_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

typedef struct Unk_00a97d6c_s { // size 0x38
  union {
    u8 f_0; // 0x0
    i32 f0; // 0x0
  };
  f32 FadeSysFade; // 0x4
  f32 f_8;         // 0x8
  u8 pad_c[0x30 - 0xc];
  i32 f_30; // 0x30
  i32 f_34; // 0x34

  i32 SetFade(FADETYPE const &type, u32 frames);
  void SetStage(char stage);
  void Update();
  void Draw();
} Unk_00a97d6c_s;
// GLOBAL: LEGOBATMAN 0x00a97d6c
extern Unk_00a97d6c_s g_unk00a97d6c;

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
