#pragma once
// What other files use of gameapi/gizmoblowups_unk.cpp.

#include "../nu2api/nucore/common.h"

struct BlowupTarget_s;
struct BoltObj_s;
struct GIZMOBLOWUPTYPE_s;
struct GIZMOBLOWUP_s;
struct GameObject_s;
struct GameObject_s;
struct GameObject_s;
struct GameObject_s;
struct Unk5dec50Obj;
struct Unk5dec50World;
struct WORLDINFO_s;
struct bolt_s;
struct nuvec_s;

void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);
void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);
void GizmoBlowUp_AddEffects(nuvec_s *position, GIZMOBLOWUP_s *blowup, i32 count,
                            i32 flags, GameObject_s *object);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 hit_context);
void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);
GIZMOBLOWUPTYPE_s *GizmoBlowup_FindType(char *name, WORLDINFO_s *world);
BlowupTarget_s *GizmoBlowUpOpponent(GameObject_s *game_object, f32 range,
                                    f32 extra_radius, f32 minimum_radius,
                                    i32 mode, i32 mask, i32 value, i32 require,
                                    i32 exclude, i32 no_sa8,
                                    BlowupTarget_s *only);
iptr GizmoBlowUp_Hit(BoltObj_s *owner, nuvec_s *points, i32 count, f32 radius,
                     nuvec_s *minimum, nuvec_s *maximum, bolt_s *bolt_ptr,
                     i32 as_bolt, u8 *hit_flags);
GIZMOBLOWUP_s *GizmoBlowUp_FindFromPlatID(WORLDINFO_s *world, i32 platform_id);
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);
GIZMOBLOWUP_s *FUN_005dda90(f32 *pos, f32 *dir, f32 radius, i32 angle, i32 xz,
                            u32 require, u32 exclude);
void *FUN_005ddcd0(GameObject_s *object, nuvec_s *position, nuvec_s *direction,
                   f32 radius, f32 range_squared, i32 directional, i32 planar,
                   i32 bolt_id, i32 require);
i32 FUN_005de070(WORLDINFO_s *world, GameObject_s *obj);
void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type_index,
                           nuvec_s *position);
i32 GizmoBlowupGetTypeFromNameTableId(WORLDINFO_s *world, i32 name_id);
char *FUN_005de890(WORLDINFO_s *world, nuvec_s *position, f32 range,
                   i32 require);
Unk5dec50Obj *FindNearestGizmoBlowUpRadius(Unk5dec50World *world, f32 *pos,
                                           f32 radius);
i32 ObjHitObj_Flags(GameObject_s *object);
i32 CannotKill(GameObject_s *obj);
i32 NoLayerKill(GameObject_s *o);
