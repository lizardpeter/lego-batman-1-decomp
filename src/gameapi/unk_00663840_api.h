#pragma once
// What other files use of gameapi/unk_00663840.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct Unk663db0Entry;
struct Unk663e30Obj;
struct Unk663fb0Obj;

Unk663db0Entry *RideObject_FindByObj(GameObject_s *key);
Unk663db0Entry *RideObject_FindAvailable(Unk663e30Obj *obj, i32 flag);
void FUN_00663fb0(void *unused, Unk663fb0Obj *obj);
