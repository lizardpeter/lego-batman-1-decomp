#pragma once
// What other files use of batman/aiconditions_unk.cpp.

#include "../nu2api/nucore/common.h"

struct AILOCATOR;
struct AIPATHINFO_s;
struct AIPATH_s;
struct AISYS_s;
struct AiAlertObj;
struct AiMaskOwner;
struct DynGroup;
struct DynPathInfo;
struct GameObject_s;
struct PLAYERITEMTYPE_s;
struct Unk447f30View;
struct Unk448a10Owner;
struct UnkPlayerSlotView;
struct UnkTargetView;
struct nugspline_s;
struct nuvec_s;

void AlertSurroundingCreatures(AiAlertObj *obj, nuvec_s *pos, i32 flag);
void AiApplyMask(AiMaskOwner *owner);
void AIPathCnxControlSysReset(Unk447f30View *system);
i32 oneAtOnce_CanAttack(GameObject_s *obj, GameObject_s *target);
f32 oneAtOnce_GetHoldRange(GameObject_s *owner);
void oneAtOnce_SetNumAttackers(i32 attackers);
void oneAtOnce_SetAttackersPerRow(i32 attackers);
void UnkSetClampedF32(f32 x);
void UnkSetClampedF32B(f32 x);
GameObject_s *AddDynamicCreature(i32 model, nuvec_s *position, i32 angle,
                                 char *script_name, DynPathInfo *path_info,
                                 DynGroup *group, i32 set_on_surface,
                                 nugspline_s *spline, nuvec_s *spline_offset,
                                 i32 spline_mode, i32 creature_set,
                                 PLAYERITEMTYPE_s *item);
void AISysGetPathPos2(AISYS_s *system, nuvec_s *position,
                      AIPATHINFO_s *path_info, nuvec_s *path_position,
                      AIPATH_s *path, i32 mask);
i32 FUN_00449f70(void);
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
AILOCATOR *LocalGetRandomLocator(AILOCATOR **locators, i32 count,
                                 f32 clip_radius, nuvec_s *position,
                                 f32 max_distance, i32 outside_camera,
                                 f32 max_delta_y, f32 min_delta_y);
nuvec_s *FUN_00447740(char *ctx, char *obj);
