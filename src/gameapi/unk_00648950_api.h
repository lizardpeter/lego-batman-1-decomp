#pragma once
// What other files use of gameapi/unk_00648950.cpp.

#include "../nu2api/nucore/common.h"

struct EpLevelEntry;
struct EDATA_s;

i32 FUN_00648d80(EDATA_s *o, u32 mask, u32 value);
i32 FUN_00648e40(u8 mask, i32 *total);
i32 Episode_CountOpenAreas(EpLevelEntry *list, i32 *num_done);
