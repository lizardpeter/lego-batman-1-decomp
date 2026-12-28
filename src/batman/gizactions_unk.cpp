// batman/, file unknown: gizmo flow actions (0x00483e20).

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/gameanim_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gizflow_unk_types.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/gameliball.h"
#include "../gameapi/unk_00584780_vars.h"
#include "../gameapi/utilities_unk_vars.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "worldinfo_unk.h"
#include <stddef.h>

#include "../gameapi/ai/aisys/AIBugPit_api.h"
#include "../gameapi/bolts_unk_api.h"
#include "../gameapi/characters_unk_api.h"
#include "../gameapi/cheats_unk_api.h"
#include "../gameapi/cutscene_unk_api.h"
#include "../gameapi/doors_unk_api.h"
#include "../gameapi/edtools/edfile_unk_api.h"
#include "../gameapi/gamelib/terrain_api.h"
#include "../gameapi/gamepads_unk_api.h"
#include "../gameapi/gizmoblowups_unk_api.h"
#include "../gameapi/gizturret_unk_api.h"
#include "../gameapi/hubareainfo_unk_api.h"
#include "../gameapi/lighting_unk_api.h"
#include "../gameapi/gameliball_api.h"
#include "../gameapi/supercounter_unk_api.h"
#include "../gameapi/terrain_unk_api.h"
#include "../gameapi/unk_00584780_api.h"
#include "../gameapi/unk_005b6c50_api.h"
#include "../gameapi/unk_00603a30_api.h"
#include "../gameapi/unk_006320d0_api.h"
#include "../gameapi/unk_006334f0_api.h"
#include "../gameapi/unk_0066ddd0_api.h"
#include "../gameapi/utilities_unk_api.h"
#include "../nu2api/gamelib/unk_0067e270_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/nufile/nufpar_com_unk_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "aiconditions_unk_api.h"
#include "gameobjects_unk_api.h"
#include "gizforce_unk_api.h"
#include "levels_unk_api.h"
#include "move_unk_api.h"
#include "players_unk_api.h"
#include "powerup_unk_api.h"
#include "unk_004395a0_api.h"
#include "unk_004efef0_api.h"
#include "../gameapi/timer_unk.h"

struct GIZFLOW_s;
struct FLOWBOX_s;

struct GIZFLOW_s {
  GIZMOSYS_s *gizmo_sys; // 0x00
};

// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;

void GizObstacle_JumpToEnd(GIZOBSTACLE_s *obstacle);
void GizObstacle_JumpToStart(GIZOBSTACLE_s *obstacle);

extern WORLDINFO_s *WORLD;

// from saga-pc legogame/gizactions.cpp
// FUNCTION: LEGOBATMAN 0x00483070
void GizAction_SetAIState(GIZFLOW_s *unused0, FLOWBOX_s *unused1, char **params,
                          int count) {
  i32 index;
  i32 object_index;
  f32 range_squared = 0.0f;
  i32 type_count = 0;
  i32 matching_type = 0;
  nuvec_s origin = g_unk00ab056c.v000_2;
  GameObject_s *named_object = NULL;
  char *state_name = NULL;
  i32 types[10];
  for (index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "Character");
    if (value != NULL) {
      named_object = GetNamedGameObject(WORLD->aiSys2bf8, value + 10);
    }
    if ((value = NuStrIStr(params[index], "range")) != NULL) {
      value += NuStrLen("range") + 1;
      range_squared = NuAToF(value);
      range_squared *= range_squared;
    } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
      value += NuStrLen("type") + 1;
      i32 global_type = CharIDFromName(value);
      if (global_type != -1) {
        types[type_count++] = global_type;
      }
    } else if ((value = NuStrIStr(params[index], "State")) != NULL) {
      state_name = value + NuStrLen("State") + 1;
    }
  }

  if (state_name == NULL || (type_count <= 0 && !(range_squared > 0.0f))) {
    if (named_object != NULL) {
      ((AISCRIPTPROCESS_s *)named_object->process290)->next_state = AIStateFind(
          state_name, ((AISCRIPTPROCESS_s *)named_object->process290)->script);
    }
    return;
  }
  if (named_object != NULL) {
    origin = named_object->v80;
  }
  for (object_index = 0; object_index < HIGHGAMEOBJECT; ++object_index) {
    nuvec_s difference;
    f32 distance_squared;
    i32 type_index;
    GameObject_s *object;
    if ((Obj[object_index].flags1fc & 1) == 0 ||
        (Obj[object_index].flags1fc & 0x1000) == 0 ||
        (Obj[object_index].flags1f8 & 0x400) == 0) {
      continue;
    }
    object = &Obj[object_index];
    NuVecSub(&difference, &origin, &object->position);
    distance_squared = difference.x * difference.x +
                       difference.y * difference.y +
                       difference.z * difference.z;
    if (type_count != 0) {
      for (type_index = 0; type_index < type_count; ++type_index) {
        if (object->type15b0 == types[type_index]) {
          matching_type = 1;
        }
      }
      if (matching_type != 0 && range_squared > distance_squared) {
        ((AISCRIPTPROCESS_s *)object->process290)->next_state =
            AIStateFind(state_name, ((AISCRIPTPROCESS_s *)object->p4)->script);
      }
    } else if (range_squared > distance_squared) {
      ((AISCRIPTPROCESS_s *)object->process290)->next_state = AIStateFind(
          state_name, ((AISCRIPTPROCESS_s *)object->process290)->script);
    }
  }
}

struct LEVELDATA_s483510 {
  char pad0[0x62];
  i16 idx;
};
extern i32 FreePlay;

// FUNCTION: LEGOBATMAN 0x004833e0
void GizActions_CompleteLevel(GIZFLOW_s *unused0, FLOWBOX_s *unused1,
                              char **params, int count) {
  char *cutscene = 0;
  LEVELDATA_s483510 *level = 0;
  if (netclient != 0)
    return;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "cutscene=");
    if (value != 0) {
      cutscene = value + NuStrLen("cutscene=");
    } else if ((value = NuStrIStr(params[index], "newlevel=")) != 0) {
      value += NuStrLen("newlevel=");
      level = (LEVELDATA_s483510 *)Level_FindByName(value, 0);
    }
  }
  if (FreePlay == 0 && cutscene != 0 &&
      NewCutScene(0, (cutsys_s *)WORLD->cutscene_sys, cutscene, 1) != 0)
    return;
  if (FreePlay == 0 && level != 0) {
    GoToNewLevel(level->idx);
  } else {
    CompleteLevel(WORLD);
  }
}

