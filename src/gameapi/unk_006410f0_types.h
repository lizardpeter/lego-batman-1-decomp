#pragma once

// Types of unk_006410f0.cpp that other files use too.

#include "../nu2api/nucore/common.h"

// A suit that a character can change into. Made-up name.
typedef struct SUITTYPE_s {
  char *character;  // 0x00
  char *character2; // 0x04, the other character it fits
  char *model;      // 0x08
  char *name;       // 0x0c
  i16 *text;        // 0x10
  i32 f_14;
  char code[2]; // 0x18
  i16 f_1a;
  u32 f_1c[4];
  u32 f_2c;
  u32 f_30[4];
  u32 f_40;
  u32 f_44;
  i16 character_id;  // 0x48
  i16 character2_id; // 0x4a
  u8 index;          // 0x4c
} SUITTYPE;
