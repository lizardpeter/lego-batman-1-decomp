#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct CHARACTERANIM_s;

struct PushCharacter;
struct PushCharacter;
struct CHARACTERANIM_s;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct SecChar_0062b680;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct PushCharacter;
struct Unk_GameObject54_24;
struct CCAnim00628a70;
struct CCEffect00628a70;
struct CHARCONFIG_RUNTIME_s;
struct Unk4a84c0Cd2;
typedef struct CHARACTERDATA_s {
  union {
    i32 name_id; // 0x0
    u32 f0; // 0x0
  };
  union {
    u32 model_flags; // 0x4
    u8 flags4; // 0x4
  };
  union {
    char *dir; // 0x8
    u32 f8; // 0x8
  };
  union {
    char *name; // 0xc
    u32 fc; // 0xc
  };
  union {
    CHARACTERANIM_s *animations; // 0x10
    CHARACTERANIM_s *items; // 0x10
    CCAnim00628a70 *animations_10; // 0x10
    i32 f10; // 0x10
  };
  union {
    i16 animation_count; // 0x14
    u16 animation_count_14; // 0x14
  };
  i16 icon_model; // 0x16
  void *move_fn; // 0x18
  void *animate_fn; // 0x1c
  void *post_animate_fn; // 0x20
  union {
    void *game_character; // 0x24
    PushCharacter *info; // 0x24
    PushCharacter *cfg; // 0x24
    PushCharacter *config; // 0x24
    PushCharacter *inner; // 0x24
    PushCharacter *game; // 0x24
    PushCharacter *p24; // 0x24
    char *game_24; // 0x24
    PushCharacter *game_24_; // 0x24
    PushCharacter *game_24__; // 0x24
    PushCharacter *cfg_24; // 0x24
    PushCharacter *cfg_24_; // 0x24
    PushCharacter *game_24___; // 0x24
    PushCharacter *data; // 0x24
    struct {
    char pad[0x13c];
    u32 f13c;
  } *c; // 0x24
    PushCharacter *data_24; // 0x24
    PushCharacter *f; // 0x24
    PushCharacter *data_24_; // 0x24
    PushCharacter *data_24__; // 0x24
    u8 *f24; // 0x24, byte at +0x144
    PushCharacter *game_character_24; // 0x24
    PushCharacter *c_24; // 0x24
    PushCharacter *rec; // 0x24
    PushCharacter *info_24; // 0x24
    PushCharacter *gc; // 0x24
    struct {
    u8 pad0[0x236];
    i8 type; // 0x236
  } *p24_24; // 0x24
    PushCharacter *p24_24_; // 0x24
    struct PushCharacter *sub24; // 0x24
    struct {
    char pad0[0x208];
    i8 f208;
  } *f24_24; // 0x24
    PushCharacter *f24_24_; // 0x24
    PushCharacter *info_24_; // 0x24
    PushCharacter *p24_24__; // 0x24
    PushCharacter *inner_24; // 0x24
    PushCharacter *game_24____; // 0x24
    PushCharacter *inner_24_; // 0x24
    SecChar_0062b680 *ch; // 0x24
    PushCharacter *game_character_24_; // 0x24
    PushCharacter *inner_24__; // 0x24
    PushCharacter *info_24__; // 0x24
    PushCharacter *info24; // 0x24
    struct {
    char pad0[0x14c];
    u8 f14c;
  } *f24_24__; // 0x24
    PushCharacter *f24_24___; // 0x24
    PushCharacter *character; // 0x24
    PushCharacter *p24_24___; // 0x24
    Unk_GameObject54_24 *character_24; // 0x24
    CHARCONFIG_RUNTIME_s *runtime; // 0x24
    Unk4a84c0Cd2 *p24_24____; // 0x24
  };
  union {
    void *effects; // 0x28
    CCEffect00628a70 *effects_28; // 0x28
  };
  f32 scaled_radius; // 0x2c
  f32 collision_radius; // 0x30
  f32 bottom; // 0x34
  f32 top; // 0x38
  f32 model_scale; // 0x3c
  u32 ai_path_capabilities; // 0x40
  u32 extra_flags; // 0x44
} CHARACTERDATA;
