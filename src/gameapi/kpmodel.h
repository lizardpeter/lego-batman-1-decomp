#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct KpHierarchy;

struct KpModel {
  u32 pad0;
  KpHierarchy *hier; // 0x04
};
