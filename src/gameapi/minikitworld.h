#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct MiniKitSys;

struct MiniKitWorld {
  char pad0[0x104];
  u32 buf;
  char pad108[0x140 - 0x108];
  void *scn140;
  char pad144[0x51c8 - 0x144];
  MiniKitSys *minikits;
};
