#pragma once
// What other files use of gameapi/unk_00631020.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct Unk631040Obj;
struct Unk631120Obj;
struct Unk631670Obj;
struct Unk631c30Obj;
struct nuvec_s;

void Unk631040(Unk631040Obj *obj, f32 *m, nuvec_s *out);
void FUN_00631120(Unk631120Obj *obj);
void FUN_00631960(GameObject_s *object);
i32 FUN_00631c30(Unk631c30Obj *o);
