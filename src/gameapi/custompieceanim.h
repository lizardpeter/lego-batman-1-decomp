#pragma once

// How a piece of the customiser swings (saga-pc: CUSTOMPIECEANIM).

#include "../nu2api/nucore/common.h"

struct CustomPieceAnim {
  f32 duration;      // 0x0
  f32 elapsed;       // 0x4
  f32 hold_time;     // 0x8
  u16 start_angle;   // 0xc
  u16 target_angle;  // 0xe
  u16 current_angle; // 0x10
};
