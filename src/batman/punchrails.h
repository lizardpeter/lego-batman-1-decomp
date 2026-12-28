#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"

struct PunchRail;

struct PunchRails {
  union {
    PunchRail *rails; // 0x0
    char *forces;     // 0x0
  };
  union {
    char pad4[0x6 - 0x4]; // 0x4
    short count_4;        // 0x4
  };
  i16 count; // 0x6
};
