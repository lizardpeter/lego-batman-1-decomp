// batman/unk_0048a7c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_0048a7c0_api.h"

#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/gizmoblowups_unk_vars.h"
#include "../gameapi/unk_005b6c50_vars.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include <stddef.h>

#include "../gameapi/bolts_unk_api.h"
#include "../gameapi/gamemessages_unk_api.h"
#include "../gameapi/gamepads_unk_api.h"
#include "../gameapi/gizmoblowups_unk_api.h"
#include "../gameapi/terrain_unk_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "levels_unk_vars.h"
#include "move_unk_api.h"
#include "unk_004ff120_api.h"
#include "../gameapi/bolt_unk.h"
#include "../gameapi/bolts_unk_types.h"
#include "worldinfo_unk.h"
#include "../gameapi/gameobject_unk.h"

// FUNCTION: LEGOBATMAN 0x0048a7c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0048a7c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

typedef ADDGIZMOTYPE *(*REGISTERGIZMOTYPEFN)(i32 type_id);

// GLOBAL: LEGOBATMAN 0x00ab07f4
extern GIZMOTYPES *gizmotypes;

void RegisterGizmoTypes(variptr_u *buffer, variptr_u *buffer_end,
                        REGISTERGIZMOTYPEFN *register_gizmo_type_fns,
                        i32 unknown);

ADDGIZMOTYPE *GizObstacles_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizBuildIts_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *NewBlowup_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizmoPickups_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Shards_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Signals_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Grapples_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *TightRopes_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Ledges_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Levers_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Spinner_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Technos_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *SecurityDoors_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Attractos_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizMiniCut_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Tubes_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *ZipUps_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTurrets_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *AIProcessor_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTimer_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizRandom_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizSpecial_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Door_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizAIMessage_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *PushBlocks_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *EdGizShadowMachine_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Portal_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizFlock_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Plugs_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizPanel_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizBombGen_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTorpMachine_RegisterGizmo(i32 type_id);

// FUNCTION: LEGOBATMAN 0x0048a7f0
void RegisterLswGizmoTypes(variptr_u *buffer, variptr_u *buffer_end) {
  REGISTERGIZMOTYPEFN functions[33];
  functions[0] = GizObstacles_RegisterGizmo;
  functions[1] = GizBuildIts_RegisterGizmo;
  functions[2] = NewBlowup_RegisterGizmo;
  functions[3] = GizmoPickups_RegisterGizmo;
  functions[4] = Shards_RegisterGizmo;
  functions[5] = Signals_RegisterGizmo;
  functions[6] = Grapples_RegisterGizmo;
  functions[7] = TightRopes_RegisterGizmo;
  functions[8] = Ledges_RegisterGizmo;
  functions[9] = Levers_RegisterGizmo;
  functions[10] = Spinner_RegisterGizmo;
  functions[11] = Technos_RegisterGizmo;
  functions[12] = SecurityDoors_RegisterGizmo;
  functions[13] = Attractos_RegisterGizmo;
  functions[14] = GizMiniCut_RegisterGizmo;
  functions[15] = Tubes_RegisterGizmo;
  functions[16] = ZipUps_RegisterGizmo;
  functions[17] = GizTurrets_RegisterGizmo;
  functions[18] = AIProcessor_RegisterGizmo;
  functions[19] = GizTimer_RegisterGizmo;
  functions[20] = GizRandom_RegisterGizmo;
  functions[21] = GizSpecial_RegisterGizmo;
  functions[22] = Door_RegisterGizmo;
  functions[23] = GizAIMessage_RegisterGizmo;
  functions[24] = PushBlocks_RegisterGizmo;
  functions[25] = EdGizShadowMachine_RegisterGizmo;
  functions[26] = Portal_RegisterGizmo;
  functions[27] = GizFlock_RegisterGizmo;
  functions[28] = Plugs_RegisterGizmo;
  functions[29] = GizPanel_RegisterGizmo;
  functions[30] = GizBombGen_RegisterGizmo;
  functions[31] = GizTorpMachine_RegisterGizmo;
  functions[32] = NULL;
  RegisterGizmoTypes(buffer, buffer_end, functions, 12);
}

struct GameObject_s;
struct BOLT_s;
struct nupad_s;

struct BTSys_s;
// GLOBAL: LEGOBATMAN 0x00962094
extern BTSys_s *BoltSys;
// GLOBAL: LEGOBATMAN 0x00aca574
extern iptr VehicleArea;

