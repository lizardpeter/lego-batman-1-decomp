#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct CHARACTERANIM_s;

struct Unk62adf0CharInfo;
struct CharCfg00612090;
struct Item00610c80;
typedef struct CHARACTERDATA_s {
  i32 name_id; // 0x0
  u32 model_flags; // 0x4
  char *dir; // 0x8
  char *name; // 0xc
  union {
    CHARACTERANIM_s *animations; // 0x10
    Item00610c80 *items; // 0x10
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
