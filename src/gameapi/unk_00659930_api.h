#pragma once
// What other files use of gameapi/unk_00659930.cpp.

#include "../nu2api/nucore/common.h"

struct Unk659d40Obj;
struct Unk0065a0a0Obj;
struct Unk659c10Obj;
struct Unk659d40Obj;
struct Unk659d40Obj;
struct Unk65a100Input;
struct Unk65a100Obj;

void FUN_00659c10(Unk659c10Obj *obj);
i32 FUN_00659d40(Unk659d40Obj *obj, u16 input);
void ReleasePush(Unk659d40Obj *obj);
i32 FUN_0065a0a0(Unk0065a0a0Obj *obj);
i32 FUN_0065a100(Unk65a100Obj *obj, Unk65a100Input *input);
void PushCode(Unk659d40Obj *object, i32 allow_push);
