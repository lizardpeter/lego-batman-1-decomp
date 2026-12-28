#pragma once

#include "../nu2api/nucore/common.h"

// Views of TECHNO_s and the world as used by Technos_FindTgt.
struct TechnoTarget_s {
  u8 pad0[0x83];
  u8 target_mode; // 0x83
  u8 pad84[0x8c - 0x84];
  char target_name[0x20]; // 0x8c
  u8 special[0xc];        // 0xac
  void *controlled;       // 0xb8
};