typedef void *(*UnkGizmoBestBoltTargetFn)(GIZMOSET *set, f32 *distance,
                                          nuvec_s *target_position,
                                          nuvec_s *target_velocity,
                                          char *object, nuvec_s *position,
                                          nuvec_s *direction, f32 radius,
                                          f32 range_squared, i32 directional,
                                          i32 planar, i32 bolt_id);
typedef i32 (*UnkGizmoBoltHitFn)(void *world, void *data, void *owner,
                                 nuvec_s *points, i32 mode, f32 radius,
                                 nuvec_s *minimum, nuvec_s *maximum,
                                 bolt_s *bolt, i32 a, u8 *hit_flags);

struct WORLDINFO_s;
// FUNCTION: LEGOBATMAN 0x0048a980
i32 GizmoSys_SetBestBoltTarget(GIZMOSYS_s *system, WORLDINFO_s *world,
                               char *object, nuvec_s *position,
                               nuvec_s *direction, f32 radius,
                               f32 range_squared, i32 directional, i32 planar,
                               i32 bolt_id) {
  GIZMOTYPE *type;
  GIZMOSET *set;
  void *best = NULL;
  void *previous = NULL;
  void *target;
  f32 best_distance = 1e9f;
  f32 distance;
  nuvec_s best_position;
  nuvec_s best_velocity;
  nuvec_s previous_position;
  nuvec_s previous_velocity;
  nuvec_s target_position;
  nuvec_s target_velocity;
  i32 i;
  if (gizmotypes != NULL && system != NULL && object != NULL &&
      (ObjHitObj_Flags((GameObject_s *)object) & 0x800) != 0) {
    type = gizmotypes->types;
    set = system->sets;
    for (i = 0; i < gizmotypes->count; ++i, ++type, ++set) {
      if (type->fns.get_best_bolt_target_fn == NULL) {
        continue;
      }
      target = ((UnkGizmoBestBoltTargetFn)type->fns.get_best_bolt_target_fn)(
          set, &distance, &target_position, &target_velocity, object, position,
          direction, radius, range_squared, directional, planar, bolt_id);
      if (target == NULL) {
        continue;
      }
      if (target == ((GameObject_s *)object)->collision_target) {
        previous = target;
        previous_position = target_position;
        previous_velocity = target_velocity;
      } else if (distance < best_distance) {
        best = target;
        best_position = target_position;
        best_velocity = target_velocity;
        best_distance = distance;
      }
    }
    if (best != NULL) {
      ((GameObject_s *)object)->attack_target_position = best_position;
      ((GameObject_s *)object)->attack_target_velocity_1114 = best_velocity;
      ((GameObject_s *)object)->flags130c |= 0x800;
      ((GameObject_s *)object)->collision_target =
          VehicleArea != 0 ? NULL : best;
      return 1;
    }
    if (previous != NULL) {
      ((GameObject_s *)object)->attack_target_position = previous_position;
      ((GameObject_s *)object)->attack_target_velocity_1114 = previous_velocity;
      ((GameObject_s *)object)->flags130c |= 0x800;
      ((GameObject_s *)object)->collision_target =
          VehicleArea != 0 ? NULL : previous;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0048aca0
i32 GizmoSys_BoltHit(GIZMOSYS_s *system, void *world, bolt_s *bolt,
                     nuvec_s *points, nuvec_s *minimum, nuvec_s *maximum,
                     f32 radius, u8 *hit_flags) {
  nuvec_s *hit_points;
  i32 mode;
  i32 i;
  GIZMOTYPE *type;
  GIZMOSET *set;
  if (bolt->flags & 0x200) {
    hit_points = points + 1;
    mode = 1;
  } else {
    hit_points = points;
    mode = 3;
  }
  if (gizmotypes != NULL && system != NULL && (bolt->hit_flags & 0x800) != 0) {
    type = gizmotypes->types;
    set = system->sets;
    for (i = 0; i < gizmotypes->count; ++i, ++set, ++type) {
      if (type->fns.bolt_hit_fn != NULL &&
          ((UnkGizmoBoltHitFn)type->fns.bolt_hit_fn)(
              world, set->data, bolt->owner_4, hit_points, mode, radius,
              minimum, maximum, bolt, 1, hit_flags) != 0) {
        ((BTSys_s *)BoltSys)->debris_10(bolt, points, -1, NULL, 0);
        if (bolt->owner_4 != NULL) {
          NewRumble(*bolt->owner_4_->f_112c__, 0.6f, 0);
        }
        Bolt_End((bolt_s *)bolt, 1);
        Bolt_PlayHitSfx((bolt_s *)bolt);
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0048ae10
i32 FUN_0048ae10(char *obstacle, char *object) {
  i32 flags = *(i32 *)(obstacle + 0x94);
  if ((flags & 1) &&
      *(u8 *)(*(char **)(*(char **)(object + 0x54) + 0x24) + 0x22b) != 5) {
    return 1;
  }
  if ((flags & 2) && *(void (**)(void *))(*(char **)(object + 0x54) + 0x18) !=
                         (void (*)(void *))Move_BEAST) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0048ae60
void Unk_0048ae60(char *obstacle, i32 on) {
  if (on == 1) {
    if (*(u8 *)(obstacle + 0x94) & 1) {
      *(u32 *)(obstacle + 0x90) |= 0x800;
    } else {
      *(u32 *)(obstacle + 0x90) &= ~0x800u;
    }
  }
}

extern void (*g_unk00ab06e4)(void *world, void *obstacle);

void FUN_005d4480(struct FancyView_005d4480 *v, struct nuvec_s *pos, f32 scale);
extern WORLDINFO_s *WORLD;
extern f32 AreaPickupScale;
extern i8 g_unk009ce749;

// GLOBAL: LEGOBATMAN 0x0093648c
extern u16 g_unk0093648c;
// GLOBAL: LEGOBATMAN 0x009364c0
extern u16 g_unk009364c0;
// GLOBAL: LEGOBATMAN 0x009364c4
extern u16 g_unk009364c4;
// GLOBAL: LEGOBATMAN 0x00936548
extern u16 g_unk00936548;
// GLOBAL: LEGOBATMAN 0x009ca128
struct GIZOBSTACLE_s;
// GLOBAL: LEGOBATMAN 0x009ca854
extern void *g_unk009ca854;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x009cf40c
extern GameObject_s *g_unk009cf40c;

// FUNCTION: LEGOBATMAN 0x0048aea0
static i32 Unk_0048aea0(char *obstacle, char *object, u8 *state) {
  u32 flags = *(u32 *)(obstacle + 0x94);
  if (flags & 0x20) {
    if (state != 0 && !(*state & 0x20))
      return 1;
    return 0;
  }
  if (flags & 0x40)
    return *(u16 *)(object + 0x15b0) != g_unk009364c0;
  if (flags & 0x80) {
    u16 id = *(u16 *)(object + 0x15b0);
    if (id != g_unk009364c4 && id != g_unk00936548)
      return 1;
    return 0;
  }
  if (WORLD->f12c_12c == ((iptr)g_unk009ca854) &&
      (iptr)obstacle == ((iptr *)&g_fa0.f_0[0])[0] &&
      ((iptr)g_unk009cf40c) == 0)
    return 0;
  if (flags & 0x100)
    return *(u16 *)(object + 0x15b0) != g_unk0093648c;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0048af80
void Unk0048af80(void *unused, char *obj) {
  if ((*(u8 *)(obj + 0x94) & 2) && (*(u8 *)(obj + 0xc8) & 1) &&
      *(i32 *)(*(char **)(obj + 0x34) + 0x18) != 2 &&
      !(*(u8 *)(obj + 0x98) & 1)) {
    Transform_DrawTarget(g_unk009ce749, 0, (nuvec_s *)(obj + 0x28),
                         (f32)(*(f32 *)(obj + 0x6c) * (f64)1.4f), 0.4f);
  }
  if ((*(u8 *)(obj + 0x94) & 0x10) && (*(u8 *)(obj + 0xc8) & 1) &&
      *(i32 *)(*(char **)(obj + 0x34) + 0x18) != 2) {
    u32 pos[3];
    pos[0] = *(u32 *)(obj + 0x28);
    pos[1] = *(u32 *)(obj + 0x2c);
    pos[2] = *(u32 *)(obj + 0x30);
    f64 scale = WORLD->area_130 != 0 ? *(f32 *)(WORLD->area_130 + 0xb8)
                                     : AreaPickupScale;
    char *m = (char *)AddGameMessage(g_unk00936e6c[1], (nuvec_s *)pos,
                                     scale * (*(const f32 *)&g_unk00960c94), 0,
                                     0.0f, 0, 0x7f, 0xff, 0x10c7, 0.0f);
    if (m != 0) {
      *(void **)(m + 0x110) = (void *)FUN_005d4480;
      *(u8 *)(m + 0xf4) = 0;
      *(u8 *)(m + 0xf5) = 0x7f;
      *(u8 *)(m + 0xf6) = 0xff;
      *(u8 *)(m + 0xf7) =
          (u8)(NuPowCached(0.75f, 1.0f) *
               ((g_unk00a96078 * (f64)0.2f + (f64)0.8f) * 128.0));
    }
  }
  *(u32 *)(obj + 0x98) = 0;
}

// FUNCTION: LEGOBATMAN 0x0048b190
void InitObstacleCallbacks(void) {
  (*(void (**)(void *world, void *obstacle)) & g_unk00ab06d8) =
      (void (*)(void *, void *))Unk_0048aea0;
  g_unk00ab06e4 = (void (*)(void *, void *))Unk0048af80;
}

struct WORLDINFO_s;
extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" void EdFileWrite(void *data, i32 len);
extern "C" i32 EdFileClose(void);

// FUNCTION: LEGOBATMAN 0x0048b1b0
i32 GizmoSysWriteWastage(GIZMOSYS_s *sys, char *path) {
  char line[0x40];
  char text[0x200];
  char *world = (char *)WorldInfo_CurrentlyActive();
  if (gizmotypes != 0) {
    EdFileSetMedia(1);
    if (EdFileOpen(path, 1) != 0) {
      NuStrCpy(text, "Current actual usage:\n\n");
      NuSPrintf(line, "maxgizmoblowups %d\n",
                ((WORLDINFO_s *)world)->gizmo_blowup_count);
      NuStrCat(text, line);
      NuSPrintf(line, "maxgizmoblowuptypes %d\n",
                ((WORLDINFO_s *)world)->gizmo_blowup_type_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_pickups %d\n",
                *(char **)&((WORLDINFO_s *)world)->p5220
                    ? ((WORLDINFO_s *)world)->p5220->count
                    : 0);
      NuStrCat(text, line);
      NuSPrintf(line, "max_obstacles %d\n",
                *(char **)&((WORLDINFO_s *)world)->obstacles
                    ? *(u16 *)(*(char **)&((WORLDINFO_s *)world)->obstacles + 8)
                    : 0);
      NuStrCat(text, line);
      NuSPrintf(line, "max_levers %d\n", ((WORLDINFO_s *)world)->lever_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_technos %d\n", ((WORLDINFO_s *)world)->techno_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_zipups %d\n", ((WORLDINFO_s *)world)->zipup_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_grapples %d\n",
                ((WORLDINFO_s *)world)->grapple_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_ledges %d\n", ((WORLDINFO_s *)world)->ledge_count);
      NuStrCat(text, line);
      NuSPrintf(
          line, "max_securitydoors %d\n",
          *(char **)&((WORLDINFO_s *)world)->securitydoor_sys
              ? *(i32 *)(*(char **)&((WORLDINFO_s *)world)->securitydoor_sys +
                         4)
              : 0);
      NuStrCat(text, line);
      NuSPrintf(line, "max_tubes %d\n", ((WORLDINFO_s *)world)->tube_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_teleports %d\n",
                ((WORLDINFO_s *)world)->teleport_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_plugs %d\n",
                *(char **)&((WORLDINFO_s *)world)->plug_sys
                    ? *(i32 *)(*(char **)&((WORLDINFO_s *)world)->plug_sys + 4)
                    : 0);
      NuStrCat(text, line);
      NuSPrintf(line, "max_whippers %d\n",
                ((WORLDINFO_s *)world)->whipper_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_gizpanels %d\n",
                *(char **)&((WORLDINFO_s *)world)->gizpanel_sys
                    ? **(i32 **)&((WORLDINFO_s *)world)->gizpanel_sys
                    : 0);
      NuStrCat(text, line);
      char *flocks = *(char **)&((WORLDINFO_s *)world)->gizflock_sys;
      if (flocks != 0) {
        NuSPrintf(line, "max_flocks %d\n", *(u16 *)(flocks + 4));
        NuStrCat(text, line);
        NuStrCat(text, line);
        NuStrCat(text, line);
      } else {
        NuStrCat(text, "max_flocks 0\n");
        NuStrCat(text, "max_flock_antinodes 0\n");
        NuStrCat(text, "max_flock_creatures 0\n");
      }
      EdFileWrite(text, NuStrLen(text));
      EdFileClose();
      return 1;
    }
  }
  return 0;
}
