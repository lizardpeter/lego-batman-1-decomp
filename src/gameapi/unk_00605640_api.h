#pragma once
// What other files use of gameapi/unk_00605640.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct Byte9e1View;
struct Unk00608980Obj;
struct Unk00606ea0Inner;
struct Unk00606ea0Obj;
struct GameObject_s;
struct Unk00608980Obj;
struct WORLDINFO_s;
struct WhipDrawObj;
struct WhipObjView;
struct GameObject_s;

void Whippers_Draw(WORLDINFO_s *world, void *, f32);
void FUN_00606d20(GameObject_s *o);
void FUN_00606d60(Unk00608980Obj *p, f32 *out);
i32 IsByte9e1NotEight(Byte9e1View *p);
i32 WhipObjCheck(WhipObjView *o);
Unk00606ea0Inner *Unk_00606ea0(Unk00606ea0Obj *obj, i32 *out);
i32 Unk_00607140(GameObject_s *obj, i32 flag);
void FUN_006071b0(WhipDrawObj *o);
i32 FUN_00608980(Unk00608980Obj *o);
