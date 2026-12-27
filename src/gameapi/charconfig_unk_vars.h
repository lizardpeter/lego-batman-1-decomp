#pragma once

// Variables of charconfig_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

struct CCCharacter_s;
struct CHARCONFIG_RUNTIME_s;
struct CCEntry00621e10;
union variptr_u;

// What the character that is being read has so far.
typedef struct CHARCONFIG_s {    // size 0x1ef4
  CCCharacter_s *character;      // 0x00
  CHARCONFIG_RUNTIME_s *runtime; // 0x04
  u8 pad_8[4];
  u8 named_layers; // 0x0c
  u8 pad_d[3];
  CCEntry00621e10 *entries; // 0x10
  u32 flags;                // 0x14, 8/0x10: turn rate 1/2 set
  i32 f_18;                 // 0x18
  i32 f_1c;                 // 0x1c
  void *f_20;               // 0x20
  i16 f_24;                 // 0x24
  i16 f_26;                 // 0x26
  u16 entry_count;          // 0x28
  i32 *buffer;              // 0x2c
  variptr_u *buffer_end;    // 0x30
  char names[246][32];      // 0x34
} CHARCONFIG_s;
// GLOBAL: LEGOBATMAN 0x00acb860
extern CHARCONFIG_s charconfig;
