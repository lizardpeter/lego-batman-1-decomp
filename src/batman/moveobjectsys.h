#pragma once

#include "../nu2api/nucore/common.h"

struct MoveObjectSys {
  char pad0[8];
  u64 line_of_sight[1]; // 0x08
};
