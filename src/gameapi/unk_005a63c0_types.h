#pragma once

// Types of unk_005a63c0.cpp that other files use too.

#include "../nu2api/nucore/common.h"

struct Unk5a64b0Entry;
struct Unk5a64b0Block {
  Unk5a64b0Entry *entries;
};

struct Unk5a64b0Entry {
  char *name;
  char pad4[0x94 - 4];
  iptr name1;
  iptr name2;
  i16 sfx1;
  i16 sfx2;
};