// FUNCTION: LEGOBATMAN 0x00483510
void GizActions_GoToNewLevel(GIZFLOW_s *unused0, FLOWBOX_s *unused1,
                             char **params, int count) {
  LEVELDATA_s483510 *level = 0;
  LEVELDATA_s483510 *freeplay_level = 0;
  char *cutscene = 0;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "freeplay_level=");
    if (value != 0) {
      value += NuStrLen("freeplay_level=");
      freeplay_level = (LEVELDATA_s483510 *)Level_FindByName(value, 0);
    } else if ((value = NuStrIStr(params[index], "level=")) != 0) {
      value += NuStrLen("level=");
      level = (LEVELDATA_s483510 *)Level_FindByName(value, 0);
    } else if ((value = NuStrIStr(params[index], "cutscene=")) != 0) {
      cutscene = value + NuStrLen("cutscene=");
    }
  }
  if (FreePlay == 0 && cutscene != 0 &&
      NewCutScene(0, (cutsys_s *)*(void **)((u8 *)WORLD + 0x2af0), cutscene,
                  0) != 0)
    return;
  if (netclient == 0) {
    if (FreePlay != 0 && freeplay_level != 0) {
      GoToNewLevel(freeplay_level->idx);
      return;
    }
    if (level != 0)
      GoToNewLevel(level->idx);
  }
}

struct DOOR_s;
DOOR_s *Door_FindByName(WORLDINFO_s *world, char *name);

// FUNCTION: LEGOBATMAN 0x004836a0
void GizActions_GoThroughDoor(GIZFLOW_s *unused0, FLOWBOX_s *unused1,
                              char **params, int param_count) {
  i32 param_index;
  char *door_name = NULL;

  for (param_index = 0; param_index < param_count; ++param_index) {
    char *value = NuStrIStr(params[param_index], "Name");
    if (value != NULL) {
      door_name = value + NuStrLen("Name=");
    }
  }

  if (door_name != NULL) {
    DOOR_s *door = Door_FindByName(WORLD, door_name);
    if (door != NULL) {
      FUN_006158f0(WORLD, door, NULL, 1);
    }
  }
}

// from saga legoapi/gizmo/gizmos/gizactions.cpp
// FUNCTION: LEGOBATMAN 0x00483750
void GizActions_PlayObstacle(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                             int count) {
  i32 forwards = 1;
  i32 snap = 0;
  i32 stay_open = 0;
  char *name = 0;
  i32 stay_shut = 0;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "Name");
    if (value != 0) {
      name = value + NuStrLen("Name") + 1;
    } else if (NuStrICmp(params[index], "BACKWARD") == 0) {
      forwards = 0;
    } else if (NuStrICmp(params[index], "FORWARD") == 0) {
      forwards = 1;
    } else if (NuStrICmp(params[index], "SNAP") == 0) {
      snap = 1;
    } else if (NuStrICmp(params[index], "STAYOPEN") == 0) {
      stay_open = 1;
    } else if (NuStrICmp(params[index], "STAYSHUT") == 0) {
      stay_shut = 1;
    }
  }
  if (name == 0)
    return;
  GIZMO_s *gizmo =
      GizmoFindByName(flow->gizmo_sys, obstacle_gizmotype_id, name);
  GIZOBSTACLE_s *obstacle = gizmo != 0 ? (GIZOBSTACLE_s *)gizmo->object : 0;
  if (obstacle == 0)
    return;
  if (forwards != 0) {
    if (snap != 0)
      GizObstacle_JumpToEnd(obstacle);
    else
      GizObstacle_PlayForwards(obstacle);
  } else if (snap != 0) {
    GizObstacle_JumpToStart(obstacle);
  } else {
    GizObstacle_PlayBackwards(obstacle);
  }
  obstacle->stay_open = stay_open;
  obstacle->stay_shut = stay_shut;
}

void GizObstacle_StopLooping(GIZOBSTACLE_s *obstacle, i32 looping);

// FUNCTION: LEGOBATMAN 0x00483940
void GizActions_SetObstacleLooping(GIZFLOW_s *flow, FLOWBOX_s *box,
                                   char **params, int count) {
  i32 looping = 1;
  char *name = 0;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "Name");
    if (value != 0) {
      name = value + NuStrLen("Name") + 1;
    } else if (NuStrICmp(params[index], "TRUE") == 0) {
      looping = 0;
    } else if (NuStrICmp(params[index], "FALSE") == 0) {
      looping = 1;
    }
  }
  if (name != 0) {
    GIZMO_s *gizmo =
        GizmoFindByName(flow->gizmo_sys, obstacle_gizmotype_id, name);
    if (gizmo != 0 && gizmo->object != 0)
      GizObstacle_StopLooping((GIZOBSTACLE_s *)gizmo->object, looping);
  }
}

// FUNCTION: LEGOBATMAN 0x00483a40
void GizActions_PlayOverlay(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                            i32 count) {
  char *name = 0;
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "name");
    if (value != 0) {
      name = value + NuStrLen("name") + 1;
    }
  }
  if (name != 0) {
    i32 handle = music_man.GetTrackHandle(8, name);
    if (handle != -1) {
      music_man.SelectTrackByHandle(8, handle);
      music_man.PlayTrack(8);
    }
  }
}

void PlayRadio(char *special, char *blowup, i32 loop);

