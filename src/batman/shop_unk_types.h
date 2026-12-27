#pragma once

// Types of shop_unk.cpp that other files use too.

#include "../nu2api/nucore/common.h"

struct Unk004e59a0Ent {
  i16 id;
  u8 b2;
  i8 b3;
  void *area; // a pointer to a variable that holds an AREADATA_s *
  u32 f8;
};
