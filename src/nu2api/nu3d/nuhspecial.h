// nu2api/nu3d/nuhspecial.h: the 12-byte special handle alone, for headers
// that embed one without needing the scene layouts (nuspecial.h has those).
// After ref/saga/src/nu2api/nu3d/nuhspecial.h.

#pragma once

#include "../nucore/common.h"

struct nugscn_s;
struct nuspecial_s;
struct NUDISPLAYSPECIAL;

struct nuhspecial_s {
  nugscn_s *scene;                   // 0x0
  nuspecial_s *special;              // 0x4
  NUDISPLAYSPECIAL *display_special; // 0x8
};
typedef struct nuhspecial_s NUHSPECIAL;
