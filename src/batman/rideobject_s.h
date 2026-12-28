#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "batman_types.h"

struct GameObject_s;
struct TECHNO_s;
struct nuhspecial_s;

struct GIZOBSTACLE_s;
struct GameObject_s;
struct Unk663e30Ref;
struct GIZOBSTACLE_s;
struct Unk663930Vec {
  u32 x, y, z;
};
struct RIDEOBJECT_s {
  union {
    struct TECHNO_s *techno; // 0x0
    void *key;               // 0x0
    Unk663e30Ref *ref;       // 0x0
    GIZOBSTACLE_s *key_0;    // 0x0
  };
  GIZOBSTACLE_s *obst; // 0x4
  union {
    GameObject_s *rider; // 0x8
    void *owner;         // 0x8
    int f8;              // 0x8
  };
  union {
    u8 padc[0x10 - 0xc]; // 0xc
    f32 fc;              // 0xc
  };
  f32 radius_sqr; // 0x10
  union {
    nuhspecial_s *special; // 0x14
    void *special_14;      // 0x14
  };
  union {
    u8 pad18[0x2c - 0x18]; // 0x18
    i32 anim18;            // 0x18
    struct {
      u8 pad_18[0x1c - 0x18];
      i32 anim1c; // 0x1c
      i32 anim20; // 0x20
      u8 b24;     // 0x24
      char f25;   // 0x25
      i16 rot26;  // 0x26
      u8 b28;     // 0x28
    };
    struct {
      u8 pad_18_[0x24 - 0x18];
      char f24; // 0x24
      u8 b25;   // 0x25
      u16 w26;  // 0x26
    };
  };
  union {
    nuvec_s offset;   // 0x2c
    Unk663930Vec off; // 0x2c
  };
};
