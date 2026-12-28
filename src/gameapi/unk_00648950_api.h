#pragma once
// What other files use of gameapi/unk_00648950.cpp.

#include "../nu2api/nucore/common.h"

struct EpLevelEntry;
struct Unk00648d80Obj;

i32 FUN_00648d80(Unk00648d80Obj *o, u32 mask, u32 value);
i32 FUN_00648e40(u8 mask, i32 *total);
i32 Episode_CountOpenAreas(EpLevelEntry *list, i32 *num_done);
