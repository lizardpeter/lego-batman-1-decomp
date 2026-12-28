#pragma once
// WORLDINFO_s: only fields with evidence.

#include "../gameapi/gameobject_unk.h"
#include "../gameapi/terrain_unk_vars.h"
#include "../nu2api/nu3d/nuhspecial.h"

#include "../gameapi/gizmoblowups_unk_api.h"
#include "../gameapi/gizturret_unk_api.h"
#include "../gameapi/terrain_unk_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "players_unk_api.h"
#include "text_unk_vars.h"

struct nugscn_s;
struct GIZMOSYS_s;
struct GIZMO_s;
struct GIZMOBLOWUP_s;
struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
struct AISYS_s;
struct AILOCATOR_s;
struct GAMECAMERA_s;
struct GIZTORPMACHINESYS_s;

// 0x2c-byte entries of the list at WORLDINFO_s+0x5220.
struct Unk_WorldInfo5220Entry { // GIZMOPICKUP_s
  char name[8];                 // 0x00
  nuvec_s position;             // 0x08
  char type_code;               // 0x14
  u8 b15;                       // 0x15, bit 1: add as a gizmo
  u8 b16;
  u8 b17; // 0x17
  union {
    struct {
      u16 state_bit0 : 1;  // 0x18
      u16 enabled : 1;     // bit 1
      u16 visible : 1;     // bit 2
      u16 collected : 1;   // bit 3
      u16 state_bits4 : 3; //
      u16 activated : 1;   // bit 7
      u16 state_hi : 8;    //
    };
    u16 state; // 0x18
  };
  u8 pad1[0x1c - 0x1a];
  f32 shadow_y;  // 0x1c
  u16 rot_x;     // 0x20
  u16 rot_z;     // 0x22
  u8 b24;        // 0x24, room
  u8 type_index; // 0x25
  u16 s26;       // 0x26
  f32 f28;       // 0x28
};

struct Unk_WorldInfo5220 {
  Unk_WorldInfo5220Entry *list;      // 0x00
  Unk_WorldInfo5220Entry *temp_list; // 0x04
  i32 count;                         // 0x08
  u8 padc[0x10 - 0xc];
  i32 f10;           // 0x10
  f32 draw_distance; // 0x14
  f32 pickup_scale;  // 0x18
  f32 gravity;       // 0x1c
};

// One per level object (0x10 bytes), after saga's LEVEL_OBJECT_RUNTIME: a
// special handle, then what the loader adds. Indexed by level-object id.
struct LEVEL_OBJECT_RUNTIME_s {
  nuhspecial_s special; // 0x00
  i16 platform_id;      // 0x0c, saga name
  u8 active;            // 0x0e, nonzero: the level has this object
  u8 pad0f;
};

