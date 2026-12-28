#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

typedef struct GRAPPLEROPEPOINT_s {
  nuvec_s pos; // 0x0
  union {
    u8 padc[0x24 - 0xc]; // 0xc
    nuvec_s nrm;         // 0xc
    f32 nx;              // 0xc
    struct {
      u8 pad_c[0x10 - 0xc];
      f32 ny;    // 0x10
      f32 nz;    // 0x14
      u32 color; // 0x18
      f32 u;     // 0x1c
      f32 v;     // 0x20
    };
  };
} GRAPPLEROPEPOINT;
