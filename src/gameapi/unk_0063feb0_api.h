#pragma once
// What other files use of gameapi/unk_0063feb0.cpp.

#include "../nu2api/nucore/common.h"

struct COLLECTID;
struct CollectEntry_s;
struct Unk640aa0List;

i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count);
COLLECTID *CollectIDUnlocked(i32 id);
i32 Collection_Got(i32 id);
i32 AddToCollection(i32 id);
i32 FUN_00640aa0(Unk640aa0List *list, u32 mask, u32 value, i16 *out, i32 *first,
                 i32 *second, i32);
