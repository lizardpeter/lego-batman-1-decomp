#pragma once

#include "../gameapi/ai/aisys_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct GIZMO_s;

struct AITRIGGERTARGET_s {
  u8 pad0[0x10];
  nuvec_s position; // 0x10
  u8 pad1c[4];
  AIPATHINFO path; // 0x20
  u8 padpath[0x44 - 0x20 - sizeof(AIPATHINFO)];
};

struct Connection00409a20;
struct FlowBox00409a20;
struct Gizmo00409a20;
struct Path00409a20;
struct Locator00409a20 { // size 0x44
  u8 pad0[0x10];
  nuvec_s position; // 0x10
  i32 angle;        // 0x1c
  struct {
    Path00409a20 *path;             // 0x20
    Connection00409a20 *connection; // 0x24
  } path_info;
  u8 pad28[0x44 - 0x28];
};
// 0x254-byte trigger sets at WORLDINFO_s::ai_trigger_set_sys.
struct AITRIGGERSET_s {
  union {
    u8 pad0[4]; // 0x0
    FlowBox00409a20 *flowbox; // 0x0
  };
  union {
    GIZMO_s *triggers[8]; // 0x4
    Gizmo00409a20 *gizmos[8]; // 0x4
  };
  union {
    AITRIGGERTARGET_s targets[8]; // 0x24
    Locator00409a20 locators[8]; // 0x24
  };
  union {
    u8 pad244[0x24c - 0x244]; // 0x244
    i8 trigger_indices[8]; // 0x244
  };
  u8 trigger_count; // 0x24c
  u8 pad_24d[0x24e - 0x24d];
  u16 occupied; // 0x24e
  u16 flags; // 0x250
  u8 pad_252[0x254 - 0x252];
};
