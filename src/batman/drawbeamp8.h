#pragma once

#include "../nu2api/nucore/common.h"

struct DrawBeamP8 {
  union {
    char pad0[0x348]; // 0x0
    struct {
      u8 pad_0[0x1e0 - 0x0];
      i32 effect1e0; // 0x1e0
    };
  };
  i32 e348; // 0x348
  u8 pad_34c[0x5b4 - 0x34c];
  union {
    struct {
      u8 pad_5b4[0x5dc - 0x5b4];
      i32 e5dc; // 0x5dc
    };
    i32 snow[15]; // 0x5b4
  };
  i32 leaf[15]; // 0x5f0
  i32 effect;   // 0x62c
  u8 pad_630[0x870 - 0x630];
  i32 e870; // 0x870
  u8 pad_874[0x8fc - 0x874];
  i32 effect_8fc; // 0x8fc
};
