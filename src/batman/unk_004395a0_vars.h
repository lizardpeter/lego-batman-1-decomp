#pragma once

// Variables of unk_004395a0.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

typedef struct CompletionPointInfo_vars { // size 0x1c
  union {
    i32 f_0[7]; // 0x0
    struct {
      u8 pad1_0[0x14];
      i32 f_14; // 0x14
    };
  };
} CompletionPointInfo_vars;
// GLOBAL: LEGOBATMAN 0x00ab08b4
extern CompletionPointInfo_vars CompletionPointInfo;
