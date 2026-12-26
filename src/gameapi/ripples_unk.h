#pragma once

#include "../nu2api/nucore/common.h"

union RGBA {
  u32 value;
  struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
  };
};

// Array at WORLDINFO_s + 0x4808, stride 0x28.
struct RIPPLEEFFECT_s {
  RGBA start_color;         // 0x00
  RGBA end_color;           // 0x04
  f32 lifetime;             // 0x08
  f32 initial_size;         // 0x0c
  f32 end_size;             // 0x10
  char texture_name[0x10];  // 0x14
  struct numtl_s *material; // 0x24
};
