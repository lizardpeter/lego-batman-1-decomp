#pragma once
// What other files use of gameapi/unk_005dfcf0.cpp.

#include "../nu2api/nucore/common.h"

struct Unk5e1490Obj;
struct Unk5e1e80;
struct Unk5e1ed0;
struct Unk5e1f10Link;
struct Unk5e1f10World;

void FUN_005e1490(void *world, Unk5e1490Obj *obj);
i32 Unk5e1e80_Calc(Unk5e1e80 *p);
void FUN_005e1ed0(Unk5e1ed0 *p, f32 *out);
void AddLedgeHelper(Unk5e1f10World *world, Unk5e1f10Link *link, i32 id, i32 a,
                    i32 b, i32 mode);
