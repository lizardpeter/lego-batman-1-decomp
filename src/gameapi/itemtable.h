#pragma once

#include "../nu2api/nucore/common.h"

struct Unk434120Item;
struct IconDrawName;
struct CutDrawItem;
struct ItemTable {
  union {
    char *items; // 0x0
    Unk434120Item *items_0; // 0x0
    IconDrawName *items_0_; // 0x0
    CutDrawItem *items_0__; // 0x0
  };
  i32 count; // 0x4, at most 32
  u8 player_items[2][0x500]; // 0x8, each player's 32 entries of 0x28 bytes
};
