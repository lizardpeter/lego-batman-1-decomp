#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"

struct Unk611640List;
struct Unk611640List;
struct Item41e6f0;
struct APICHARACTERMODEL {
  union {
    u16 model_id; // 0x0
    i16 id;       // 0x0
  };
  union {
    u8 flags; // 0x2
    struct {
      u8 area : 1; // 0x2:0
    };
  };
  u8 field_0x3; // 0x3
  union {
    void *hierarchy;     // 0x4
    Unk611640List *list; // 0x4
  };
  union {
    void **model_data_a; // 0x8
    Item41e6f0 **items;  // 0x8
  };
  union {
    void **model_data_b; // 0xc
    i32 *anims;          // 0xc
  };
  void **model_data_c;         // 0x10
  u8 points_of_interest[0x50]; // 0x14
  i32 geometry_size;           // 0x64
  i32 animation_size;          // 0x68
};
