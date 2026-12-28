#pragma once

#include "../batman/batman_types.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"

struct COLLECTID;

// TCS layout, from saga-pc legoapi/items/base/collection.h
struct COLLECTION_s {     // size 0x18
  struct COLLECTID *list; // 0x00
  u16 count_x;            // 0x04
  u16 count_y;            // 0x06
  void *unknown_8;        // 0x08
  void *field_c;          // 0x0c
  f32 unknown_10;         // 0x10
  f32 unknown_14;         // 0x14
};
