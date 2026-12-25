#pragma once
// What other files use of gameapi/customiser_unk.cpp.

#include "../nu2api/nucore/common.h"

struct CustOwner00612c20;
struct Obj00610df0;
struct Obj00612960;

i32 Customiser_GetUnk00acacf4(void);
void Unk_0060ff20(i32 i, i32 v);
u8 *Unk_0060ff90(i32 idx, i32 saved);
void FUN_00610df0(Obj00610df0 *obj, f32 *matrices);
void CustomiserFlushMaterials(i32 a);
void FUN_00612960(Obj00612960 *o, i32 a, i32 b, f32 off);
void FUN_00612c20(CustOwner00612c20 *owner);
void Customiser_CopyNames_006145d0(void);
