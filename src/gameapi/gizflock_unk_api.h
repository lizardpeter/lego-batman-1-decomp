#pragma once
// What other files use of gameapi/gizflock_unk.cpp.

#include "../nu2api/nucore/common.h"

struct Ent006662d0;
struct Entry006663a0;
struct GizFlockAllocOwner;
struct Owner006663a0;
struct Set00667340;
struct WORLDINFO_s;
struct sGizFlock;
struct sGizFlockSys;

Ent006662d0 *GizFlock_FindAntinodeByName(const char *name);
void GizFlock_ActivateAntinode(char *p, i32 on);
Entry006663a0 *GizFlock_AddDynamicAntinodeSphere(Owner006663a0 *o,
                                                 Entry006663a0 *src, f32 val);
void GizFlock_CalcSplineLengths(WORLDINFO_s *p);
void GizFlockSpline_SetLengthPtr(WORLDINFO_s *p, iptr *q);
void GizFlock_StoreProgress(i32 enable, Set00667340 *set, u32 *bits);
void FUN_00667c60(void *world, sGizFlock *f);
void FUN_006696e0(void *world, sGizFlock *f);
void GizFlock_UpdateAllBoids(void *unused, sGizFlockSys *sys, f32);
char *FUN_0066b920(GizFlockAllocOwner *owner, u16 value);
sGizFlockSys *GizFlock_ReserveBufferSpace(WORLDINFO_s *world);
