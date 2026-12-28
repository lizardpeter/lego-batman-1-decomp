#pragma once

// Types of shop_unk.cpp that other files use too.

#include "../nu2api/nucore/common.h"

struct Unk004e59a0Ent {
  union {
    i16 id;   // 0x0
    u16 id_0; // 0x0
  };
  u8 b2;      // 0x2
  i8 b3;      // 0x3
  void *area; // 0x4, a pointer to a variable that holds an AREADATA_s *
  u32 f8;     // 0x8
};
