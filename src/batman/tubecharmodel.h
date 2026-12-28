#pragma once

#include "../nu2api/nucore/common.h"

struct CableCharData;
struct TubeCharModel {
  u8 pad0[4]; // 0x0
  u8 flags4;  // 0x4
  u8 pad_5[0x24 - 0x5];
  CableCharData *data; // 0x24
};
