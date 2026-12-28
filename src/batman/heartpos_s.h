#pragma once

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "batman_types.h"

// Mac: struct HEARTPOS (0x18 bytes: the heart LoseHitPoints sends flying).
typedef struct HEARTPOS_s {
  NUVEC position; // 0x00
  f32 scale;      // 0x0c
  f32 alpha;      // 0x10
  i32 index;      // 0x14, into WORLD->lev_objs
} HEARTPOS;
