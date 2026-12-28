#pragma once

#include "../nu2api/nucore/common.h"

struct DigAnimView_s;

struct DigUserView_s {
  u8 pad0[0x34]; // 0x0
  DigAnimView_s *anim_set; // 0x34
  u8 pad_38[0x3c - 0x38];
  i32 f3c; // 0x3c
  i32 f40; // 0x40
  u8 pad_44[0x58 - 0x44];
  u32 flags58; // 0x58
  u8 pad_5c[0x70 - 0x5c];
  u16 f70; // 0x70
  u8 pad_72[0x9c - 0x72];
  u32 flags9c; // 0x9c
};
