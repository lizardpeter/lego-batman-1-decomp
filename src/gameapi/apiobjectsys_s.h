#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct APIOBJECT_s;

struct APIOBJECTSYS_s {
  u32 object_size;                    // 0x00
  APIOBJECT_s *objects;               // 0x04
  unsigned __int64 line_of_sight[64]; // 0x08
  i32 los_cursor_source;              // 0x208
  i32 los_cursor_target;              // 0x20c
  u32 los_flags;                      // 0x210
  u32 pad214;
};
