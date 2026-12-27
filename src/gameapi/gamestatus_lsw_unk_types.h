#pragma once

// Types of gamestatus_lsw_unk.cpp that other files use too.

#include "../nu2api/nucore/common.h"

struct Unk0064cdd0Entry {
  char pad0[0xc];
  i32 id;
  char pad1[0x2c - 0x10];
};

struct StatusMiniKitRow64 {
  i16 icon;
  u16 score;
  char pad4[0x3c - 4];
};
