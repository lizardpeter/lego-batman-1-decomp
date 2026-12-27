#pragma once

// Types of menu_unk.cpp that other files use too.

#include "../nu2api/nucore/common.h"

typedef struct MENUFNINFO_s {
  u32 data[5];
  i16 memory_x;
  i16 memory_y;
  u32 data2;
} MENUFNINFO;
