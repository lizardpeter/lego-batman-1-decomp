#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct SMFloatView_s {
  char pad0[0x70];
  f32 value;
  char pad74[0x9c - 0x74];
};
