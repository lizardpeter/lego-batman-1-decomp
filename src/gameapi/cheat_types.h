#pragma once

#include "../nu2api/nucore/common.h"

typedef struct CHEAT_s {
  char *name;             // 0x00
  i16 *text;              // 0x04, the id of its name on screen
  unsigned __int64 flags; // 0x08
} CHEAT_s;
