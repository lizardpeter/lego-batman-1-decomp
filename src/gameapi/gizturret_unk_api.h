#pragma once
// What other files use of gameapi/gizturret_unk.cpp.

#include "../nu2api/nucore/common.h"

union variptr_u;
struct charconst;
struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
struct GIZTURRETSYS_s;
struct GIZTURRET_s;
struct TurretOwnerView;
struct TurretResetWorld;
struct Unk006619f0Sys;
struct Unk006619f0World;
struct WORLDINFO_s;
struct gizaimessagesys_s;
struct nuvec_s;

void *GizTurrets_ReserveBufferSpace(WORLDINFO_s *world);
void GizTurrets_Reset(TurretResetWorld *world, GIZTURRETSYS_s *system,
                      void *progress_pointer);
void GizTurrets_Draw(Unk006619f0World *world, Unk006619f0Sys *sys, f32);
GIZTURRET_s *GizTurret_FindByName(GIZTURRETSYS_s *system, char *name);
i32 GizTurrets_Hit(void *world, GIZTURRET_s *turret, nuvec_s *hit_position,
                   iptr player, i32 damage);
i32 GizTurrets_TotalScore(TurretOwnerView *owner);
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name,
                                  GIZAIMESSAGE_s *message);
GIZAIMESSAGESYS_s *CreateGizAIMessageSys(VARIPTR *buffer, VARIPTR *buffer_end,
                                         i32 count);
