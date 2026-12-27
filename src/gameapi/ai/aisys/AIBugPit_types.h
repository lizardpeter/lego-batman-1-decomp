#pragma once

// Types of AIBugPit.cpp that other files use too.

#include "../../../nu2api/nucore/common.h"

typedef struct AISYS_s AISYS;
typedef struct AISCRIPTPROCESS_s AISCRIPTPROCESS;
typedef struct AIPACKET_s AIPACKET;
typedef struct AISCRIPT_s AISCRIPT;

typedef struct AICONDITIONENTRY_s {
  char *name; // 0x0
  f32 (*eval)(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char *arg,
              void *data);                                // 0x4
  void *(*init)(AISYS *sys, char *arg, AISCRIPT *script); // 0x8
} AICONDITIONENTRY;

typedef struct AIACTIONENTRY_s {
  char *name; // 0x0
  i32 (*fn)(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args,
            i32 arg_count, i32 first, f32 dt); // 0x4
  u8 f_8;
  u8 registered; // 0x9
  u16 id;        // 0xa
} AIACTIONENTRY;
