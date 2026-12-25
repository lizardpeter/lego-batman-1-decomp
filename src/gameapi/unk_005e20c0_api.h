#pragma once
// What other files use of gameapi/unk_005e20c0.cpp.

#include "../nu2api/nucore/common.h"

struct Unk5e2130Buf;
struct Unk5e2220Entry;
struct Unk5e2220Table;
struct WORLDINFO_s;

void AIPathCnxHelperSysReset(WORLDINFO_s *ctx, Unk5e2130Buf *b);
Unk5e2220Entry *AIPathCnxHelperSys_AddHelper(Unk5e2220Table *t, i32 id, u8 b,
                                             i32 c, u8 d);
