#pragma once

#include "../nucore/common.h"

struct numoviegrabinfo_s {
  i32 width;    // 0x00
  i32 height;   // 0x04
  i32 bpp;      // 0x08
  void *buffer; // 0x0c
  i32 pad10;    // 0x10
  i32 pad14;    // 0x14
  i32 flags;    // 0x18: 0x5a when compressing
  i32 size;     // 0x1c: compressed size of the last frame
};
