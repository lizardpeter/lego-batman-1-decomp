#pragma once
// What other files use of gameapi/techno_unk.cpp.

#include "../nu2api/nucore/common.h"

struct nuvec_s;
struct GRAPPLE_s;
struct GameObject_s;
struct GrappleMoveObj;
struct TechnoArrayWorld_005a7e40;
struct TechnoSteerView;
struct TechnoView_005ade50;
struct Unk005ade70;
struct Unk_GameObject112c;

i32 FUN_005a7cc0(TechnoSteerView *obj);
void *FUN_005a7dd0(char *obj);
void Technos_LateUpdate(TechnoArrayWorld_005a7e40 *world, void *, f32);
char *FindGameObjectByOwner(i32 a, char *skip, i32 c);
void FUN_005aa370(void *a, i32 b);
void Grapples_Update(char *world, void *, f32);
GRAPPLE_s *DynamicGrapple_Attach(void *object, u8 value);
GRAPPLE_s *DynamicGrapple_Detach(void *object);
void Grapple_MoveObject(GrappleMoveObj *obj);
i32 FUN_005adc70(char *self);
void Techno_SetUnk15c2(TechnoView_005ade50 *t);
i32 Unk_005ade70(Unk005ade70 *o, f32 *out);
void FUN_005adeb0(char *o, nuvec_s *out);
i32 Techno_FindOperator(void *target, Unk_GameObject112c **pad,
                        GameObject_s **operator_object);
