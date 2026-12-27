#pragma once

// Types of unk_00629750.cpp that other files use too.

#include "../nu2api/nucore/common.h"

typedef struct SECURITYDOORTYPE_s {
  char *name;
  u8 pad4[0x8c - 4];
} SECURITYDOORTYPE;
