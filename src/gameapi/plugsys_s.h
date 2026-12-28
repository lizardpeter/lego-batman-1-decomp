#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

typedef struct PLUG_s {
  char name[0x10];  // 0x0
  nuvec_s position; // 0x10
  u16 s1c;          // 0x1c
  u16 s1e;          // 0x1e
  u16 s20;          // 0x20
  union {
    u16 s22;    // 0x22
    u8 enabled; // 0x22
    struct {
      u8 pad_22[0x23 - 0x22];
      u8 active_23_0 : 1;  // 0x23:0
      u8 visible_23_1 : 1; // 0x23:1
      u8 plugged_23_2 : 1; // 0x23:2
      u8 unknown_23 : 5;   // 0x23:3
    };
  };
  u16 s24;        // 0x24
  u8 active : 1;  // 0x26:0
  u8 visible : 1; // 0x26:1, bit 1
  u8 plugged : 1; // 0x26:2, bit 2
  u8 b3 : 1;      // 0x26:3, bit 3
  u8 pad_27[0x28 - 0x27];
  i32 i28; // 0x28
  u16 w2c; // 0x2c
  u8 pad_2e[0x3c - 0x2e];
  f32 f3c; // 0x3c
  f32 f40; // 0x40
} PLUG;

typedef struct PLUGSYS_s {
  PLUG *plugs; // 0x00
  i32 count;   // 0x04
} PLUGSYS;
