#pragma once
// What other files use of gameapi/unk_005e20c0.cpp.

#include "../nu2api/nucore/common.h"

struct Unk5e2130Buf;
struct Unk5e2220Entry;
struct Unk5e2220Table;
struct Unk5e22c0;
struct WORLDINFO_s;

void AIPathCnxHelperSysReset(WORLDINFO_s *ctx, Unk5e2130Buf *b);
Unk5e2220Entry *AIPathCnxHelperSys_AddHelper(Unk5e2220Table *t, iptr id, u8 b,
                                             iptr c, u8 d);
Unk5e2220Entry *
FUN_005e2220(Unk5e2220Table *t, Unk5e22c0 *p, iptr id, u8 a, u8 b,
             i32 (*cb)(Unk5e2220Entry *, Unk5e22c0 *, i32, u8, u8));
i32 FUN_005e22c0(Unk5e22c0 *p, u8 v);
