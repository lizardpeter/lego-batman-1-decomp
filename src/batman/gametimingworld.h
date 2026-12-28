#pragma once

#include "../nu2api/nucore/common.h"

struct GameTimingArea;
struct GameTimingLevel;

struct GameTimingWorld {
  char pad0[0x124];
  i32 area_index;
  char pad128[4];
  GameTimingLevel *current_level;
  GameTimingArea *area;
};
