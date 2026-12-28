#pragma once
// What other files use of gameapi/supercounter_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GIZMO_s;
struct SCGizmoPickup;
struct SUPERCOUNTER;
struct SC_PICKUP;
struct SC_WORLD2;
struct SUPERCOUNTER;
struct Unk00653000Obj;
struct WORLDINFO_s;
struct nuvec_s;

u8 *SuperCounters_FindPickup(u8 *world, void *gizmo, nuvec_s *position,
                             u8 **out);
void SuperCounter_ActivateGizmoPickup(GIZMO_s *gizmo,
                                      SCGizmoPickup *gizmo_pickup);
SUPERCOUNTER *SuperCounter_FindFromNameAndLevel(char *name, SC_WORLD2 *world,
                                                SC_PICKUP **pickup_out);
i32 SuperCounter_AnyCollected(SUPERCOUNTER *counter_, WORLDINFO_s *world_);
i32 SuperCounter_CharCheck(iptr id1, nuvec_s *pos, i32 id3, char *base,
                           char *mask, i32 count);
i32 SuperCounter_AreaStatus(i32 id, SUPERCOUNTER *obj, u16 *mask);
i32 SuperCounter_AreaCheck(nuvec_s *pos, i32 id, char *base, char *mask,
                           i32 count);
void Unk_00653440(char *);
