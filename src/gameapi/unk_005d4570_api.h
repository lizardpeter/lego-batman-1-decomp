#pragma once
// What other files use of gameapi/unk_005d4570.cpp.

#include "../nu2api/nucore/common.h"

struct HINT;
struct Sel005d5150;
struct Unk5d51e0Hint;

HINT *Hint_FindHint(i32 id);
i32 Hint_isAvailable(i32 id);
u32 Hint_isComplete(i32 id);
void HintSys_Setup_005d4d90(void *fn, i32 a, i32 b, i32 c);
void Hint_CancelCurrent(void);
void Unk_ClearHintFloat_005d50e0(void);
i32 FUN_005d5150(Sel005d5150 *s);
void Hint_SetHint(Unk5d51e0Hint *h, i32 force, i32 arg3);
