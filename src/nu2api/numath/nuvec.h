#pragma once
// Layout from ref/saga/src/nu2api/numath/nuvec.h.

#include "../nucore/common.h"

typedef struct nuvec_s {
  union {
    struct {
      union {
        f32 x;    // 0x0
        u32 x_0;  // 0x0
        int x_0_; // 0x0
      };
      union {
        f32 y;    // 0x4
        u32 y_4;  // 0x4
        int y_4_; // 0x4
      };
      union {
        f32 z;    // 0x8
        u32 z_8;  // 0x8
        int z_8_; // 0x8
      };
    };
    f32 min[3]; // 0x0
  };
} NUVEC;

f32 NuVecMag(NUVEC *v);
