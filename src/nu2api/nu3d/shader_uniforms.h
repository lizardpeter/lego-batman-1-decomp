#pragma once
#include "../nucore/common.h"

// A constant that the shaders share, and its starting value.
struct ShaderUniformRecord { // size 0x5c
  const char *vertex_name;   // 0x00
  const char *fragment_name; // 0x04
  i32 value_count;           // 0x08
  i32 register_count;        // 0x0c
  u32 stage_mask;            // 0x10
  i32 register_index;        // 0x14
  i32 binding_scope;         // 0x18
  f32 values[16];            // 0x1c
  bool HasRegister() const { return register_index >= 0; }
};
// GLOBAL: LEGOBATMAN 0x0099af10
extern ShaderUniformRecord ShaderUniformRecords[118];
