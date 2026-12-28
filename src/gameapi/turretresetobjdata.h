#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct TurretResetObjData {
  u8 pad0[1]; // 0x0
  u8 kind;    // 0x1
  union {
    i16 plat; // 0x2
    u16 id;   // 0x2
  };
};
