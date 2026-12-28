#pragma once

#include "../nu2api/nucore/common.h"

struct Unk5d87d0Vec {
  i32 x;
  i32 y;
  i32 z;
};

struct PLAYERITEMTYPE_s {
  char pad0[0x100];
  Unk5d87d0Vec v100;
};
