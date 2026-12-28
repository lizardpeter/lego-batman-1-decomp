#pragma once

#include "../../nu2api/nu2api_types.h"
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/numath/nuvec.h"
#include "../gameapi_types.h"

// TCS layout, from saga-pc gameapi/edptl.h
typedef struct PC_EDGRAINDIVIDUAL { // size 0x20
  NUVEC position;                   // 0x00
  f32 scale;                        // 0x0c
  i16 rotation_z;                   // 0x10
  i16 rotation_y;                   // 0x12
  u8 unknown_14[0xc];               // 0x14
} PC_EDGRAINDIVIDUAL;
