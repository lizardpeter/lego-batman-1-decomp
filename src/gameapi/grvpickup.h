#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"

struct GRVPickup {
  char pad0[0x18];
  u16 flags; // 0x18
};
