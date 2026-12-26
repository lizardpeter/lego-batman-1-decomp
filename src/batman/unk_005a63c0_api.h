#pragma once
// What other files use of batman/unk_005a63c0.cpp.

#include "../nu2api/nucore/common.h"

struct TechnoFlagView;
struct TechnoViewTech;
struct TechnoViewWorld;
struct Unk5a7010World;
struct Unk5a73d0World;
struct Unk5a7970Obj;
struct Unk5a7b30Obj;
struct WORLDINFO_s;

void *Technos_ReserveBufferSpace(WORLDINFO_s *world);
void Technos_Reset(Unk5a7010World *world, i32 unused, u32 *mask);
i32 GizTechno_CanUseTechno(TechnoViewWorld *world, TechnoViewTech *techno);
void Technos_EarlyUpdate(Unk5a7010World *world, void *, f32);
void Technos_Draw(Unk5a73d0World *world, void *, f32);
i32 FUN_005a7970(Unk5a7970Obj *obj, i32 anim, f32 *out);
i32 Unk5a7b30(Unk5a7b30Obj *obj);
u32 Techno_GetFlag25(TechnoFlagView *t);