struct Unk005014a0Fx;
struct SpecialSfxEntry;
struct SpecialSfxEvent;
struct Unk5a1770Wx;
struct Unk636f40Aux;
struct World00656ce0List;
struct Unk4b5f50Mid;
struct LEVELDATA_s;
struct TrafficGScene;
struct TagWorldInner00637c00;
struct WorldOffsetInner;
struct CamResetLevel;
struct WORLDINFO_s {
  u8 pad0[0x80]; // 0x0
  char config_file[0x80]; // 0x80
  variptr_u buf100; // 0x100
  variptr_u buf104; // 0x104
  variptr_u bufEnd108; // 0x108
  i32 config_count; // 0x10c
  u8 pad_110[0x114 - 0x110];
  i32 i114; // 0x114, nonzero: Game_Exit dumps this world
  u8 pad_118[0x11c - 0x118];
  u8 reset_flags; // 0x11c, bit 0 kill bombs on reset
  u8 pad_11d[0x120 - 0x11d];
  i32 level_idx; // 0x120
  i32 i124; // 0x124, SuperCounter_AreaCheck area
  u8 pad_128[0x12c - 0x128];
  union {
    struct LEVELDATA_s *current_level; // 0x12c
    Unk5a1770Wx *f12c; // 0x12c
    LEVELDATA_s *area_12c; // 0x12c
    TagWorldInner00637c00 *p12c; // 0x12c
    i32 f12c_12c; // 0x12c
    WorldOffsetInner *inner; // 0x12c
    CamResetLevel *level; // 0x12c
  };
  union {
    struct AREADATA_s *area; // 0x130
    char *area_130; // 0x130
  };
  u8 pad_134[0x138 - 0x134];
  union {
    void *p138; // 0x138
    Unk005014a0Fx *p138_138; // 0x138
    Unk4b5f50Mid *mid; // 0x138
  };
  union {
    u8 pad2[0x140 - 0x13c]; // 0x13c
    void *part_debris; // 0x13c
  };
  union {
    nugscn_s *scn140; // 0x140
    void *scn140_140; // 0x140
    TrafficGScene *current_gscn; // 0x140
  };
  u8 pad3[0x148 - 0x144]; // 0x144
  nugscn_s *scn148; // 0x148
  u8 pad4[0x2964 - 0x14c]; // 0x14c
  void *terrain; // 0x2964
  struct GAMEANIMSYS_s *game_anim_sys; // 0x2968
  u8 pad_296c[0x2974 - 0x296c];
  i32 i2974; // 0x2974
  u8 pad_2978[0x29cc - 0x2978];
  struct SOCKSYS_s *sock_sys; // 0x29cc
  struct Unk_WorldApiObjSys *api_object_sys; // 0x29d0, APIOBJECTSYS_s
  u8 pad_29d4[0x2ad8 - 0x29d4];
  u8 *p2ad8; // 0x2ad8, one byte per portal room (GizObstacles_Draw)
  i32 page_pp; // 0x2adc
  i32 page_part; // 0x2ae0
  u8 pad_2ae4[0x2aec - 0x2ae4];
  void *burnset; // 0x2aec
  union {
    void *cutscene_sys; // 0x2af0
    World00656ce0List *list; // 0x2af0
  };
  void *rtl_set; // 0x2af4
  u8 pad_2af8[0x2b04 - 0x2af8];
  union {
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x2b04, saga name
    u8 *specials; // 0x2b04, 0x10 per special
    char *items; // 0x2b04
  };
  u8 pad6[0x2b0c - 0x2b08]; // 0x2b08
  union {
    GIZMOSYS_s *gizmoSys2b0c; // 0x2b0c
    void *gizmo_sys; // 0x2b0c
  };
  void *p2b10; // 0x2b10
  u8 pad_2b14[0x2bec - 0x2b14];
  struct CHARPLATFORMSYS_s *char_platform_sys; // 0x2bec
  u8 pad_2bf0[0x2bf8 - 0x2bf0];
  AISYS_s *aiSys2bf8; // 0x2bf8
  i32 processor_count; // 0x2bfc
  u8 processors[0x4780 - 0x2c00]; // 0x2c00, 0xdc-byte LEVELSCRIPTPROCESS
  void *ai_path_cnx_control_sys; // 0x4780
  void *ai_path_cnx_helper_sys; // 0x4784
  struct AITRIGGERSETSYS_s *ai_trigger_set_sys; // 0x4788
  u8 pad_478c[0x4790 - 0x478c];
  struct TELEPORT_s *teleports; // 0x4790
  i32 teleport_count; // 0x4794
  struct ZIPUP_s *zipups; // 0x4798
  i32 zipup_count; // 0x479c
  struct TUBE_s *tubes; // 0x47a0
  i32 tube_count; // 0x47a4
  u8 pad_47a8[0x47b4 - 0x47a8];
  struct GIZOBSTACLESYS_s *giz_obstacle_sys; // 0x47b4
  struct GIZBUILDITSYS_s *giz_buildit_sys; // 0x47b8
  struct GIZFORCESYS_s *giz_force_sys; // 0x47bc
  struct GIZDIGSYS_s *giz_dig_sys; // 0x47c0
  struct EQUIVALENTOBJECTGROUP_s *equivalent_groups; // 0x47c4
  i32 equivalent_group_count; // 0x47c8
  u8 pad_47cc[0x47d0 - 0x47cc];
  struct PUSHBLOCK_s *pushblocks; // 0x47d0
  i32 pushblock_count; // 0x47d4
  u8 pad_47d8[0x47e0 - 0x47d8];
  i32 count; // 0x47e0
  SpecialSfxEntry *entries; // 0x47e4
  i32 event_count; // 0x47e8
  SpecialSfxEvent *events; // 0x47ec
  u8 pad_47f0[0x47f4 - 0x47f0];
  struct SPINNER_s *spinners; // 0x47f4
  i32 spinner_count; // 0x47f8
  void *spinner_pool; // 0x47fc
  struct GRABBERSYS_s *grabber_sys; // 0x4800
  u8 pad_4804[0x4808 - 0x4804];
  struct RIPPLEEFFECT_s *ripple_effects; // 0x4808
  i32 ripple_effect_count; // 0x480c
  i32 ripple_effect_indices[2]; // 0x4810
  struct sGizFlockSys *gizflock_sys; // 0x4818
  u8 pad_481c[0x51a8 - 0x481c];
  struct FADER_s *faders; // 0x51a8
  i32 fader_count; // 0x51ac
  u8 pad_51b0[0x51bc - 0x51b0];
  struct PORTALDOOR_s *portal_doors; // 0x51bc
  i32 portal_door_count; // 0x51c0
  u8 pad_51c4[0x51cc - 0x51c4];
  struct TIGHTROPE_s *tightropes; // 0x51cc
  i32 tightrope_count; // 0x51d0
  struct SIGNAL_s *signals; // 0x51d4
  i32 signal_count; // 0x51d8
  struct LEVER_s *levers; // 0x51dc
  i32 lever_count; // 0x51e0
  struct GIZPANELSYS_s *gizpanel_sys; // 0x51e4
  u8 pad_51e8[0x51ec - 0x51e8];
  struct TECHNO_s *technos; // 0x51ec
  i32 techno_count; // 0x51f0
  struct GRAPPLE_s *grapples; // 0x51f4
  i32 grapple_count; // 0x51f8
  struct SHARD_s *shards; // 0x51fc
  i32 shard_count; // 0x5200
  struct WHIPPER_s *whippers; // 0x5204
  i32 whipper_count; // 0x5208
  struct ATTRACTO_s *attractos; // 0x520c
  i32 attracto_count; // 0x5210
  struct LEDGE_s *ledges; // 0x5214
  i32 ledge_count; // 0x5218
  struct SECURITYDOORSYS_s *securitydoor_sys; // 0x521c
  Unk_WorldInfo5220 *p5220; // 0x5220
  i32 gizmo_blowup_type_count; // 0x5224
  i32 gizmo_blowup_count; // 0x5228
  struct GIZMOBLOWUPTYPE_s *gizmo_blowup_types; // 0x522c
  GIZMOBLOWUP_s *gizmo_blowups; // 0x5230
  u8 pad_5234[0x5250 - 0x5234];
  struct numtx_s *gizmo_blowup_mtx_buffer; // 0x5250
  u8 pad_5254[0x5258 - 0x5254];
  i32 gizmo_blowup_extra_types; // 0x5258
  f32 f525c; // 0x525c
  struct MINICUT_s *minicuts; // 0x5260
  struct MINICUTPART_s *minicut_parts; // 0x5264
  i32 minicut_count; // 0x5268
  struct GIZTIMER_s *giz_timers; // 0x526c
  i32 giz_timer_count; // 0x5270
  struct GIZTORPMACHINESYS_s *giz_torp_machine_sys; // 0x5274, saga name
  struct GIZRANDOMSYS_s *giz_randoms; // 0x5278
  struct GIZSPECIALSYS_s *giz_special_sys; // 0x527c
  struct GAMEANTINODESYS_s *game_antinode_sys; // 0x5280
  struct EDGIZSHADOW_s *shadow_editor; // 0x5284
  struct GIZBOMBGENSYS_s *giz_bombgen_sys; // 0x5288
  u8 pad_528c[0x5290 - 0x528c];
  Unk636f40Aux *aux; // 0x5290
  u8 pad_5294[0x52f8 - 0x5294];
  struct PLUGSYS_s *plug_sys; // 0x52f8
  struct PUZZLESYS_s *puzzle_sys; // 0x52fc
  u8 pad_5300[0x5304 - 0x5300];
  i32 enabled; // 0x5304
  u8 pad_5308[0x53b0 - 0x5308];
  void *shop; // 0x53b0, shop_unk.cpp
  u8 pad_53b4[0x53c8 - 0x53b4];
};

// The current level and the one that is loading.
// GLOBAL: LEGOBATMAN 0x00ab39e8
extern WORLDINFO_s WorldInfo[2];
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x0095eb8c
extern i32 Text_Language; // language

AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);
