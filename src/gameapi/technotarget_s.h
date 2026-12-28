#pragma once

#include "../nu2api/nucore/common.h"

// Views of TECHNO_s and the world as used by Technos_FindTgt.
struct TechnoTarget_s {
  union {
    struct {
      u8 pad0[0x83]; // 0x0
      u8 target_mode; // 0x83
    };
    struct {
      u8 pad_0[0x6c - 0x0];
      f32 f_6c; // 0x6c
      u8 pad_70[0x74 - 0x70];
      f32 f_74; // 0x74
      char *f_78; // 0x78
      u8 pad_7c[0x82 - 0x7c];
      u8 f_82; // 0x82
    };
  };
  u8 pad_84[0x8c - 0x84];
  char target_name[0x20]; // 0x8c
  u8 special[0xc]; // 0xac
  void *controlled; // 0xb8
};
