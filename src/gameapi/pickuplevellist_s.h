#pragma once

#include "../nu2api/nucore/common.h"

struct PICKUPLEVELLIST_s {
  char names[10][8]; // 0x00
  u8 count;          // 0x50
  u8 pad51[3];
};
