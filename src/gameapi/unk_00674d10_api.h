#pragma once
// What other files use of gameapi/unk_00674d10.cpp.

#include "../nu2api/nucore/common.h"

struct IdListOwner;
struct WORLDINFO_s;

i32 SpecialSfxLoad(char *path, WORLDINFO_s *world);
void Unk_CollectEntryIds(i32 *out, i32 *out_count, IdListOwner *owner);
