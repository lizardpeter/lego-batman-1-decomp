#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct GameObject_s;
struct TechnoHoldType;
// Views of TECHNO_s and the world as used by Technos_FindTgt.
struct TechnoTarget_s {
  union {
    struct {
      u8 pad0[0x83];  // 0x0
      u8 target_mode; // 0x83
    };
    struct {
      u8 pad_0[0x50 - 0x0];
      f32 p50[3];           // 0x50
      f32 p5c[3];           // 0x5c
      f32 f68;              // 0x68
      f32 f_6c;             // 0x6c
      GameObject_s *player; // 0x70
      f32 f_74;             // 0x74
      char *f_78;           // 0x78
      u16 angle;            // 0x7c
      u8 pad_7e[0x82 - 0x7e];
      u8 f_82; // 0x82
    };
    struct {
      u8 pad_0_[0x50 - 0x0];
      nuvec_s pos;       // 0x50
      nuvec_s stand_pos; // 0x5c
      u8 pad_68[0x78 - 0x68];
      TechnoHoldType *type; // 0x78
    };
  };
  u8 flags84; // 0x84
  u8 pad_85[0x8b - 0x85];
  union {
    u8 flags8b; // 0x8b
    struct {
      u8 in_use : 1;      // 0x8b:0
      u8 unk1 : 1;        // 0x8b:1
      u8 near_player : 1; // 0x8b:2
      u8 unk3 : 1;        // 0x8b:3
      u8 built : 1;       // 0x8b:4
    };
  };
  char target_name[0x20]; // 0x8c
  u8 special[0xc];        // 0xac
  union {
    void *controlled;      // 0xb8
    GameObject_s *partner; // 0xb8
  };
  u8 pad_bc[0xc4 - 0xbc];
  f32 range; // 0xc4
  u8 pad_c8[0xcc - 0xc8];
};
