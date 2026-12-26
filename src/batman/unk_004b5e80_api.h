#pragma once
// What other files use of batman/unk_004b5e80.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct Unk4b5eb0View;
struct Unk4b5ed0Obj;
struct Unk4b5f50Obj;
struct Unk4b6540Obj;
struct WORLDINFO_s;
struct nuvec_s;

i32 GetUnk4b5eb0Flag(Unk4b5eb0View *p);
void GetUnk4b5ed0Pos(Unk4b5ed0Obj *obj, nuvec_s *out);
void FUN_004b5f50(WORLDINFO_s *world, Unk4b5f50Obj *obj, nuvec_s *a, nuvec_s *b,
                  f32 prob);
i32 FUN_004b6410(GameObject_s *a, GameObject_s *b, i32, i32);
void FUN_004b6540(GameObject_s *obj, i32 flag);
