#pragma once
// What other files use of gameapi/unk_00659930.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct Unk0065a0a0Obj;
struct GameObject_s;
struct GameObject_s;
struct GameObject_s;
struct Unk65a100Input;
struct GameObject_s;

void FUN_00659c10(GameObject_s *obj);
i32 FUN_00659d40(GameObject_s *obj, u16 input);
void ReleasePush(GameObject_s *obj);
i32 FUN_0065a0a0(Unk0065a0a0Obj *obj);
i32 FUN_0065a100(GameObject_s *obj, Unk65a100Input *input);
void PushCode(GameObject_s *object, i32 allow_push);
