#pragma once

// Types of gizflow_unk.cpp that other files use too.

#include "../nu2api/nucore/common.h"

struct GIZFLOW_s;
struct FLOWBOX_s;

typedef struct GIZACTIONDEFN_s {
  char *name; // 0x0
  void (*fn)(struct GIZFLOW_s *flow, struct FLOWBOX_s *box, char **parameters,
             i32 parameter_count); // 0x4
  void (*load)(struct GIZFLOW_s *flow, struct FLOWBOX_s *box, char **parameters,
               i32 parameter_count); // 0x8
} GIZACTIONDEFN;
