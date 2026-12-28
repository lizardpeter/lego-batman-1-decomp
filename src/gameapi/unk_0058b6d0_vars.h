#pragma once

// Variables of unk_0058b6d0.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

typedef struct PCGlobalLightingState_vars { // size 0x78
  union {
    nuvec_s f_0; // 0x0
    struct {
      i32 f_0_2; // 0x0
      i32 f_4;   // 0x4
      i32 f_8;   // 0x8
    };
  };
  union {
    nuvec_s credits_v[6]; // 0xc
    struct {
      nuvec_s credits_v_2; // 0xc
      nuvec_s f_18;        // 0x18
      nuvec_s f_24;        // 0x24
      nuvec_s f_30;        // 0x30
      nuvec_s f_3c;        // 0x3c
      nuvec_s f_48;        // 0x48
    };
  };
  nuvec_s f_54; // 0x54
  nuvec_s f_60; // 0x60
  nuvec_s f_6c; // 0x6c
} PCGlobalLightingState_vars;
// GLOBAL: LEGOBATMAN 0x029f1b40
#ifdef __cplusplus
extern "C"
#endif
    extern PCGlobalLightingState_vars PCGlobalLightingState;
