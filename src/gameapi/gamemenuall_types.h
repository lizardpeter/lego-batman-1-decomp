#pragma once

// Types of gamemenuall.cpp that other files use too.

#include "../nu2api/nucore/common.h"

struct MENU_s;

typedef void (*MENUFN)(struct MENU_s *menu);

typedef struct MENUFNINFO_s {
  i32 id;        // 0x00
  MENUFN enter;  // 0x04
  MENUFN draw;   // 0x08
  MENUFN update; // 0x0c
  MENUFN exit;   // 0x10
  i16 memory_x;  // 0x14, the column to come back to, or -1
  i16 memory_y;  // 0x16
  u8 wrap;       // 0x18, the selection goes round
  i8 confirm_prompt;
  i8 cancel_prompt;
  u8 pad1b;
} MENUFNINFO;
