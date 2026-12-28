#pragma once
// gameapi/area_unk.h: one area's record, ADataList[i] (size 0xbc, LoadAreaData
// and Area_* in area_unk.cpp). Only offsets the matched code reads are named,
// the rest is padding. saga-pc's AREA_DATA (legoapi/lib/hub.h, size 0x9c) is
// NOT this layout: TCS has a u16 flags at 0x7a and index/level_count at
// 0x7c/0x7d; Batman has a u32 flags at 0x7c and index/level_count at
// 0x84/0x85. Starting at 0x84 the TCS fields sit 8 bytes later here
// (challenge_trial_time 0x84 -> 0x8c, minikit_id 0x8a -> 0x92), but not
// all the way down (i98 is at 0x98, not 0xa4), so don't copy saga's names for
// the tail without a read that proves the offset.

#include "../nu2api/nucore/common.h"

struct Unk4a64e0Entry;
typedef struct AREADATA_s {
  char dir[0x40]; // 0x0
  union {
    struct {
      char file[0x20]; // 0x40
      i16 levels[0xe]; // 0x60, level ids into LDataList
    };
    char file_40[0x78 - 0x40]; // 0x40
    struct {
      u8 pad_40[0x78 - 0x40];
      i16 s78; // 0x78, text id
      i16 s7a; // 0x7a
    };
  };
  union {
    u32 flags; // 0x7c, bit 0x40: keep area models in cutscenes
    struct {
      u32 : 2;
      u32 bonus_area : 1; // 0x7c:2
    };
  };
  f32 object_scale; // 0x80, ScaleGameObject's radius multiplier
  u8 index; // 0x84
  u8 level_count; // 0x85
  u8 pad_86[0x8c - 0x86];
  u16 challenge_trial_time; // 0x8c
  union {
    u8 episode_index; // 0x8e, set by InitGameAfterConfig
    i8 b8e; // 0x8e
  };
  u8 area_index; // 0x8f, its place in that episode
  u8 pad90[0x92 - 0x90]; // 0x90
  i16 minikit_id; // 0x92
  u8 pad_94[0x98 - 0x94];
  i32 true_hero_targets[2]; // 0x98, indexed by FreePlay (TrueHeroBarActive)
  i16 first_line; // 0xa0
  u8 line_count; // 0xa2
  u8 pad_a3[0xac - 0xa3];
  Unk4a64e0Entry *hub_ids; // 0xac
  void *player_item_types; // 0xb0
  u8 pad_b4[0xbc - 0xb4];
} AREADATA;

typedef struct AREAFIXUP {
  char *name;
  AREADATA **area;
} AREAFIXUP;
