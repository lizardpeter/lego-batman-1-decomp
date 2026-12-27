#pragma once

// Types of gizmoblowups_unk.cpp that other files use too.

#include "../nu2api/nucore/common.h"

typedef struct TORPEDO_TYPE_s {
  char *name; // 0x00
  u8 *id;     // 0x04
} TORPEDO_TYPE_s;

typedef struct TRANSFORM_TYPE_s {
  char *name; // 0x00
  u8 *id;     // 0x04
} TRANSFORM_TYPE_s;