struct GAMEANIMSET_s;
struct GIZSPECIAL_s {
  u8 pad0[0x20];
  GAMEANIMSET_s *anim_set; // 0x20
};
extern i32 gizspecial_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x00483ae0
// from saga-pc legogame/gizactions.cpp
void GizActions_PlaySpecial(GIZFLOW_s *flow, FLOWBOX_s *unused, char **params,
                            i32 count) {
  i32 i;
  char *name = NULL;
  i32 forward = 1;
  i32 snap = 0;
  for (i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "Name");
    if (value != NULL) {
      name = value + NuStrLen("Name") + 1;
    } else if (NuStrICmp(params[i], "BACKWARD") == 0) {
      forward = 0;
    } else if (NuStrICmp(params[i], "FORWARD") == 0) {
      forward = 1;
    } else if (NuStrICmp(params[i], "SNAP") == 0) {
      snap = 1;
    }
  }
  if (name != NULL) {
    GIZMO_s *gizmo =
        GizmoFindByName(flow->gizmo_sys, gizspecial_gizmotype_id, name);
    if (gizmo != NULL) {
      GIZSPECIAL_s *special = (GIZSPECIAL_s *)gizmo->object;
      if (special != NULL) {
        if (forward != 0) {
          if (snap != 0) {
            GameAnimSet_JumpToEnd(special->anim_set);
          } else {
            GameAnimSet_Play(special->anim_set, 1.0f, 0);
          }
        } else if (snap != 0) {
          GameAnimSet_JumpToStart(special->anim_set);
        } else {
          GameAnimSet_Play(special->anim_set, -1.0f, 0);
        }
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x0093e144
extern i32 force_gizmotype_id;
struct GIZFORCEV {
  u8 pad0[0x28];
  GAMEANIMSET_s *anim_set;
  u8 pad2c[0xa0 - 0x2c];
  u32 runtime_flags;
};

// FUNCTION: LEGOBATMAN 0x00483c90
void GizActions_PlayForce(GIZFLOW_s *flow, FLOWBOX_s *unused, char **params,
                          i32 count) {
  i32 i;
  char *name = NULL;
  i32 forward = 1;
  i32 snap = 0;
  for (i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "Name");
    if (value != NULL) {
      name = value + NuStrLen("Name") + 1;
    } else if (NuStrICmp(params[i], "BACKWARD") == 0) {
      forward = 0;
    } else if (NuStrICmp(params[i], "FORWARD") == 0) {
      forward = 1;
    } else if (NuStrICmp(params[i], "SNAP") == 0) {
      snap = 1;
    }
  }
  if (name != NULL) {
    GIZMO_s *gizmo = GizmoFindByName(flow->gizmo_sys, force_gizmotype_id, name);
    if (gizmo != NULL) {
      GIZFORCEV *force;
      force = (GIZFORCEV *)gizmo->object;
      if (force != NULL) {
        if (forward != 0) {
          if (snap != 0) {
            force->runtime_flags |= 0x8000;
            GameAnimSet_JumpToEnd(force->anim_set);
          } else {
            GizForce_PlayForwards((GIZFORCE_s *)force);
          }
        } else if (snap != 0) {
          GameAnimSet_JumpToStart(force->anim_set);
        } else {
          GizForce_PlayBackwards((GIZFORCE_s *)force);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00483e20
void GizActions_PlayRadio(GIZFLOW_s *flow, FLOWBOX_s *box, char **args,
                          int argc) {
  i32 loop = 1;
  char *special = 0;
  char *blowup = 0;
  char *s;
  i32 i;
  for (i = 0; i < argc; i++) {
    if ((s = NuStrIStr(args[i], "BlowUp=")))
      blowup = s + NuStrLen("BlowUp=");
    else if ((s = NuStrIStr(args[i], "Special=")))
      special = s + NuStrLen("Special=");
    else if (!NuStrICmp(args[i], "FALSE"))
      loop = 0;
  }
  if (special || blowup)
    PlayRadio(special, blowup, loop);
}

#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>

void SetGizActionDefs(GIZACTIONDEFN_s *defs);
void GizAction_SetVisibility(void *a, void *b, char **args, i32 count);
void GizAction_SetGizmoVisibility(void **sys, void *b, char **args, i32 count);
void GizAction_SetPickupVisibility(void *flow, void *box, char **params,
                                   i32 count);
void GizAction_ActivateGizmo(void **sys, void *b, char **args, i32 count);
void GizAction_ActivateChar(void **flow, void *b, char **params, i32 count);
struct List00482180;
void GizAction_TurnOnFlowBox(List00482180 *list, void *b, char **args,
                             i32 count);
void GizAction_ActivateEffect(void *flow, void *box, char **params, i32 count);
void GizAction_ActivatePartEffect(void *flow, void *box, char **params,
                                  i32 count);
void GizAction_ChangeTechnoTgt(void *flow, void *box, char **params, i32 count);
void GizAction_SetAIMessage(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                            int count);
void GizActions_ChangeObstTriggerType(void **flow, void *box, char **params,
                                      i32 count);
void GizActions_PlayCutscene(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                             i32 count);
void GizActions_StopCutscene(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                             i32 count);
void GizActions_HitBlowup(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                          int count);
void GizActions_ActivateBelt(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                             int count);
void GizActions_EnableSock(GIZFLOW_s *unused0, FLOWBOX_s *unused1,
                           char **params, i32 count);
void GizActions_ActivateGrabber(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                                int count);
void GizActions_CanTakeOver(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                            int count);
void GizActions_CanReleaseTakeOver(GIZFLOW_s *flow, FLOWBOX_s *box,
                                   char **params, int count);
void GizActions_SetRailSpecial(void *flow, void *box, char **params, i32 count);
void GizActions_PlaySfx(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                        i32 count);
void GizActions_PlaySfxInit(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                            i32 count);
void GizActions_SetSuperCounter(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                                int count);
void GizActions_GetNextSignalSuit(void *flow, void *box, char **params,
                                  i32 count);
void GizActions_ActivateEpisodeLevelSelect(GIZFLOW_s *flow, FLOWBOX_s *box,
                                           char **params, i32 count);
void GizActions_HubSwitchHeroVillain(GIZFLOW_s *flow, FLOWBOX_s *box,
                                     char **params, i32 count);
void GizActions_SetRTL(void *flow, void *box, char **params, i32 count);
struct Flow00482300;
void GizAction_ForceBoxReProcess(Flow00482300 *flow, void *box, char **params,
                                 i32 count);
// GLOBAL: LEGOBATMAN 0x0093dd78
GIZACTIONDEFN_s g_gizActionDefs[38] = {
    {"SetVisibility",
     (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **, i32))GizAction_SetVisibility},
    {"SetGizmoVisibility", (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **,
                                     i32))GizAction_SetGizmoVisibility},
    {"SetPickupVisibility", (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **,
                                      i32))GizAction_SetPickupVisibility},
    {"ActivateGizmo",
     (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **, i32))GizAction_ActivateGizmo},
    {"ActivateChar",
     (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **, i32))GizAction_ActivateChar},
    {"TurnOnFlowBox",
     (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **, i32))GizAction_TurnOnFlowBox},
    {"ActivateEffect", (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **,
                                 i32))GizAction_ActivateEffect},
    {"ActivatePartEffect", (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **,
                                     i32))GizAction_ActivatePartEffect},
    {"ChangeTechnoTarget", (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **,
                                     i32))GizAction_ChangeTechnoTgt},
    {"SetAIMessage", GizAction_SetAIMessage},
    {"SetAIState", GizAction_SetAIState},
    {"CompleteLevel", GizActions_CompleteLevel},
    {"GoToNewLevel", GizActions_GoToNewLevel},
    {"GoThroughDoor", GizActions_GoThroughDoor},
    {"PlayObstacle", GizActions_PlayObstacle},
    {"PlaySpecial", GizActions_PlaySpecial},
    {"PlayForce", GizActions_PlayForce},
    {"ChangeObstTriggerType", (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **,
                                        i32))GizActions_ChangeObstTriggerType},
    {"PlayRadio", GizActions_PlayRadio},
    {"PlayCutscene", GizActions_PlayCutscene},
    {"StopCutscene", GizActions_StopCutscene},
    {"HitBlowup", GizActions_HitBlowup},
    {"ActivateBelt", GizActions_ActivateBelt},
    {"EnableSock", GizActions_EnableSock},
    {"ActivateGrabber", GizActions_ActivateGrabber},
    {"canTakeOver", GizActions_CanTakeOver},
    {"canReleaseTakeOver", GizActions_CanReleaseTakeOver},
    {"SetRailSpecial", (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **,
                                 i32))GizActions_SetRailSpecial},
    {"PlaySfx", GizActions_PlaySfx, GizActions_PlaySfxInit},
    {"SetObstacleLooping", GizActions_SetObstacleLooping},
    {"PlayOverlay", GizActions_PlayOverlay},
    {"SetSuperCounter", GizActions_SetSuperCounter},
    {"GetNextSignalSuit", (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **,
                                    i32))GizActions_GetNextSignalSuit},
    {"ActivateEpisodeLevelSelect", GizActions_ActivateEpisodeLevelSelect},
    {"HubSwitchHeroVillain", GizActions_HubSwitchHeroVillain},
    {"SetRTL",
     (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **, i32))GizActions_SetRTL},
    {"ForceBoxReProcess", (void (*)(GIZFLOW_s *, FLOWBOX_s *, char **,
                                    i32))GizAction_ForceBoxReProcess}};

