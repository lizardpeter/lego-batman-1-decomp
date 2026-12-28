#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

struct GameObject_s;

struct nuvec_s;
struct GAMEANIMSET_s;
struct GAMEANIMOBJ_s;
typedef struct GIZTURRET_s {
  u32 pad0[2];     // 0x0
  char name[0x10]; // 0x8
  union {
    void *parts;        // 0x18
    GAMEANIMSET_s *set; // 0x18
  };
  union {
    char *anim1c;         // 0x1c, primary anim object (special at +4)
    GAMEANIMOBJ_s *obj1c; // 0x1c
  };
  union {
    char *anim20;         // 0x20, secondary anim object
    GAMEANIMOBJ_s *obj20; // 0x20
  };
  nuvec_s position; // 0x24
  nuvec_s v30;      // 0x30
  nuvec_s v3c;      // 0x3c
  nuvec_s v48;      // 0x48
  i32 pitch;        // 0x54
  i32 i58;          // 0x58
  i32 i5c;          // 0x5c
  i32 yaw;          // 0x60
  i32 i64;          // 0x64
  i32 i68;          // 0x68
  i32 i6c;          // 0x6c
  i32 i70;          // 0x70
  nuvec_s v74[4];   // 0x74, muzzle offsets
  union {
    numtx_s mtxa4; // 0xa4, primary relative to secondary
    u8 mtx[0x40];  // 0xa4
  };
  union {
    void *opponent;            // 0xe4
    GameObject_s *opponent_e4; // 0xe4
    nuvec_s *pe4;              // 0xe4
  };
  struct GameObject_s *controller; // 0xe8
  f32 fec;                         // 0xec
  f32 ff0;                         // 0xf0
  f32 ff4;                         // 0xf4
  f32 fire_cooldown;               // 0xf8
  f32 ffc;                         // 0xfc
  f32 f100;                        // 0x100
  f32 f104;                        // 0x104
  u32 flags108;                    // 0x108
  i16 s10c;                        // 0x10c
  i16 s10e;                        // 0x10e
  i16 s110;                        // 0x110
  i16 s112;                        // 0x112
  nuvec_s v114;                    // 0x114
  f32 f120;                        // 0x120
  i16 s124;   // 0x124, resolved in PostLoad when flags bit 8 is set
  i16 sfx126; // 0x126
  i16 s128;   // 0x128
  i16 sfx12a; // 0x12a
  union {
    i8 opponent_type;     // 0x12c
    u8 opponent_type_12c; // 0x12c
  };
  union {
    char b12d;   // 0x12d
    u8 b12d_12d; // 0x12d
  };
  u8 b12e;  // 0x12e
  u8 b12f;  // 0x12f
  u8 b130;  // 0x130
  u8 shots; // 0x131
  u8 fired; // 0x132
  u8 pad_133[0x134 - 0x133];
  i16 s134; // 0x134
  u8 pad_136[0x138 - 0x136];
  i16 sfx138; // 0x138
  union {
    struct {
      u16 b0 : 1;      // 0x13a:0
      u16 active : 1;  // 0x13a:1, bit 1
      u16 visible : 1; // 0x13a:2, bit 2
      u16 b3 : 1;      // 0x13a:3
      u16 b4 : 1;      // 0x13a:4
      u16 b5 : 1;      // 0x13a:5
      u16 b6 : 1;      // 0x13a:6
      u16 b7 : 1;      // 0x13a:7
      u16 b8 : 1;      // 0x13a:8
      u16 b9 : 1;      // 0x13a:9
      u16 b10 : 1;     // 0x13a:10
      u16 b11 : 1;     // 0x13a:11
      u16 b12 : 1;     // 0x13a:12
      u16 b13 : 1;     // 0x13a:13
    };
    u16 flags; // 0x13a
  };
} GIZTURRET_s;
