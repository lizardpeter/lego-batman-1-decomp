#pragma once

// Types of characters_unk.cpp that other files use too.

#include "../nu2api/nucore/common.h"

typedef struct CHARVARIANT_s {
  char *name;
} CHARVARIANT;

typedef struct EXTRAMODEL_s {
  i16 *required; // 0x00, needs this model loaded
  i32 type;      // 0x04, or any model of this movement type
  i16 *list;     // 0x08
} EXTRAMODEL;