struct Unk00487280Player;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
struct Unk483f20ItemTable {
  char pad0[4];
  i32 count;
};
struct ItemTable;
extern ItemTable *g_itemTable;
i32 Unk_ItemMaskTest(char *item);
char *Unk_NextItem(char *obj);

// FUNCTION: LEGOBATMAN 0x00483f20
void GizActions_GetNextSignalSuit(void *flow, void *box, char **params,
                                  i32 count) {
  char *name = 0;
  for (i32 i = 0; i < count; i++) {
    char *s = NuStrIStr(params[i], "name=");
    if (s != 0) {
      name = s + NuStrLen("name=");
    }
  }
  char *obj = FindPickupByName((PickupHolder_s *)WORLD, name);
  if (obj != 0) {
    char *pp[2];
    pp[0] = ((Unk00487280Player *)Player[0])
                ? *(char **)((char *)((Unk00487280Player *)Player[0]) + 0x1144)
                : 0;
    pp[1] = ((Unk00487280Player *)Player[1])
                ? *(char **)((char *)((Unk00487280Player *)Player[1]) + 0x1144)
                : 0;
    *(char **)(obj + 0x8c) = Unk_NextItem(*(char **)(obj + 0x8c));
    i32 n = ((Unk483f20ItemTable *)g_itemTable)->count;
    for (i32 k = 1; k < n; k++) {
      i32 mask = Unk_ItemMaskTest(*(char **)(obj + 0x8c));
      char *item = *(char **)(obj + 0x8c);
      i32 isp = item && (item == pp[0] || item == pp[1]);
      u16 w = *(u16 *)(obj + 0xae);
      if ((w == *(u16 *)(item + 0x48) || w == *(u16 *)(item + 0x4a)) && mask &&
          !isp) {
        break;
      }
      *(char **)(obj + 0x8c) = Unk_NextItem(item);
    }
  }
}

struct HUBEPISODEINFO_s;
struct Hub4988f0Obj;
void Unk_004988f0(Hub4988f0Obj *obj);

// FUNCTION: LEGOBATMAN 0x00484090
void GizActions_ActivateEpisodeLevelSelect(GIZFLOW_s *flow, FLOWBOX_s *box,
                                           char **params, i32 count) {
  i32 episode = -1;
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "episodeId=");
    if (value != 0) {
      value += NuStrLen("episodeId=");
      episode = NuAToI(value);
    }
  }
  Unk_004988f0((Hub4988f0Obj *)HubEpisodeInfo_FindFromEpisodeIndex(episode));
}

enum HubSwitchMode {};
void Hub_SignalSwitchHeroVillain(HubSwitchMode mode);

// FUNCTION: LEGOBATMAN 0x00484110
void GizActions_HubSwitchHeroVillain(GIZFLOW_s *flow, FLOWBOX_s *box,
                                     char **params, i32 count) {
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "dest=");
    if (value != 0) {
      value += NuStrLen("dest=");
      if (NuStrICmp(value, "hero") == 0) {
        Hub_SignalSwitchHeroVillain((HubSwitchMode)1);
      } else if (NuStrICmp(value, "villain") == 0) {
        Hub_SignalSwitchHeroVillain((HubSwitchMode)2);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004841a0
void GizActions_PlayCutscene(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                             i32 count) {
  char *name = 0;
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "name=");
    if (value != 0) {
      name = value + NuStrLen("name=");
    }
  }
  NewCutScene(0, (cutsys_s *)WorldInfo_CurrentlyActive()->cutscene_sys, name,
              0);
}

struct CUTSYS;
struct CUTINFO_s;
struct CutsceneHolder_unk;
void FUN_0061b540(CutsceneHolder_unk *h);

