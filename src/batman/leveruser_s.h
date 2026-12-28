#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/numath/nuvec.h"

struct Unk_GameObject112c;
struct Unk_GameObject50;
struct Unk_GameObject54;

typedef struct LEVER_s {
  u8 pad0[0x40];
  nuvec_s v40;     // 0x40
  nuvec_s v4c;     // 0x4c
  char name[0x10]; // 0x58
  nuvec_s pos68;   // 0x68
  f32 f74;         // 0x74
  f32 pull;        // 0x78
  f32 f7c;         // 0x7c
  f32 f80;         // 0x80
  f32 f84;         // 0x84
  u16 rot_y;       // 0x88
  u16 colour;      // 0x8a
  i16 plat;        // 0x8c, -1 = none
  u16 s8e;         // 0x8e
  u16 s90;         // 0x90
  u16 s92;         // 0x92
  union {
    struct {
      u16 b0 : 1;
      u16 being_pulled : 1; // 0x94 bit 1
      u16 goodie : 1;       // 0x94 bit 2
      u16 baddie : 1;       // 0x94 bit 3
      u16 visible : 1;      // 0x94 bit 4
      u16 b5 : 1;
      u16 b6 : 1;
      u16 active : 1; // 0x94 bit 7
      u16 b8 : 1;
      u16 b9 : 1;
      u16 b10 : 1;
      u16 b11 : 1;
      u16 b12 : 1;
      u16 b13 : 1;
    };
    u16 state; // 0x94
  };
  i16 s96;          // 0x96
  char colour_code; // 0x98
  u8 pad99[0xa0 - 0x99];
  nuhspecial_s special; // 0xa0
  f32 fac;              // 0xac
} LEVER;

// The GameObject_s fields Lever_MoveCode uses that gameobject_unk.h lacks.
typedef struct LEVERUSER_s {
  u8 pad0[8];
  u8 anim_packet[1]; // 0x08
  u8 pad9[0x50 - 9];
  Unk_GameObject50 *model;      // 0x50
  Unk_GameObject54 *model_data; // 0x54
  u8 pad58[0x5a - 0x58];
  i16 rot_y; // 0x5a
  u8 pad5c[0x19c - 0x5c];
  nuvec_s lower_pos; // 0x19c
  u8 pad1a8[0x1dc - 0x1a8];
  f32 radius; // 0x1dc
  u8 pad1e0[0x1fc - 0x1e0];
  u8 b1fc; // 0x1fc
  u8 pad1fd[0x24d - 0x1fd];
  i8 b24d; // 0x24d
  u8 pad24e[0x988 - 0x24e];
  f32 f988; // 0x988
  f32 f98c; // 0x98c
  u8 pad990[0x998 - 0x990];
  f32 f998; // 0x998
  u8 pad99c[0x9bc - 0x99c];
  LEVER *lever; // 0x9bc
  u8 pad9c0[0x9c4 - 0x9c0];
  void *p9c4; // 0x9c4
  u8 pad9c8[0x9d0 - 0x9c8];
  i16 anim; // 0x9d0
  u8 pad9d2[0x9db - 0x9d2];
  char context; // 0x9db
  u8 pad9dc[0x9e4 - 0x9dc];
  u32 flags9e4; // 0x9e4
  u8 pad9e8[0xb18 - 0x9e8];
  NULISTHDR items; // 0xb18
  u8 padb20[0xb64 - 0xb20];
  void *pb64; // 0xb64
  u8 padb68[0xb82 - 0xb68];
  u8 bb82; // 0xb82
  u8 padb83[0x112c - 0xb83];
  Unk_GameObject112c *pad; // 0x112c
  u8 pad1130[0x1144 - 0x1130];
  u8 *p1144; // 0x1144
  u8 pad1148[0x1420 - 0x1148];
  u8 b1420; // 0x1420
  u8 pad1421[0x15b0 - 0x1421];
  i16 type15b0; // 0x15b0
} LEVERUSER;
