#pragma once

#include "../nu2api/nucore/common.h"

struct BoltLevel_s;

struct BoltWorld_s {
  u8 pad0[0x12c];
  BoltLevel_s *level; // 0x12c
};