// FUNCTION: LEGOBATMAN 0x00484220
void GizActions_StopCutscene(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                             i32 count) {
  char *name = 0;
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "name=");
    if (value != 0) {
      name = value + NuStrLen("name=");
    }
  }
  if (name != 0) {
    CUTINFO_s *cutscene = CutScene_Find((cutsys_s *)WORLD->cutscene_sys, name);
    if (cutscene != 0) {
      FUN_0061b540((CutsceneHolder_unk *)cutscene);
    }
  }
}

struct GRABBERSYS_s {
  u8 pad0[0x692];
  u8 active;  // 0x692
  u8 visible; // 0x693
};

// FUNCTION: LEGOBATMAN 0x00484920
void GizActions_ActivateGrabber(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                                int count) {
  if (WORLD->grabber_sys != 0) {
    for (i32 index = 0; index < count; ++index) {
      if (NuStrICmp(params[index], "TRUE") == 0)
        WORLD->grabber_sys->active = 1;
      if (NuStrICmp(params[index], "FALSE") == 0)
        WORLD->grabber_sys->active = 0;
      if (NuStrICmp(params[index], "GrabberVisible") == 0)
        WORLD->grabber_sys->visible = 1;
      if (NuStrICmp(params[index], "GrabberInvisible") == 0)
        WORLD->grabber_sys->visible = 1;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009c9f68
extern i32 g_unk009c9f68;

// FUNCTION: LEGOBATMAN 0x00484a40
void GizActions_CanReleaseTakeOver(GIZFLOW_s *flow, FLOWBOX_s *box,
                                   char **params, int count) {
  for (i32 index = 0; index < count; ++index) {
    if (NuStrICmp(params[index], "TRUE") == 0)
      g_unk009c9f68 = 0;
    if (NuStrICmp(params[index], "FALSE") == 0)
      g_unk009c9f68 = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x00484ab0
void GizActions_CanTakeOver(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                            int count) {
  i32 can_take_over = 1;
  i32 disable = 0;
  GameObject_s *obj = 0;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "name");
    if (value != 0)
      obj = GetNamedGameObject(WORLD->aiSys2bf8, value + 5);
    if (NuStrICmp(params[index], "TRUE") == 0)
      can_take_over = 1;
    if (NuStrICmp(params[index], "FALSE") == 0)
      can_take_over = 0;
    if (NuStrICmp(params[index], "Disable") == 0)
      disable = 1;
  }
  if (obj != 0) {
    if (disable != 0 && *(i32 *)((char *)obj + 0x1158) != 0)
      ReleaseTakeOver(obj, 0);
    if (can_take_over == 0) {
      if (WORLD->grabber_sys != 0)
        WORLD->grabber_sys->active = 0;
    } else {
      if (WORLD->grabber_sys != 0)
        WORLD->grabber_sys->active = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00484c00
void GizActions_SetRailSpecial(void *flow, void *box, char **params,
                               i32 count) {
  char *name = 0;
  i32 player_id = -1;
  char *world = (char *)WorldInfo_CurrentlyActive();
  char jump = 0;
  nuhspecial_s special;
  for (i32 i = 0; i < count; i++) {
    char *s = NuStrIStr(params[i], "playerid");
    if (s != 0) {
      s += NuStrLen("playerid") + 1;
      player_id = NuAToI(s);
    } else if ((s = NuStrIStr(params[i], "special")) != 0) {
      i32 len = NuStrLen("special");
      name = s + len + 1;
      void *scene = *(void **)(world + 0x140);
      NuSpecialFind((nugscn_s *)scene, &special, name, 0);
    } else if (NuStrICmp(params[i], "jump") == 0) {
      jump = 1;
    }
  }
  if (player_id != -1) {
    if (name != 0) {
      if (NuSpecialExistsFn(&special)) {
        *(f32 *)((char *)NuSpecialGetInstAnim(&special) + 0x4c) = 1.0f;
        Rail_SetRailSpecial((EntryList00632630 *)*(void **)(world + 0x528c),
                            player_id, (u32 *)&special);
      } else {
        Rail_SetRailSpecial((EntryList00632630 *)*(void **)(world + 0x528c),
                            player_id, 0);
      }
    }
    Rail_SetJump((List006326a0 *)*(void **)(world + 0x528c), player_id, jump);
  }
}

// FUNCTION: LEGOBATMAN 0x00484db0
void GizActions_PlaySfxInit(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                            i32 count) {
  char *name = 0;
  char *world = (char *)WorldInfo_CurrentlyActive();
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "name");
    if (value != 0) {
      name = value + NuStrLen("name") + 1;
    }
  }
  if (name != 0) {
    i32 id = GetSfxId(name);
    if (id != -1) {
      ((u16 *)(world + 0x2b20))[id / 16] |= 1 << (id % 16);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00484e70
void GizActions_PlaySfx(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                        i32 count) {
  char *name = 0;
  WorldInfo_CurrentlyActive();
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "name");
    if (value != 0) {
      name = value + NuStrLen("name") + 1;
    }
  }
  if (name != 0) {
    i32 id = GetSfxId(name);
    if (id != -1) {
      GameAudio_PlaySfxById(id, 0, 0, 0);
    }
  }
}

char *RtlFindEntryByUserId(u32 user_id);

// FUNCTION: LEGOBATMAN 0x00484f20
void GizActions_SetRTL(void *flow, void *box, char **params, i32 count) {
  nuvec_s color;
  i32 id = -1;
  i32 on = 0;
  i32 have_color = 0;
  char *s;
  for (i32 i = 0; i < count; i++) {
    s = NuStrIStr(params[i], "rtl_id");
    if (s != 0) {
      s += NuStrLen("rtl_id") + 1;
      id = NuAToI(s);
    } else if ((s = NuStrIStr(params[i], "r=")) != 0) {
      s += NuStrLen("r") + 1;
      color.x = NuAToF(s);
      have_color = 1;
    } else if ((s = NuStrIStr(params[i], "g=")) != 0) {
      s += NuStrLen("g") + 1;
      color.y = NuAToF(s);
      have_color = 1;
    } else if ((s = NuStrIStr(params[i], "b=")) != 0) {
      s += NuStrLen("b") + 1;
      color.z = NuAToF(s);
      have_color = 1;
    } else if (NuStrIStr(params[i], "TRUE") != 0) {
      on = 0;
    } else if (NuStrIStr(params[i], "FALSE") != 0) {
      on = 1;
    }
  }
  if (id != -1) {
    char *e = RtlFindEntryByUserId(id);
    if (e != 0) {
      FUN_0063fc80((Unk_0063fc80Owner *)WORLD, (Unk_0063fc80Src *)e, id);
      if (have_color) {
        Unk_0063fc20((Unk_0063fc20Obj *)e, (Unk_0063fc20Vec *)&color);
      }
      Light_SetBit0((LightView_0063fc00 *)e, on);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00485130
void SetGizActionDefsDefault(void) { SetGizActionDefs(g_gizActionDefs); }

// FUNCTION: LEGOBATMAN 0x00485140
void Unk_00485140(void) {}

struct GameAnimObjectData {
  u16 flags;       // 0x00
  i16 platform_id; // 0x02
  u32 glow_flags;  // 0x04
};

struct GIZFORCE_s {
  char name[0x10];            // 0x00
  nuvec_s v10;                // 0x10
  nuvec_s position;           // 0x1c
  GAMEANIMSET_s *anim_set;    // 0x28
  u32 special2c[3];           // 0x2c, nuhspecial_s
  GameObject_s *using_object; // 0x38
  i32 reset_word;             // 0x3c
  struct GfGroup *group;      // 0x40
  f32 f44;                    // 0x44
  f32 f48;                    // 0x48
  f32 f4c;                    // 0x4c
  f32 f50;                    // 0x50
  f32 f54;                    // 0x54
  f32 animation_speed;        // 0x58
  f32 start_frame;            // 0x5c
  f32 end_frame;              // 0x60
  f32 f64;                    // 0x64
  f32 f68;                    // 0x68
  f32 f6c;                    // 0x6c
  f32 f70;                    // 0x70
  u32 flags74;                // 0x74
  u8 pad78[0x7c - 0x78];
  u8 b7c; // 0x7c
  u8 b7d; // 0x7d
  u8 b7e; // 0x7e
  u8 pad7f;
  i16 room_id;      // 0x80
  i16 sfx_process;  // 0x82
  i16 sfx_complete; // 0x84
  i16 sfx_return;   // 0x86
  i16 s88;          // 0x88, resolved in PostLoad when flags bit 10 is set
  u16 score;        // 0x8a
  u16 s8c;          // 0x8c
  u16 s8e;          // 0x8e
  nuvec_s v90;      // 0x90
  f32 f9c;          // 0x9c
  union {
    u32 flags; // 0xa0
    struct {
      u32 active : 1;  // bit 0
      u32 visible : 1; // bit 1
      u32 flags_lo : 2;
      u32 bit4 : 1;
      u32 in_stack : 1;
      u32 bit6 : 1;
      u32 on_screen : 1;
      u32 bit8 : 1;
      u32 bit9 : 1;
      u32 bit10 : 1;
      u32 bit11 : 1;
      u32 bit12 : 1;
      u32 bit13 : 1;
      u32 bit14 : 1;
      u32 bit15 : 1;
      u32 bit16 : 1;
      u32 flags_17 : 4;
      u32 being_used : 1; // bit 21
    };
  };
};

struct GfForce;
struct GfGroup {
  GfForce *forces[8]; // 0x00
  f32 height;         // 0x20
  u16 flags24;        // 0x24
  u8 count;           // 0x26
  u8 configured;      // 0x27
};

struct GIZFORCESYS_s {
  GIZFORCE_s *forces; // 0x00
  GIZFORCE_s **p4;    // 0x04
  GIZMO_s **p8;       // 0x08
  u16 max;            // 0x0c
  u16 count;          // 0x0e
  u16 count_visible;  // 0x10
  u16 count_hit_test; // 0x12
  void *pool;         // 0x14
  GfGroup groups[8];  // 0x18
};

// GLOBAL: LEGOBATMAN 0x0093e14c
extern NUFPCOMJMP GizForceSFX_ConfigKeywords[];

void NuFParPopCom(NUFPAR *parser);

#include <string.h>
struct Unk486120View {
  char pad0[0xb8c];
  void *buf;
};

struct GIZTURRET_s;
struct GIZMOBLOWUP_s;

// GLOBAL: LEGOBATMAN 0x00967a14
extern i32 turret_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00961104
extern i32 blowup_gizmotype_id;

f32 NuAToF(char *string);

// GLOBAL: LEGOBATMAN 0x00967e84
extern i32 teleport_gizmotype_id;
struct SUPERCOUNTER;
struct SUPERCOUNTERSAVE;
// GLOBAL: LEGOBATMAN 0x00ab096c
extern SUPERCOUNTER *g_unk00ab096c;
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;

// FUNCTION: LEGOBATMAN 0x004842b0
void GizActions_SetSuperCounter(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                                int count) {
  i32 char_id = -1;
  i32 teleport_index = -1;
  char *char_name = 0;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  GIZMOBLOWUP_s *blowup = 0;
  char *obstacle = 0;
  char *teleport = 0;
  char *out = 0;
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "char_name=");
    if (value != 0) {
      char_name = value + NuStrLen("char_name") + 1;
    } else if ((value = NuStrIStr(params[i], "blowup=")) != 0) {
      value += NuStrLen("blowup") + 1;
      blowup = GizmoBlowUp_FindByName(world, value);
    } else if ((value = NuStrIStr(params[i], "obstacle=")) != 0) {
      value += NuStrLen("obstacle") + 1;
      GIZMO_s *gizmo =
          GizmoFindByName(world->gizmoSys2b0c, obstacle_gizmotype_id, value);
      if (gizmo != 0 && gizmo->object != 0)
        obstacle = (char *)gizmo->object;
    } else if ((value = NuStrIStr(params[i], "teleport0=")) != 0) {
      value += NuStrLen("teleport0") + 1;
      GIZMO_s *gizmo =
          GizmoFindByName(world->gizmoSys2b0c, teleport_gizmotype_id, value);
      if (gizmo != 0 && gizmo->object != 0) {
        teleport_index = 1;
        teleport = (char *)gizmo->object;
      }
    } else if ((value = NuStrIStr(params[i], "teleport1=")) != 0) {
      value += NuStrLen("teleport1") + 1;
      GIZMO_s *gizmo =
          GizmoFindByName(world->gizmoSys2b0c, teleport_gizmotype_id, value);
      if (gizmo != 0 && gizmo->object != 0) {
        teleport_index = 3;
        teleport = (char *)gizmo->object;
      }
    }
  }
  if (char_name != 0)
    char_id = CharIDFromName(char_name);
  if (blowup != 0)
    out = (char *)blowup + 0x58;
  else if (obstacle != 0)
    out = obstacle + 0x10;
  else if (teleport != 0 && teleport_index != -1)
    out = teleport + 0x40 + teleport_index * 12;
  if (char_id != -1 && out != 0)
    SuperCounter_CharCheck(char_id, (nuvec_s *)out, WORLD->level_idx,
                           (char *)g_unk00ab096c,
                           (char *)(((char *)Game_) + 0x7e10), 1);
}

// from saga legoapi/gizmo/gizmos/gizactions.cpp
// FUNCTION: LEGOBATMAN 0x00484590
void GizActions_HitBlowup(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                          int count) {
  i8 gizmo_type = 0;
  i32 damage = 0;
  char *name = 0;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "name=");
    if (value != 0) {
      name = value + NuStrLen("name=");
    } else if (NuStrICmp(params[index], "BLOWUP") == 0) {
      gizmo_type = 0;
    } else if (NuStrICmp(params[index], "TURRET") == 0) {
      gizmo_type = 1;
    } else if ((value = NuStrIStr(params[index], "damage=")) != 0) {
      value += NuStrLen("damage=");
      damage = (i32)NuAToF(value);
    }
  }
  if (name == 0 || damage == 0)
    return;
  switch (gizmo_type) {
  case 0: {
    GIZMO_s *gizmo =
        GizmoFindByName(WORLD->gizmoSys2b0c, blowup_gizmotype_id, name);
    if (gizmo != 0 && gizmo->object != 0)
      GizmoBlowupBlowup((GIZMOBLOWUP_s *)gizmo->object, 1, -1, damage, 0, 1);
    break;
  }
  case 1: {
    GIZMO_s *gizmo =
        GizmoFindByName(WORLD->gizmoSys2b0c, turret_gizmotype_id, name);
    if (gizmo != 0 && gizmo->object != 0)
      GizTurrets_Hit(WORLD, (GIZTURRET_s *)gizmo->object, 0, -1, damage);
    break;
  }
  }
}

// The gizmo callbacks (Mac GizForces_* / GizmoForce_*), named by their
// RegisterGizmo 0x48a620 slot.

#include "leveldata_unk.h"
#include <string.h>

typedef struct GIZFORCEPROGRESS_s {
  u32 a0[4];    // 0x00
  u32 a10[4];   // 0x10
  u32 a20[4];   // 0x20
  u32 a30[4];   // 0x30
  u32 a40[4];   // 0x40
  u32 a50[4];   // 0x50
  u32 a60[4];   // 0x60
  u8 a70[0x40]; // 0x70
} GIZFORCEPROGRESS;

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
i32 GizmoBlowupGetNameTableId(char *name);
i32 GizmoFileReadName(char *name);

// FUNCTION: LEGOBATMAN 0x00484760
void GizActions_ActivateBelt(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                             int count) {
  i8 active = 1;
  for (i32 index = 0; index < count; ++index) {
    if (NuStrICmp(params[index], "FALSE") == 0) {
      active = 0;
    } else if (NuStrICmp(params[index], "TRUE") == 0) {
      active = 1;
    }
  }
  *(i32 *)((u8 *)WorldInfo_CurrentlyActive() + 0x5304) = active;
}

struct SOCK_s {
  u8 pad0[0x184];
};
struct SOCKSYS_s {
  SOCK_s *socks; // 0x00
  i32 count;     // 0x04
};
void SockOn(SOCKSYS_s *sys, i32 index);
void SockOff(SOCKSYS_s *sys, i32 index);

// FUNCTION: LEGOBATMAN 0x004847e0
void GizActions_EnableSock(GIZFLOW_s *unused0, FLOWBOX_s *unused1,
                           char **params, i32 count) {
  i32 i;
  i32 enabled = 1;
  i32 index = -1;
  for (i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "ix=");
    if (value != 0) {
      index = (i32)NuAToF(value + 3);
    } else {
      value = NuStrIStr(params[i], "name=");
      if (value != 0) {
        SOCK_s *sock = FindSock(WORLD->sock_sys, value + 5);
        if (sock != 0) {
          index = sock - WORLD->sock_sys->socks;
        }
      } else if (NuStrIStr(params[i], "FALSE") != 0) {
        enabled = 0;
      }
    }
  }
  if (enabled != 0) {
    SockOn(WORLD->sock_sys, index);
  } else {
    SockOff(WORLD->sock_sys, index);
  }
}

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

struct UnkIdData {
  u8 pad0[2];
  u16 id; // 0x02
};
struct UnkIdNode {
  UnkIdNode *next; // 0x00
  u8 pad4[0x24 - 4];
  UnkIdData *data; // 0x24
};
struct UnkIdOwner {
  u8 pad0[0x24];
  UnkIdNode *head; // 0x24
};
struct UnkIdObj {
  u8 pad0[0x28];
  UnkIdOwner *owner; // 0x28
  u8 pad2c[0xa0 - 0x2c];
  u32 flags; // 0xa0
};
struct UnkIdSrc {
  u8 pad0[0x15b8];
  u16 id; // 0x15b8
};

struct Unk00487280Cam {
  char pad0[0x7c];
  u8 flags;
};
struct Unk00487280World {
  char pad0[0x130];
  Unk00487280Cam *cam;
};
struct Unk00487280Player {
  char pad0[0x1fc];
  u8 flags;
  char pad1fd[0xb64 - 0x1fd];
  i32 b64;
  char padb68[4];
  f32 b6c;
  char padb70[0xb82 - 0xb70];
  u8 b82;
};

#include "../nu2api/numath/nuvec.h"
struct Unk004870b0Node {
  Unk004870b0Node *next;
  char special[4];
};
struct Unk004870b0Inner {
  char pad0[0x24];
  Unk004870b0Node *list;
};
struct Unk004870b0Obj {
  char pad0[0x28];
  Unk004870b0Inner *inner;
};

struct GizForceAnimData {
  u8 flags; // 0x00
  u8 pad1;
  i16 platform_id; // 0x02
};
void GameAnimSet_SetOffset(GAMEANIMSET_s *set, nuvec_s *offset);

unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
f32 SeekValF(f32 current, f32 target, f32 rate);

struct GfForce {
  u8 pad0[0x28];
  GAMEANIMSET_s *anim_set; // 0x28
  u8 pad2c[0x40 - 0x2c];
  GfGroup *group; // 0x40
  u8 pad44[0xa0 - 0x44];
  u32 flags; // 0xa0
};

// from saga-pc legogame/gizforce.cpp; the slot_words view of the group
// aliases the forces array (slot 8 is combined_height).
void GameAnimSet_SetOffset(GAMEANIMSET_s *set, nuvec_s *offset);

void ResetShadowMapRendering(void);
void EnableShadowMapRendering(i32);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

struct Unk487630View {
  char pad0[0x9db];
  char f9db;
  char pad9dc[0x1618 - 0x9dc];
  void *f1618;
};

struct Sub004875b0 {
  char pad0[0x18];
  i32 state;
};

struct Giz004875b0 {
  char pad0[0x28];
  Sub004875b0 *sub;
  char pad1[0x4c - 0x2c];
  f32 f4c;
  char pad2[0x74 - 0x50];
  u32 f74;
  char pad3[0xa0 - 0x78];
  u32 fa0;
};

struct PART_s;

struct ADDPART_s;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

void PartCollide_3D(PART_s *part);
void PartKill_ForceThrow(PART_s *part, i32 reason);
void PlaySfx(char *name, nuvec_s *position);

// GLOBAL: LEGOBATMAN 0x0093e144
extern i32 force_gizmotype_id;

struct Unk487ca0Pad {
  nupad_s *pad;
};
struct Unk487ca0Player {
  char pad0[0x1fc];
  u8 flags;
  char pad1fd[0x112c - 0x1fd];
  Unk487ca0Pad *pads;
};

struct GizForceBoltOwner {
  u8 pad0[0x24c];
  i8 player_index; // 0x24c
};
struct GizForceBolt {
  u8 pad0[4];
  GizForceBoltOwner *owner; // 0x04
  u8 pad8[0x88 - 8];
  nuvec_s position; // 0x88
  u8 pad94[0xac - 0x94];
  nuvec_s direction; // 0xac
  u8 padb8[0x100 - 0xb8];
  u16 hit_platform; // 0x100
  u8 pad102;
  u8 type_id; // 0x103
};
struct GizForceHitSys {
  u8 pad0[8];
  GIZMO_s **gizmos; // 0x08
  u8 padc[0x12 - 0xc];
  u16 count; // 0x12
};
struct GizForceBoltSys {
  u8 pad0[0xc];
  void (*stop_targeting)(GameObject_s *object, nuvec_s *points,
                         i32 a); // 0x0c
};
struct BTSys_s;
// GLOBAL: LEGOBATMAN 0x00962094
extern BTSys_s *BoltSys;
struct BoltTypeKw_s;
struct BTWorld_s;
struct BOLT_s;
typedef nuvec_s NUVEC;
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
i32 Player_HasDoubleBoltDamage_FromBolt(BOLT_s *bolt);
i32 SphereSphereOverlap(NUVEC *a, f32 radius_a, NUVEC *b, f32 radius_b);
void GameCam_HitJudder(void);

struct GizForceBoltType {
  u8 pad0[0x58];
  unsigned __int64 flags; // 0x58
  u8 pad60[4];
  f32 near_dist2; // 0x64
  f32 mid_dist2;  // 0x68
  u16 near_angle; // 0x6c
  u16 mid_angle;  // 0x6e
  u16 far_angle;  // 0x70
};
struct GizForceSetRef {
  u8 pad0[0x10];
  GizForceHitSys *sys; // 0x10
};
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;

struct GizForceDebrisSys {
  u8 pad0[8];
  struct {
    i32 effect; // 0x00
    u8 pad4[0x14 - 4];
  } *entries; // 0x08
};
// GLOBAL: LEGOBATMAN 0x0095fd20
extern nuvec_s v010;

i32 NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);
i32 IsSfxLooping(i32 id);
void AddShoveObject(nuhspecial_s *special, i16 platform_id);
void FUN_006928c0(nuvec_s *out, nuvec_s *v, numtx_s *m);

i32 GizForces_Load(void *world, void *sys);
void GizForces_AddLevelSfx(void *world, void *sys, i32 *sfx_ids, i32 *sfx_count,
                           i32 max_sfx);
i32 GizmoForce_GetOutput(GIZMO_s *gizmo, i32 output, i32 b);
void GizForces_StoreProgress(void *world, void *sys, void *progress);
void GizForces_Reset(void *world, void *sys, void *progress);

struct Unk489c60Target {
  GIZFORCE_s *force;        // 0x00
  GAMEANIMOBJ_s *animation; // 0x04
  f32 distance;             // 0x08
  i32 index;                // 0x0c
};

struct Unk489c60Los {
  u32 clear_bits[12]; // 0x00
  u32 queried_at[1];  // 0x30
};

struct Unk489c60CharData {
  u8 pad0[4];
  u8 flags; // 0x04
};

struct Unk489c60Object {
  u8 pad0[0x54];
  Unk489c60CharData *character_data; // 0x54
  u8 pad58[0x5a - 0x58];
  u16 facing_angle; // 0x5a
  u8 pad5c[0x80 - 0x5c];
  nuvec_s collision_position; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u8 flags1fc; // 0x1fc
  u8 pad1fd[0xb8c - 0x1fd];
  Unk489c60Los *los; // 0xb8c
  u8 padb90[0x1618 - 0xb90];
  GIZFORCE_s *gizforce_target; // 0x1618
  u8 pad161c[0x1624 - 0x161c];
  GAMEANIMOBJ_s *gizforce_target_object; // 0x1624
};

struct Unk489c60Pool {
  u8 pad0[8];
  GAMEANIMOBJ_s *objects; // 0x08
};

// GLOBAL: LEGOBATMAN 0x009c71c0
extern Unk489c60Target g_unk009c71c0[];

extern "C" i32 TerrainPlatId(void);