#pragma once
// What a context move acts on: a character or a blowup.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct BlowupTarget_s;

typedef struct CONTEXTOPPONENT_s {
  union {
    GameObject_s *object; // 0x0
    u32 a;                // 0x0
    i32 a_0;              // 0x0
  };
  union {
    BlowupTarget_s *blowup; // 0x4
    u32 b;                  // 0x4
    iptr b_4;               // 0x4
  };
  union {
    u32 pad08[2]; // 0x8
    u32 c;        // 0x8
    struct {
      i32 c_8; // 0x8
      u32 d;   // 0xc
    };
    struct {
      u8 pad_8[0xc - 0x8];
      i32 d_c; // 0xc
    };
  };
} CONTEXTOPPONENT;
