#pragma once
// What other files use of batman/players_unk.cpp.

#include "../nu2api/nucore/common.h"

struct WORLDINFO_s;
struct BOLT_s;
struct GAMECHARACTERDATA_s;
struct GIZFLOW_s;
struct GIZMOSYS_s;
struct GIZMO_s;
struct GameObject_s;
struct GameObject_s;
struct nugscn_s;
struct nuhspecial_s;
struct nuvec_s;

void SetKillPartMom(nuvec_s *momentum);
void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode,
               f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp);
void FUN_0043eab0(GameObject_s *o, i32 a, f32 f);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 probe, i32 ignored);
i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name);
GIZMO_s *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
GIZMO_s *GizmoFindByData(GIZMOSYS_s *gizmo_sys, i32 type_id, void *data);
i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 a, i32 b);
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);
void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 visible,
                        i32 b);
void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo);
i32 GizmoSys_BoltHitPlat(GIZMOSYS_s *gizmo_sys, void *world, BOLT_s *bolt,
                         u8 *hit);
i32 Gizmo_FindNuSpecial(nugscn_s *scene, nuhspecial_s *special, char *name,
                        i32 flags, GIZMOSYS_s *gizmo_sys, char *prefix,
                        char *suffix);
struct GIZFLOW;
void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, GIZFLOW *giz_flow,
                       WORLDINFO_s *world);
void GizmoActivateReverse(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 reverse,
                          i32 visibility, i32 c);
nuvec_s *Player_StartPos(GameObject_s *obj);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);
void SetPlayerControl(GameObject_s *object, i32 on);
i32 MovingBackwards(GameObject_s *object);
void PushAway(nuvec_s *position, f32 radius, iptr minimum, iptr maximum,
              iptr object_, iptr excluded, i32 excluded_count,
              f32 speed_multiplier, i32 flags);
i32 Players_BothActive(void);
i32 AvailableToPlayer(u32 character_flags, u32 ability_flags, u32 flags1144,
                      i32 weapon, i32 (*fn)(GAMECHARACTERDATA_s *),
                      i32 require_all);
i32 SuperWeirdo(GameObject_s *object);
GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
i32 Player_HasInvincibility(GameObject_s *object);
