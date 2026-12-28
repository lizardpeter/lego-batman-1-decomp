#pragma once

#include "../nucore/common.h"

typedef struct nufparpos_s {
  union {
    struct {
      i32 line_num;  // 0x0
      i32 line_pos;  // 0x4
      i32 char_pos;  // 0x8
      i32 buf_start; // 0xc
      i32 buf_end;   // 0x10
    };
    i32 v[5]; // 0x0
  };
} NUFPARPOS;
