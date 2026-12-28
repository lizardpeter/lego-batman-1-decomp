#pragma once

#include "../batman/batman_types.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"
#include "gameanim_unk.h"
#include "gameapi_types.h"

struct GAMEANIMOBJ_s;
struct SpinnerAntiNode;

typedef struct SPINNERARM_s {
  numtx_s mtx;     // 0x00
  i16 platform_id; // 0x40
  u8 pad42[2];
} SPINNERARM;

typedef struct SPINNER_s {
  numtx_s mtx;          // 0x0
  char name[0x10];      // 0x40
  nuhspecial_s special; // 0x50
  nuvec_s position;     // 0x5c
  union {
    void *parts;        // 0x68
    GAMEANIMSET_s *set; // 0x68
  };
  GAMEANIMOBJ *anim_obj; // 0x6c
  f32 f70;               // 0x70
  u8 pad_74[0x78 - 0x74];
  f32 f78; // 0x78
  union {
    u16 s7c;    // 0x7c
    i16 s7c_7c; // 0x7c
  };
  union {
    u16 s7e;    // 0x7e
    i16 s7e_7e; // 0x7e
  };
  union {
    u16 s80;    // 0x80
    i16 s80_80; // 0x80
  };
  u16 s82;     // 0x82
  u32 flags84; // 0x84
  u8 pad_88[0x89 - 0x88];
  union {
    u8 b89;        // 0x89
    i8 room_index; // 0x89
  };
  u8 b8a;  // 0x8a
  u8 type; // 0x8b, arm count
  u16 s8c; // 0x8c
  u8 pad_8e[0x90 - 0x8e];
  f32 f90; // 0x90
  f32 f94; // 0x94, arm length
  f32 f98; // 0x98, arm height
  f32 f9c; // 0x9c, half extent
  f32 fa0; // 0xa0
  u8 pad_a4[0xa8 - 0xa4];
  u8 num_outputs; // 0xa8
  u8 pad_a9[0xaa - 0xa9];
  union {
    struct {
      u16 add_gizmo : 1; // 0xaa:0
      u16 paused : 1;    // 0xaa:1, bit 1
      u16 baa_2 : 1;     // 0xaa:2, bit 2
      u16 baa_3 : 2;     // 0xaa:3, bits 3-4
      u16 baa_5 : 1;     // 0xaa:5, bit 5
      u16 baa_6 : 1;     // 0xaa:6, bit 6
      u16 baa_7 : 1;     // 0xaa:7, bit 7
      u16 baa_8 : 1;     // 0xaa:8, bit 8
      u16 baa_9 : 1;     // 0xaa:9, bit 9
    };
    i16 flagsaa;  // 0xaa
    u16 uflagsaa; // 0xaa
    u8 baa;       // 0xaa
  };
  i16 platform_id; // 0xac
  u8 pad_ae[0xb0 - 0xae];
  SPINNERARM arms[8];               // 0xb0
  f32 f2d0;                         // 0x2d0
  f32 f2d4;                         // 0x2d4
  f32 f2d8;                         // 0x2d8, spring-back speed
  i32 i2dc;                         // 0x2dc, frame the animation is driven to
  f32 output_frames[8];             // 0x2e0
  f32 f300;                         // 0x300
  struct SpinnerAntiNode *antinode; // 0x304
  nuhspecial_s special308;          // 0x308
} SPINNER;
