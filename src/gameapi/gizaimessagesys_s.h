#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"

struct GIZAIMESSAGE_s;

struct GIZAIMESSAGESYS_s {
  i32 count;                // 0x00
  GIZAIMESSAGE_s *messages; // 0x04
  NULISTHDR free_list;      // 0x08
  NULISTHDR active_list;    // 0x10
};
