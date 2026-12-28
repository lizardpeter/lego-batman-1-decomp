#pragma once
// A fired bolt (gameapi/bolts_unk.cpp).

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

struct Unk5e9370Inner;
struct GameObject_s;
struct BoltHitOwner;
typedef struct bolt_s { // size 0x138
  union {
    struct BoltTypeKw_s *type; // 0x0
    u32 f0;                    // 0x0
  };
  union {
    struct BoltObj_s *owner; // 0x4
    char *owner_4;           // 0x4
    Unk5e9370Inner *inner;   // 0x4
    GameObject_s *owner_4_;  // 0x4
    BoltHitOwner *owner_4__; // 0x4
    void *owner_4___;        // 0x4
  };
  union {
    NUMTX orientation; // 0x8
    struct {
      u8 pad_8[0x30 - 0x8];
      u64 f_30; // 0x30
    };
  };
  NUMTX effect_orientation; // 0x48
  NUVEC position;           // 0x88
  NUVEC previous_position;  // 0x94
  NUVEC velocity;           // 0xa0
  NUVEC direction;          // 0xac
  union {
    struct {
      NUVEC ray_end; // 0xb8
      f32 scale;     // 0xc4
    };
    char f_b8[0xc8 - 0xb8]; // 0xb8
  };
  f32 time;              // 0xc8
  f32 speed;             // 0xcc
  f32 lifetime;          // 0xd0
  f32 radius;            // 0xd4
  f32 collision_radius;  // 0xd8
  f32 ray_time;          // 0xdc
  f32 ray_radius;        // 0xe0
  f32 floor_height;      // 0xe4
  f32 reflection_height; // 0xe8
  f32 acceleration_y;    // 0xec
  union {
    unsigned __int64 flags; // 0xf0
    i32 target_arg;         // 0xf0
    struct {
      u8 pad_f0[0xf4 - 0xf0];
      u32 target_mask; // 0xf4
    };
  };
  u32 hit_flags;          // 0xf8
  u16 surface_x_rotation; // 0xfc
  u16 surface_z_rotation; // 0xfe
  union {
    i16 hit_platform; // 0x100
    u16 platform_id;  // 0x100
  };
  u8 active;                   // 0x102
  u8 type_id;                  // 0x103
  u8 drawn;                    // 0x104
  u8 index;                    // 0x105
  i8 impact_surface;           // 0x106
  i8 owner_surface;            // 0x107
  NUVEC bounds_min;            // 0x108
  NUVEC bounds_max;            // 0x114
  NUVEC hit_normal;            // 0x120
  NUVEC dogfight_hit_position; // 0x12c
} BOLT;
