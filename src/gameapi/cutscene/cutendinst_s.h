#pragma once

#include "../../nu2api/nucore/common.h"
#include "../gameapi_types.h"

struct CutEndScene_s;

struct CutEndInst_s {
  char pad0[0x58];
  CutEndScene_s *scene;
  char pad5c[0x88 - 0x5c];
  u32 flags_88;
  u32 flags_8c;
  f32 f90;
  f32 f94;
  char pad98[4];
  u8 *p9c;
  char pada0[4];
  i32 ia4;
  void *ia8;
};
