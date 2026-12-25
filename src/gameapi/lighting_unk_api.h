#pragma once
// What other files use of gameapi/lighting_unk.cpp.

#include "../nu2api/nucore/common.h"

struct CreditsObj_s;
struct GIZMOBLOWUP_s;
struct GameObject_s;
struct LightView_0063fc00;
struct LightingWorld_s;
struct SnakeObject_s;
struct Unk_0063fc20Obj;
struct Unk_0063fc20Vec;
struct Unk_0063fc80Owner;
struct Unk_0063fc80Src;

void FUN_0063faa0(i32);
void Light_SetBit0(LightView_0063fc00 *l, i32 on);
void Unk_0063fc20(Unk_0063fc20Obj *o, Unk_0063fc20Vec *v);
void FUN_0063fc80(Unk_0063fc80Owner *o, Unk_0063fc80Src *s, i32 id);
void LightingWorldFreeBuf(LightingWorld_s *w);
void FUN_00641da0(SnakeObject_s *object);
void Particles_DumpAreaPage(void);
void FUN_00644650(CreditsObj_s *);
void SuperCarry_Start(GameObject_s *obj, GIZMOBLOWUP_s *blowup, i32 immediate);
i32 FUN_00644dc0(GameObject_s *obj, f32 speed, u16 target);
i32 FUN_006451c0(GameObject_s *obj, u16 target);
void Unk_0063fea0(...);
