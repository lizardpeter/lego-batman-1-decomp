#pragma once

#include "../nu2api/nucore/common.h"

struct Unk5d87d0Vec {
  i32 x;
  i32 y;
  i32 z;
};

struct PLAYERITEMTYPE_s {
  union {
    char pad0[0x100]; // 0x0
    struct {
      u8 pad_0[0xea - 0x0];
      i16 sfx_shoot; // 0xea
    };
  };
  Unk5d87d0Vec v100; // 0x100
};
