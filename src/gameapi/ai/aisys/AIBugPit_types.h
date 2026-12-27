#pragma once

// Types of AIBugPit.cpp that other files use too.

#include "../../../nu2api/nucore/common.h"

typedef struct AICONDITIONENTRY_s {
  char *name; // 0x0
  u8 pad[8];  // 0x4
} AICONDITIONENTRY;

typedef struct AIACTIONENTRY_s {
  void *func;    // 0x0
  u8 pad[5];     // 0x4
  u8 registered; // 0x9
  u16 id;        // 0xa
} AIACTIONENTRY;
