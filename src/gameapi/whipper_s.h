#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

typedef struct WHIPPER_s {
  char name[0x10];  // 0x00
  nuvec_s position; // 0x10
  nuvec_s v1c;      // 0x1c
  numtx_s mtx;      // 0x28
  f32 f68;          // 0x68
  u16 angle;        // 0x6c
  u8 b6e;           // 0x6e
  u8 active : 1;    // 0x6f
  u8 visible : 1;   // 0x6f bit 1
  u8 whipped : 1;   // 0x6f bit 2
  u8 in_use : 1;    // 0x6f bit 3
  i16 sfx;          // 0x70
  u8 b72;           // 0x72, 3 = silent
  u8 pad73[0x74 - 0x73];
  f32 f74;           // 0x74
  f32 f78;           // 0x78
  char name7c[0x10]; // 0x7c
  void *p8c;         // 0x8c

} WHIPPER;
