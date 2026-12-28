#pragma once

// Variables of unk_00671b30.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

typedef struct HubBlipL_vars { // size 0x20
  union {
    f32 f_0[8]; // 0x0
    struct {
      u8 pad1_0[0x8];
      f32 HubBlipR[2]; // 0x8
      f32 HubBlipU[2]; // 0x10
      f32 HubBlipD[2]; // 0x18
    };
  };
} HubBlipL_vars;
// GLOBAL: LEGOBATMAN 0x00ad29f4
extern HubBlipL_vars HubBlipL;
