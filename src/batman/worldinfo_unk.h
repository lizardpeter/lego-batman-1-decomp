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
#include "../gameapi/bolttypekw_s.h"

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
  union {
    Unk_WorldInfo5220Entry *list; // 0x0
    int a; // 0x0
  };
  union {
    Unk_WorldInfo5220Entry *temp_list; // 0x4
    int b; // 0x4
  };
  i32 count; // 0x8
  u8 padc[0x10 - 0xc]; // 0xc
  i32 f10; // 0x10
  f32 draw_distance; // 0x14
  f32 pickup_scale; // 0x18
  f32 gravity; // 0x1c
};

// One per level object (0x10 bytes), after saga's LEVEL_OBJECT_RUNTIME: a
// special handle, then what the loader adds. Indexed by level-object id.
struct LEVEL_OBJECT_RUNTIME_s {
  nuhspecial_s special; // 0x00
  i16 platform_id;      // 0x0c, saga name
  u8 active;            // 0x0e, nonzero: the level has this object
  u8 pad0f;
};

struct Unk4b5f50Mid;
struct SpecialSfxEntry;
struct SpecialSfxEvent;
struct LEVELDATA_s;
struct Unk636f40Aux;
struct World00656ce0List;
struct Unk4b5f50Mid;
struct LEVELDATA_s;
struct nugscn_s;
struct LEVELDATA_s;
struct LEVELDATA_s;
struct LEVELDATA_s;
struct LEVELDATA_s;
struct AREADATA_s;
struct AREADATA_s;
struct TECHNO_s;
struct LEVEL_OBJECT_RUNTIME_s;
struct GIZOBSTACLESYS_s;
struct AREADATA_s;
struct Unk00659cc0Sys;
struct AISYS_s;
struct Unk5e2220Table;
struct GIZPANELSYS_s;
struct PUZZLESYS_s;
struct Unk5a5330Ref;
struct GIZDIGSYS_s;
struct Unk5fd7a0Ent;
struct LEVELDATA_s;
struct LEVELDATA_s;
struct GIZMOBLOWUP_s;
struct AREADATA_s;
struct PUSHBLOCK_s;
struct ShadowEd00439fd0;
struct StatusPiece64;
// One minikit model set of the world, 0x18 each from 0x2994.
struct StatusMiniKitSet64 {
  void *scene;
  StatusPiece64 *pieces;
  u8 piece_count;
  char pad9[0x18 - 9];
};
struct LEVEL_OBJECT_RUNTIME_s;
struct Res006111a0;
struct Res006111a0;
struct Res006111a0;
struct GRAPPLE_s;
struct LEVEL_OBJECT_RUNTIME_s;
struct CutLevelProgress;
struct cutsys_s;
struct LEVEL_OBJECT_RUNTIME_s;
struct TUBE_s;
struct LEVELDATA_s;
struct Unk_WorldInfo5220;
struct CutLevelProgress;
struct DynSockSys;
struct AREADATA_s;
struct Unk5fd7a0Ent;
struct PunchRails;
struct Unk4b5f50Mid;
struct Unk4d1100Grabber;
struct Unk41a080Splines;
struct Unk4b5f50Mid;
struct Obj00656ce0;
struct Unk_WorldInfo5220;
struct Unk4b5f50Mid;
struct AISYS_s;
struct LEVEL_OBJECT_RUNTIME_s;
struct Unk004fcca0AnimList;
struct GIZMOBLOWUP_s;
struct AREADATA_s;
struct Unk41a080Splines;
struct LEVEL_OBJECT_RUNTIME_s;
struct Unk4b5f50Mid;
struct GAMEANIMSYS_s;
struct GIZFLOW;
struct LevelData004afd60;
struct List00430f60;
struct Obj00656ce0;
struct Parallax004afd60;
struct TRAFFICANIMSYS_s;
struct cutsys_s;
struct LEVELDATA_s;
struct nuvec_s;
struct LgoWorld140;
struct AREADATA_s;
struct ShadowEditor_s;
struct LEVELDATA_s;
struct CamObj00611d20;
struct FzList;
struct Unk4b5f50Mid;
struct GIZMOBLOWUP_s;
struct Res006111a0;
struct Unk6665f10Inner;
struct AREADATA_s;
struct Unk00648040Ent {
  void *ptr;
  i32 val;
  u8 flag;
  char pad[0x0f];
};
struct CutsceneEntry_s;
struct LEVELDATA_s;
struct Unk5e2e90Ent;
struct Unk5e3410Ent;
struct Unk4b5f50Mid;
struct GIZTORPMACHINESYS_s;
struct GRABBERSYS_s;
struct Unk4b5f50Mid;
struct CutLevelProgress;
struct LEVELDATA_s;
struct LEVELDATA_s;
struct SockSlotView;
struct AREADATA_s;
struct APIDEBRISSYS_s;
struct level_sfx_pulse_prefix_s;
struct vufnt_s;
struct Unk479990Flags;
struct AreaView004374e0;
struct partdebrissys_s;
struct LFO_AREADATA;
struct BDSYS_s;
struct FUN_00632110_sys;
struct HubMkLevel;
struct MINIKIT;
struct Sys004316f0;
struct AreaData0060ea60;
struct LevelObject0060ea60;
struct Unk43d9d0P8;
struct Unk005c2250Area;
struct WORLDINFO_s {
  union {
    u8 pad0[0x80]; // 0x0
    struct {
      u8 pad_0[0x14 - 0x0];
      i32 f14; // 0x14
    };
  };
  char config_file[0x80]; // 0x80
  variptr_u buf100; // 0x100
  union {
    variptr_u buf104; // 0x104
    u8 buf104_104[4]; // 0x104
    char buf104_104_[4]; // 0x104
  };
  union {
    variptr_u bufEnd108; // 0x108
    u8 bufEnd108_108[4]; // 0x108
    char buf108[4]; // 0x108
  };
  i32 config_count; // 0x10c
  u8 pad_110[0x114 - 0x110];
  i32 i114; // 0x114, nonzero: Game_Exit dumps this world
  u8 pad_118[0x11c - 0x118];
  u8 reset_flags; // 0x11c, bit 0 kill bombs on reset
  u8 pad_11d[0x120 - 0x11d];
  union {
    i32 level_idx; // 0x120
    u32 f120; // 0x120
  };
  i32 i124; // 0x124, SuperCounter_AreaCheck area
  u8 pad_128[0x12c - 0x128];
  union {
    struct LEVELDATA_s *current_level; // 0x12c
    LEVELDATA_s *f12c; // 0x12c
    LEVELDATA_s *area_12c; // 0x12c
    LEVELDATA_s *p12c; // 0x12c
    i32 f12c_12c; // 0x12c
    LEVELDATA_s *inner; // 0x12c
    LEVELDATA_s *level; // 0x12c
    LEVELDATA_s *a; // 0x12c
    LEVELDATA_s *level_12c; // 0x12c
    LEVELDATA_s *obj; // 0x12c
    char *p12c_12c; // 0x12c
    LEVELDATA_s *current_level_12c; // 0x12c
    u32 f12c_12c_; // 0x12c
    LevelData004afd60 *current_level_12c_; // 0x12c
    LEVELDATA_s *level_12c_; // 0x12c
    LEVELDATA_s *current_level_12c__; // 0x12c
    struct {
    char pad0[0xd0];
    f32 f_d0;
  } *level_12c__; // 0x12c
    void *level_12c___; // 0x12c
    LEVELDATA_s *info; // 0x12c
    struct {
    char pad0[0x64];
    u32 flags;
  } *p12c_12c_; // 0x12c
    LEVELDATA_s *vt; // 0x12c
    LEVELDATA_s *vt_12c; // 0x12c
    HubMkLevel *current_level_12c___; // 0x12c
  };
  union {
    struct AREADATA_s *area; // 0x130
    char *area_130; // 0x130
    AREADATA_s *b; // 0x130
    AREADATA_s *cam; // 0x130
    struct AREADATA_s *inner_130; // 0x130
    i32 level2; // 0x130
    AREADATA_s *p130; // 0x130
    AREADATA_s *p130_130; // 0x130
    AREADATA_s *area_130_; // 0x130
    AREADATA_s *area_130__; // 0x130
    void *area_130___; // 0x130
    AREADATA_s *f130; // 0x130
    AREADATA_s *cam_130; // 0x130
    Unk479990Flags *p130_130_; // 0x130
    AreaView004374e0 *area_130____; // 0x130
    LFO_AREADATA *area_130_____; // 0x130
    AreaData0060ea60 *area_130______; // 0x130
    Unk005c2250Area *area_130_______; // 0x130
  };
  union {
    CutLevelProgress *inner_134; // 0x134
    CutLevelProgress *level_progress; // 0x134
    CutLevelProgress *level_progress_134; // 0x134
  };
  union {
    void *p138; // 0x138
    Unk4b5f50Mid *p138_138; // 0x138
    Unk4b5f50Mid *mid; // 0x138
    Unk4b5f50Mid *debris; // 0x138
    Unk4b5f50Mid *fx; // 0x138
    char *p138_138_; // 0x138
    Unk4b5f50Mid *p138_138__; // 0x138
    Unk4b5f50Mid *game_debris_sys; // 0x138
    Unk4b5f50Mid *inner_138; // 0x138
    Unk4b5f50Mid *p138_138___; // 0x138
    Unk4b5f50Mid *p138_138____; // 0x138
    i32 i138; // 0x138
    APIDEBRISSYS_s *game_debris_sys_138; // 0x138
    Unk43d9d0P8 *p138_138_____; // 0x138
  };
  union {
    void *part_debris; // 0x13c
    PARTDEBRISSYS *part_debris_sys; // 0x13c
  };
  union {
    nugscn_s *scn140; // 0x140
    void *scn140_140; // 0x140
    nugscn_s *current_gscn; // 0x140
    LgoWorld140 *p140; // 0x140
  };
  u8 pad_144[0x148 - 0x144];
  nugscn_s *scn148; // 0x148
  u8 pad4[0x2964 - 0x14c]; // 0x14c
  void *terrain; // 0x2964
  struct GAMEANIMSYS_s *game_anim_sys; // 0x2968
  u8 pad_296c[0x2974 - 0x296c];
  i32 i2974; // 0x2974
  nugscn_s *icons_gscn; // 0x2978
  void *scene; // 0x297c
  union {
    StatusPiece64 *pieces; // 0x2980
    i32 i2980; // 0x2980
  };
  u8 piece_count; // 0x2984
  u8 pad_2985[0x2994 - 0x2985];
  union {
    StatusMiniKitSet64 minikit[1]; // 0x2994
    Unk00648040Ent ents_2994[2]; // 0x2994
  };
  u8 pad_29c4[0x29c8 - 0x29c4];
  union {
    i32 **p29c8; // 0x29c8
    MINIKIT **minikits; // 0x29c8, one per area
  };
  union {
    struct SOCKSYS_s *sock_sys; // 0x29cc
    DynSockSys *sock_sys_29cc; // 0x29cc
    SockSlotView **slots_29cc; // 0x29cc
  };
  union {
    struct Unk_WorldApiObjSys *api_object_sys; // 0x29d0, APIOBJECTSYS_s
    struct {
    u32 a;
    u32 b;
    u64 mask;
  } *f29d0; // 0x29d0
    struct {
    u32 f0;
    u32 f4;
    u64 line_of_sight[64]; // 0x8
  } *object_sys; // 0x29d0
  };
  u8 pad_29d4[0x2ad8 - 0x29d4];
  u8 *p2ad8; // 0x2ad8, one byte per portal room (GizObstacles_Draw)
  union {
    i32 page_pp; // 0x2adc
    u8 page; // 0x2adc
  };
  i32 page_part; // 0x2ae0
  i32 startPage; // 0x2ae4
  i32 page_grass; // 0x2ae8
  void *burnset; // 0x2aec
  union {
    void *cutscene_sys; // 0x2af0
    World00656ce0List *list; // 0x2af0
    Unk5a5330Ref *ref; // 0x2af0
    cutsys_s *list_2af0; // 0x2af0
    struct cutsys_s *cutscene_sys_2af0; // 0x2af0
  };
  union {
    void *rtl_set; // 0x2af4
    char *entries_2af4; // 0x2af4
  };
  u8 pad_2af8[0x2b04 - 0x2af8];
  union {
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x2b04, saga name
    u8 *specials; // 0x2b04, 0x10 per special
    char *items; // 0x2b04
    LEVEL_OBJECT_RUNTIME_s *specials_2b04; // 0x2b04
    LEVEL_OBJECT_RUNTIME_s *objects; // 0x2b04
    LEVEL_OBJECT_RUNTIME_s *panels; // 0x2b04
    LEVEL_OBJECT_RUNTIME_s *level_objects; // 0x2b04
    LEVEL_OBJECT_RUNTIME_s *specials_2b04_; // 0x2b04
    struct LEVEL_OBJECT_RUNTIME_s *specials_2b04__; // 0x2b04
    Parallax004afd60 *parallax; // 0x2b04
    LevelObject0060ea60 *lev_objs_2b04; // 0x2b04
  };
  union {
    u8 pad6[0x2b0c - 0x2b08]; // 0x2b08
    i32 **table_2b08; // 0x2b08
    Unk41a080Splines *splines; // 0x2b08
    Unk41a080Splines *splines_2b08; // 0x2b08
    i32 *table_2b08_; // 0x2b08
    CamObj00611d20 **table_2b08__; // 0x2b08
  };
  union {
    GIZMOSYS_s *gizmoSys2b0c; // 0x2b0c
    void *gizmo_sys; // 0x2b0c
    Unk00659cc0Sys *gizmoSys; // 0x2b0c
  };
  union {
    void *p2b10; // 0x2b10
    struct GIZFLOW *giz_flow; // 0x2b10
  };
  u8 pad_2b14[0x2bec - 0x2b14];
  union {
    struct CHARPLATFORMSYS_s *char_platform_sys; // 0x2bec
    void *f2bec; // 0x2bec
  };
  f32 *area_entries; // 0x2bf0, 0x80 bytes per area
  u8 pad_2bf4[0x2bf8 - 0x2bf4];
  union {
    AISYS_s *aiSys2bf8; // 0x2bf8
    AISYS_s *ai; // 0x2bf8
    void *ai_2bf8; // 0x2bf8
    AISYS_s *ai_2bf8_; // 0x2bf8
  };
  i32 processor_count; // 0x2bfc
  u8 processors[0x4780 - 0x2c00]; // 0x2c00, 0xdc-byte LEVELSCRIPTPROCESS
  void *ai_path_cnx_control_sys; // 0x4780
  union {
    void *ai_path_cnx_helper_sys; // 0x4784
    struct Unk5e2220Table *tbl4784; // 0x4784
  };
  struct AITRIGGERSETSYS_s *ai_trigger_set_sys; // 0x4788
  u8 pad_478c[0x4790 - 0x478c];
  struct TELEPORT_s *teleports; // 0x4790
  i32 teleport_count; // 0x4794
  union {
    struct Unk5fd7a0Ent *zipups; // 0x4798
    Unk5fd7a0Ent *ents_4798; // 0x4798
    Unk5fd7a0Ent *items_4798; // 0x4798
  };
  i32 zipup_count; // 0x479c
  union {
    struct TUBE_s *tubes; // 0x47a0
    TUBE_s *entries_47a0; // 0x47a0
  };
  union {
    i32 tube_count; // 0x47a4
    u32 count_47a4; // 0x47a4
  };
  u8 pad_47a8[0x47b4 - 0x47a8];
  union {
    struct GIZOBSTACLESYS_s *giz_obstacle_sys; // 0x47b4
    GIZOBSTACLESYS_s *table; // 0x47b4
    void *obstacles; // 0x47b4
    FzList *list_47b4; // 0x47b4
  };
  struct GIZBUILDITSYS_s *giz_buildit_sys; // 0x47b8
  struct GIZFORCESYS_s *giz_force_sys; // 0x47bc
  union {
    struct GIZDIGSYS_s *giz_dig_sys; // 0x47c0
    struct GIZDIGSYS_s *sys_47c0; // 0x47c0
  };
  struct EQUIVALENTOBJECTGROUP_s *equivalent_groups; // 0x47c4
  i32 equivalent_group_count; // 0x47c8
  Unk004fcca0AnimList *anims; // 0x47cc
  union {
    struct PUSHBLOCK_s *pushblocks; // 0x47d0
    PUSHBLOCK_s *ents_47d0; // 0x47d0
  };
  i32 pushblock_count; // 0x47d4
  nuvec_s *positions; // 0x47d8
  i32 position_count; // 0x47dc
  i32 count; // 0x47e0
  union {
    SpecialSfxEntry *entries; // 0x47e4
    char *buf47e4; // 0x47e4
  };
  i32 event_count; // 0x47e8
  union {
    SpecialSfxEvent *events; // 0x47ec
    char *buf47ec; // 0x47ec
  };
  u8 pad_47f0[0x47f4 - 0x47f0];
  struct SPINNER_s *spinners; // 0x47f4
  i32 spinner_count; // 0x47f8
  void *spinner_pool; // 0x47fc
  union {
    struct GRABBERSYS_s *grabber_sys; // 0x4800
    Unk4d1100Grabber *grabber; // 0x4800
    GRABBERSYS_s *grabber_4800; // 0x4800
  };
  u8 pad_4804[0x4808 - 0x4804];
  struct RIPPLEEFFECT_s *ripple_effects; // 0x4808
  i32 ripple_effect_count; // 0x480c
  union {
    i32 ripple_effect_indices[2]; // 0x4810
    i32 water_ripple_effect; // 0x4810
    struct {
      u8 pad_4810[0x4814 - 0x4810];
      i32 sabre_ripple_effect; // 0x4814
    };
  };
  union {
    struct sGizFlockSys *gizflock_sys; // 0x4818
    Unk6665f10Inner *inner_4818; // 0x4818
  };
  Unk5e2e90Ent *ents_481c; // 0x481c
  i32 count_4820; // 0x4820
  u8 pad_4824[0x4c28 - 0x4824];
  BoltTypeKw_s bolt_types[8]; // 0x4c28
  struct FADER_s *faders; // 0x51a8
  i32 fader_count; // 0x51ac
  u8 pad_51b0[0x51bc - 0x51b0];
  struct PORTALDOOR_s *portal_doors; // 0x51bc
  i32 portal_door_count; // 0x51c0
  union {
    void *pulses_sys; // 0x51c4
    level_sfx_pulse_prefix_s *pulses_sys_51c4; // 0x51c4
  };
  u8 pad_51c8[0x51cc - 0x51c8];
  struct TIGHTROPE_s *tightropes; // 0x51cc
  i32 tightrope_count; // 0x51d0
  union {
    struct SIGNAL_s *signals; // 0x51d4
    char *items_51d4; // 0x51d4
  };
  i32 signal_count; // 0x51d8
  struct LEVER_s *levers; // 0x51dc
  i32 lever_count; // 0x51e0
  union {
    struct GIZPANELSYS_s *gizpanel_sys; // 0x51e4
    GIZPANELSYS_s *sys; // 0x51e4
  };
  u8 pad_51e8[0x51ec - 0x51e8];
  union {
    struct TECHNO_s *technos; // 0x51ec
    TECHNO_s *ents; // 0x51ec
  };
  i32 techno_count; // 0x51f0
  union {
    struct GRAPPLE_s *grapples; // 0x51f4
    GRAPPLE_s *ents_51f4; // 0x51f4
  };
  i32 grapple_count; // 0x51f8
  struct SHARD_s *shards; // 0x51fc
  i32 shard_count; // 0x5200
  struct WHIPPER_s *whippers; // 0x5204
  i32 whipper_count; // 0x5208
  union {
    struct ATTRACTO_s *attractos; // 0x520c
    char *list_520c; // 0x520c
  };
  i32 attracto_count; // 0x5210
  struct LEDGE_s *ledges; // 0x5214
  i32 ledge_count; // 0x5218
  struct SECURITYDOORSYS_s *securitydoor_sys; // 0x521c
  union {
    Unk_WorldInfo5220 *p5220; // 0x5220
    Unk_WorldInfo5220 *sys_5220; // 0x5220
    Unk_WorldInfo5220 *list_5220; // 0x5220
  };
  i32 gizmo_blowup_type_count; // 0x5224
  union {
    i32 gizmo_blowup_count; // 0x5228
    u32 f5228; // 0x5228
  };
  struct GIZMOBLOWUPTYPE_s *gizmo_blowup_types; // 0x522c
  union {
    GIZMOBLOWUP_s *gizmo_blowups; // 0x5230
    GIZMOBLOWUP_s *blowups; // 0x5230
    char *ents_5230; // 0x5230
    GIZMOBLOWUP_s *list_5230; // 0x5230
    GIZMOBLOWUP_s *items_5230; // 0x5230
  };
  i32 list_count; // 0x5234
  GIZMOBLOWUP_s **list_5238; // 0x5238
  u8 pad_523c[0x5250 - 0x523c];
  struct numtx_s *gizmo_blowup_mtx_buffer; // 0x5250
  u8 pad_5254[0x5258 - 0x5254];
  i32 gizmo_blowup_extra_types; // 0x5258
  f32 f525c; // 0x525c
  struct MINICUT_s *minicuts; // 0x5260
  struct MINICUTPART_s *minicut_parts; // 0x5264
  i32 minicut_count; // 0x5268
  struct GIZTIMER_s *giz_timers; // 0x526c
  i32 giz_timer_count; // 0x5270
  union {
    struct GIZTORPMACHINESYS_s *giz_torp_machine_sys; // 0x5274, saga name
    GIZTORPMACHINESYS_s *list_5274; // 0x5274
  };
  struct GIZRANDOMSYS_s *giz_randoms; // 0x5278
  struct GIZSPECIALSYS_s *giz_special_sys; // 0x527c
  struct GAMEANTINODESYS_s *game_antinode_sys; // 0x5280
  union {
    struct EDGIZSHADOW_s *shadow_editor; // 0x5284
    ShadowEd00439fd0 *shadow_editor_5284; // 0x5284
    ShadowEditor_s *shadow_editor_5284_; // 0x5284
  };
  struct GIZBOMBGENSYS_s *giz_bombgen_sys; // 0x5288
  union {
    PunchRails *rails; // 0x528c
    void *f528c; // 0x528c
    FUN_00632110_sys *sys_528c; // 0x528c
  };
  Unk636f40Aux *aux; // 0x5290
  union {
    char *arr5294[1]; // 0x5294
    Res006111a0 *tbl[1]; // 0x5294
    Res006111a0 *res[11]; // 0x5294
    Res006111a0 *specials_5294[11]; // 0x5294
    char *res_5294[11]; // 0x5294
    Res006111a0 *items_5294[0xb]; // 0x5294
  };
  union {
    void *shared[11]; // 0x52c0
    i32 slots[0xb]; // 0x52c0
  };
  union {
    void *pack; // 0x52ec
    i32 f52ec; // 0x52ec
  };
  struct TRAFFICANIMSYS_s *trafficanim_sys; // 0x52f0
  union {
    u8 *f52f4; // 0x52f4
    BDSYS_s *backdrop_sys; // 0x52f4
  };
  struct PLUGSYS_s *plug_sys; // 0x52f8
  union {
    struct PUZZLESYS_s *puzzle_sys; // 0x52fc
    PUZZLESYS_s *puzzle; // 0x52fc
  };
  union {
    struct List00430f60 *f5300; // 0x5300
    Sys004316f0 *sys_5300; // 0x5300
  };
  i32 enabled; // 0x5304
  u8 pad_5308[0x5380 - 0x5308];
  f32 amb[3]; // 0x5380
  f32 scale; // 0x538c
  u8 pad_5390[0x5398 - 0x5390];
  union {
    void *entries_5398; // 0x5398
    CutsceneEntry_s *entries_5398_; // 0x5398
  };
  i32 entry_count; // 0x539c
  void *f53a0; // 0x53a0
  Unk5e3410Ent *tbl_53a4; // 0x53a4
  i32 tblcount; // 0x53a8
  union {
    i32 enabled_53ac; // 0x53ac
    VUFNT *font; // 0x53ac
  };
  void *shop; // 0x53b0, shop_unk.cpp
  union {
    Obj00656ce0 *hidden; // 0x53b4
    Obj00656ce0 *f53b4; // 0x53b4
  };
  i32 count_53b8; // 0x53b8
  char *specials_53bc; // 0x53bc
  u8 pad_53c0[0x53c8 - 0x53c0];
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
