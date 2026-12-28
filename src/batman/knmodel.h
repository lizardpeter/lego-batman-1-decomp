#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"

struct KnHierarchy;

struct KnModel {
  u32 pad0;
  KnHierarchy *hier; // 0x04
};
