#pragma once
// What other files use of batman/unk_004efef0.cpp.

#include "../nu2api/nucore/common.h"

struct PickupHolder_s;
struct SignalObject;
struct Unk004f2810;
struct WORLDINFO_s;

void Signals_Reset(PickupHolder_s *w, i32 unused, char *data);
void Signals_LateUpdate(WORLDINFO_s *world, void *, f32);
char *FindPickupByName(PickupHolder_s *w, char *name);
void Signal_MoveCode(char *world, SignalObject *object);
i32 FUN_004f2810(Unk004f2810 *p);
