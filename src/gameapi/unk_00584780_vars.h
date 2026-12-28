#pragma once

// Variables of unk_00584780.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct PART_s;
struct Unk0045ef10Part;
struct nuhspecial_s;
struct numtx_s;
struct nuvec_s;
typedef struct Unk_0095e070_s { // size 0xd8
  union {
    numtx_s *matrix; // 0x0
    void *matrix_0;  // 0x0
  };
  nuvec_s *position; // 0x4
  union {
    nuvec_s *velocity; // 0x8
    void *velocity_8;  // 0x8
  };
  void *owner; // 0xc
  union {
    GameObject_s *recipient; // 0x10
    void *recipient_10;      // 0x10
  };
  f32 f14;     // 0x14, start radius
  f32 f18;     // 0x18, end radius
  f32 gravity; // 0x1c
  f32 bounce;  // 0x20
  union {
    nuhspecial_s *special; // 0x24
    void *special_24;      // 0x24
  };
  i32 part_id; // 0x28
  u32 flags;   // 0x2c
  void *fn30;  // 0x30
  union {
    void (*move)(Unk0045ef10Part *part, f32 time); // 0x34
    void *fn34;                                    // 0x34
  };
  union {
    void (*deflect)(Unk0045ef10Part *part); // 0x38
    void *fn38;                             // 0x38
  };
  void *fn3c; // 0x3c
  union {
    void (*collide)(PART_s *part); // 0x40
    void *collision_fn;            // 0x40
  };
  union {
    void (*kill)(Unk0045ef10Part *part, i32 why); // 0x44
    void *kill_fn;                                // 0x44
  };
  void *fn48;    // 0x48
  void *fn4c;    // 0x4c
  void *stop_fn; // 0x50
  void *fn54;    // 0x54
  void *draw_fn; // 0x58
  u32 p5c;       // 0x5c
  u32 p60;       // 0x60
  u32 p64;       // 0x64
  u32 p68;       // 0x68
  u32 p6c;       // 0x6c
  u32 p70;       // 0x70
  u32 p74;       // 0x74
  u32 p78;       // 0x78
  u32 p7c;       // 0x7c
  u32 p80;       // 0x80
  u32 p84;       // 0x84
  u32 p88;       // 0x88
  u32 p8c;       // 0x8c
  u32 p90;       // 0x90
  u32 p94;       // 0x94
  u32 p98;       // 0x98
  f32 time_step; // 0x9c
  u32 pa0;       // 0xa0
  u32 pa4;       // 0xa4
  u32 pa8;       // 0xa8
  u32 pac;       // 0xac
  u32 pb0;       // 0xb0
  u32 pb4;       // 0xb4
  u32 pb8;       // 0xb8
  u32 pbc;       // 0xbc
  u32 pc0;       // 0xc0
  u32 pc4;       // 0xc4
  u32 pc8;       // 0xc8
  u32 pcc;       // 0xcc
  union {
    f32 model_scale; // 0xd0
    u32 pd0;         // 0xd0
  };
  u32 pd4; // 0xd4
} Unk_0095e070_s;
// GLOBAL: LEGOBATMAN 0x0095e070
extern Unk_0095e070_s g_unk0095e070;

// GLOBAL: LEGOBATMAN 0x0095e168
extern char PartNullInstanceName[14];
