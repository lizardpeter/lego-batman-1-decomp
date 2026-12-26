#pragma once
// What other files use of gameapi/unk_005f8a40.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct Obj005f8fb0;
struct Obj005f9ce0;
struct Unk5f8e80View;
struct Unk5f9000View;
struct Unk5f9060View;
struct Unk5f9090View;

void FUN_005f8b20(i32 *p);
i32 Obj_CheckSurfaceHeight(Obj005f8fb0 *obj);
i32 Unk_005f9000(Unk5f9000View *o);
i32 FUN_005f9060(Unk5f9060View *o);
void FUN_005f9090(Unk5f9090View *o, i32 flag);
i32 FindNameInTable(const char *name);
i32 FindNameInTable2(const char *name);
i32 FUN_005f9990(char *obj, i32 flag);
void FUN_005f9b90(char *obj);
i32 FUN_005f9ce0(Obj005f9ce0 *o, u16 a2, f32 a3, f32 a4, f32 a5);
void FUN_005f9e70(char *obj, f32 *vec);
void Unk_005fa130(char *);
i32 SetObjOnSurface(GameObject_s *o, i32 mode);
