#pragma once

// Types of apiobject_unk.cpp that other files use too.

#include "../nu2api/nucore/common.h"

struct ACTIONINFO_s {
  union {
    char *name; // 0x0
    i32 f0;     // 0x0
    u32 id;     // 0x0
  };
  u32 flags; // 0x4
};

struct EXTRAACTIONDATA_s {
  char *name; // 0x00
  i32 action; // 0x04
};
