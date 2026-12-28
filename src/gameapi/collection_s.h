#pragma once

#include "../batman/batman_types.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"

struct COLLECTID;

struct Unk49b2e0Inner;
struct COLLECTID;
// TCS layout, from saga-pc legoapi/items/base/collection.h
struct COLLECTION_s { // size 0x18
  union {
    struct COLLECTID *list; // 0x0
    u8 *list_0;             // 0x0
    Unk49b2e0Inner *f0;     // 0x0
    void *list_0_;          // 0x0
  };
  u16 count_x;     // 0x4
  u16 count_y;     // 0x6
  void *unknown_8; // 0x8
  void *field_c;   // 0xc
  f32 unknown_10;  // 0x10
  union {
    f32 unknown_14;   // 0x14
    u16 layout_count; // 0x14
    struct {
      u8 pad_14[0x16 - 0x14];
      u8 flags; // 0x16
    };
  };
};
