#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct GAMEANIMSET_s;

struct GAMEANIMSET_s;
struct GAMEANIMSET_s;
struct DigUserView_s {
  union {
    u8 pad0[0x34]; // 0x0
    struct {
      char name[0x10]; // 0x0
      nuvec_s pos;     // 0x10
      u8 pad_1c[0x28 - 0x1c];
      nuvec_s v28; // 0x28
    };
  };
  GAMEANIMSET_s *anim_set; // 0x34
  void *p38;               // 0x38
  union {
    i32 f3c;   // 0x3c
    void *p3c; // 0x3c
  };
  union {
    i32 f40;   // 0x40
    void *p40; // 0x40
  };
  f32 f44; // 0x44
  f32 f48; // 0x48
  f32 f4c; // 0x4c
  u8 pad_50[0x58 - 0x50];
  u32 flags58; // 0x58
  u8 pad_5c[0x6c - 0x5c];
  f32 f6c;              // 0x6c
  u16 f70;              // 0x70
  u16 mode;             // 0x72
  u16 w74;              // 0x74
  u16 w76;              // 0x76
  u8 f_78[0x7a - 0x78]; // 0x78
  i16 sfx_process;      // 0x7a
  i16 s7c;              // 0x7c, resolved in PostLoad when flags bit 11 is set
  u16 score;            // 0x7e
  i16 s80;              // 0x80
  i16 s82;              // 0x82
  nuvec_s v84;          // 0x84
  f32 f90;              // 0x90
  u8 pad_94[0x98 - 0x94];
  u8 b98; // 0x98
  u8 pad_99[0x9c - 0x99];
  union {
    u32 flags9c; // 0x9c
    struct {
      u32 active : 1;  // 0x9c:0
      u32 visible : 1; // 0x9c:1
    };
  };
};
