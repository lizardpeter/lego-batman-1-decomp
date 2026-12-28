#pragma once

#include "../nucore/common.h"

struct ShaderSlotEntry {
  i32 unk0;
  i32 refcount;
  u32 key;
  char pad[0x5b0 - 12];
};
