#pragma once

#include "../nu2api/nucore/common.h"

struct IdEntry16;

struct IdListOwner {
  char pad0[0x47e8];
  int count;
  IdEntry16 *entries;
};
