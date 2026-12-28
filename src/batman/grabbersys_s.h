#pragma once

#include "../nu2api/nucore/common.h"

struct GRABBERSYS_s {
  u8 pad0[0x692];
  u8 active;  // 0x692
  u8 visible; // 0x693
};
