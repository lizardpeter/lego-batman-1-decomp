#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"

struct DynCharData;

struct DynCharSys {
  u8 pad0[0x1c];
  i16 *playermodelids;    // 0x1c
  DynCharData *char_data; // 0x20
};
