#pragma once

#include "../nu2api/nucore/common.h"

struct ItemTable {
  char *items;
  i32 count;                 // at most 32
  u8 player_items[2][0x500]; // 0x8, each player's 32 entries of 0x28 bytes
};
