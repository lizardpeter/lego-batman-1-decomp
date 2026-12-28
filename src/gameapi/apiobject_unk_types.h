#pragma once

// Types of apiobject_unk.cpp that other files use too.

#include "../nu2api/nucore/common.h"

struct ACTIONINFO_s {
  char *name; // 0x00
  u32 flags;  // 0x04
};

struct EXTRAACTIONDATA_s {
  char *name; // 0x00
  i32 action; // 0x04
};
