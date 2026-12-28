#pragma once

#include "../../../nu2api/nucore/common.h"

// Local view of one block of the pool object at 0x00ad4388.
struct ChainNodeB {
  ChainNodeB *next;
  u8 pad4[0x2c];
  i32 size;
};
