#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"

struct PLAYERITEMTYPE_s;

struct ThrowItemNode {
  NULISTLNK links;
  PLAYERITEMTYPE_s *type; // 0x8
};
