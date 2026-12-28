#pragma once
// What other files use of gameapi/unk_006334f0.cpp.

#include "../nu2api/nucore/common.h"

struct GIZMOPICKUPSYS_s;
struct GameObject_s;
struct WORLDINFO_s;
struct nuvec_s;

GIZMOPICKUPSYS_s *GetGizmoPickupSys(void);
i32 FUN_006338d0(WORLDINFO_s *o);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_types, i32 panel);
void GizmoPickups_Draw(char *obj, void *, f32);
