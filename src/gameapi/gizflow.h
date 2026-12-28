#pragma once

#include "../nu2api/nucore/common.h"

struct FLOWBOX;

// TCS layout, from saga-pc legoapi/gizmo/base/gizactions.h
typedef struct GIZFLOW {     // size 0x10
  void *gizmo_sys;           // 0x0
  i32 flowbox_count;         // 0x4
  struct FLOWBOX *flowboxes; // 0x8
  u8 frame;                  // 0xc
  u8 pointers_need_reset;    // 0xd
} GIZFLOW;
