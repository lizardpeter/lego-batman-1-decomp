#pragma once

#include "../nucore/common.h"

struct ComLike;
struct ShaderSlotEntry {
  i32 unk0;     // 0x0
  i32 refcount; // 0x4
  u32 key;      // 0x8
  union {
    char pad[0x5b0 - 12]; // 0xc
    struct {
      u8 pad_c[0x5a4 - 0xc];
      ComLike *a; // 0x5a4
      ComLike *b; // 0x5a8
    };
    struct {
      u8 pad_c_[0x5a4 - 0xc];
      void *vertex_shader; // 0x5a4
      void *pixel_shader;  // 0x5a8
    };
  };
};
