#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

typedef struct WHIPPER_s {
  char name[0x10];  // 0x0
  nuvec_s position; // 0x10
  union {
    nuvec_s v1c; // 0x1c
    struct {
      u8 pad_1c[0x26 - 0x1c];
      u8 flags_26; // 0x26
    };
  };
  union {
    numtx_s mtx; // 0x28
    struct {
      u8 pad_28[0x2c - 0x28];
      u16 f2c; // 0x2c
    };
  };
  f32 f68;   // 0x68
  u16 angle; // 0x6c
  u8 b6e;    // 0x6e
  union {
    struct {
      u8 active : 1;  // 0x6f:0
      u8 visible : 1; // 0x6f:1, bit 1
      u8 whipped : 1; // 0x6f:2, bit 2
      u8 in_use : 1;  // 0x6f:3, bit 3
    };
    u8 flags; // 0x6f
  };
  i16 sfx; // 0x70
  u8 b72;  // 0x72, 3 = silent
  u8 pad_73[0x74 - 0x73];
  f32 f74;           // 0x74
  f32 f78;           // 0x78
  char name7c[0x10]; // 0x7c
  void *p8c;         // 0x8c
} WHIPPER;
