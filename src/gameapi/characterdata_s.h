#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct CHARACTERANIM_s;

struct Unk62adf0CharInfo;
struct CharCfg00612090;
struct CHARACTERANIM_s;
struct MoveCharConfig;
struct Unk415bc0Inner;
struct Unk0042Char24;
struct Unk42def0Fl148;
struct Zap4e0Game;
struct ShockGame;
struct Unk42fe30Cfg;
struct Unk42f3a0Cfg;
struct GameCharacter00436170;
struct Unk432230Data;
struct GizPanelPlayerData;
struct SwObjFlags;
struct Unk4b6540Data;
struct Unk4b5ed0Data;
struct TfGameCharData;
struct Unk507100Cfg;
struct Unk5a73d0PlayerRec;
struct TechnoViewInfo;
struct HeadGameChar;
struct Sub24_005dfb50;
struct Unk601a40Sub2;
struct Sub2400;
struct GrappleMoveInfo;
struct Unk5abbd0Inner2;
struct Unk5e2de0Inner;
struct Unk5e25e0Gravity;
struct Unk5fead0Inner;
struct SecChar_0062b680;
struct Unk0062d160Data;
struct Unk631670Rec;
struct Unk637200Info;
struct Unk00637080Info;
struct Unk65a100Inner;
struct PushCharacter;
typedef struct CHARACTERDATA_s {
  union {
    i32 name_id; // 0x0
    u32 f0; // 0x0
  };
  union {
    u32 model_flags; // 0x4
    u8 flags4; // 0x4
  };
  char *dir; // 0x8
  char *name; // 0xc
  union {
    CHARACTERANIM_s *animations; // 0x10
    CHARACTERANIM_s *items; // 0x10
  };
  i16 animation_count; // 0x14
  i16 icon_model; // 0x16
  void *move_fn; // 0x18
  void *animate_fn; // 0x1c
  void *post_animate_fn; // 0x20
  union {
    void *game_character; // 0x24
    Unk62adf0CharInfo *info; // 0x24
    CharCfg00612090 *cfg; // 0x24
    MoveCharConfig *config; // 0x24
    Unk415bc0Inner *inner; // 0x24
    Unk0042Char24 *game; // 0x24
    Unk42def0Fl148 *p24; // 0x24
    char *game_24; // 0x24
    Zap4e0Game *game_24_; // 0x24
    ShockGame *game_24__; // 0x24
    Unk42fe30Cfg *cfg_24; // 0x24
    Unk42f3a0Cfg *cfg_24_; // 0x24
    GameCharacter00436170 *game_24___; // 0x24
    Unk432230Data *data; // 0x24
    struct {
    char pad[0x13c];
    u32 f13c;
  } *c; // 0x24
    GizPanelPlayerData *data_24; // 0x24
    SwObjFlags *f; // 0x24
    Unk4b6540Data *data_24_; // 0x24
    Unk4b5ed0Data *data_24__; // 0x24
    u8 *f24; // 0x24, byte at +0x144
    TfGameCharData *game_character_24; // 0x24
    Unk507100Cfg *c_24; // 0x24
    Unk5a73d0PlayerRec *rec; // 0x24
    TechnoViewInfo *info_24; // 0x24
    HeadGameChar *gc; // 0x24
    struct {
    u8 pad0[0x236];
    i8 type; // 0x236
  } *p24_24; // 0x24
    Sub24_005dfb50 *p24_24_; // 0x24
    struct Unk601a40Sub2 *sub24; // 0x24
    struct {
    char pad0[0x208];
    i8 f208;
  } *f24_24; // 0x24
    Sub2400 *f24_24_; // 0x24
    GrappleMoveInfo *info_24_; // 0x24
    Unk5abbd0Inner2 *p24_24__; // 0x24
    Unk5e2de0Inner *inner_24; // 0x24
    Unk5e25e0Gravity *game_24____; // 0x24
    Unk5fead0Inner *inner_24_; // 0x24
    SecChar_0062b680 *ch; // 0x24
    Unk0062d160Data *game_character_24_; // 0x24
    Unk631670Rec *inner_24__; // 0x24
    Unk637200Info *info_24__; // 0x24
    Unk00637080Info *info24; // 0x24
    struct {
    char pad0[0x14c];
    u8 f14c;
  } *f24_24__; // 0x24
    Unk65a100Inner *f24_24___; // 0x24
    PushCharacter *character; // 0x24
  };
  void *effects; // 0x28
  f32 scaled_radius; // 0x2c
  f32 collision_radius; // 0x30
  f32 bottom; // 0x34
  f32 top; // 0x38
  f32 model_scale; // 0x3c
  u32 ai_path_capabilities; // 0x40
  u32 extra_flags; // 0x44
} CHARACTERDATA;
