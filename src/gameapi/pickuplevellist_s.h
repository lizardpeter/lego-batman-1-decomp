#pragma once

#include "../nu2api/nucore/common.h"

struct PICKUPLEVELLIST_s {
  union {
    char names[10][8];  // 0x0
    char names_0[0x50]; // 0x0
  };
  u8 count; // 0x50
  u8 pad_51[0x54 - 0x51];
};
