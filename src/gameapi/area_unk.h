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

struct APICHARACTERMODELLIST_s;
struct SCElem51c;
struct SCElem51c;
typedef struct AREADATA_s {
  union {
    struct {
      char dir[0x40]; // 0x0
      union {
        struct {
          char file[0x20]; // 0x40
          i16 levels[0xe]; // 0x60, level ids into LDataList
        };
        char file_40[0x78 - 0x40]; // 0x40
        struct {
          u8 pad_40[0x60 - 0x40];
          i16 s60[1]; // 0x60
          u8 pad_62[0x78 - 0x62];
          i16 s78; // 0x78, text id
          i16 s7a; // 0x7a
        };
        struct {
          u8 pad_40_[0x60 - 0x40];
          i16 level; // 0x60
          u8 pad_62_[0x7a - 0x62];
          u8 req7a; // 0x7a
        };
      };
    };
    u8 f_0[0x7c]; // 0x0
  };
  union {
    u32 flags; // 0x7c, bit 0x40: keep area models in cutscenes
    struct {
      u32 : 2;
      u32 bonus_area : 1; // 0x7c:2
    };
    i32 flags_7c; // 0x7c
    struct {
      u8 flag7c_0 : 2; // 0x7c:0
      u8 flag7c_2 : 1; // 0x7c:2
    };
    struct {
      u32 b0 : 1;     // 0x7c:0
      u32 ending : 1; // 0x7c:1
      u32 : 1;
      u32 b3 : 1;      // 0x7c:3
      u32 minikit : 1; // 0x7c:4
      u32 b5 : 1;      // 0x7c:5
      u32 hub : 1;     // 0x7c:6
      u32 b7 : 25;     // 0x7c:7
    };
    u8 f7c; // 0x7c
  };
  f32 object_scale;       // 0x80, ScaleGameObject's radius multiplier
  u8 index;               // 0x84
  u8 level_count;         // 0x85
  i8 cheat;               // 0x86
  u8 super_counter_count; // 0x87
  union {
    void *super_counters; // 0x88
    u32 f_88;             // 0x88
    SCElem51c *elems;     // 0x88
  };
  u16 challenge_trial_time; // 0x8c
  union {
    struct {
      union {
        u8 episode_index; // 0x8e, set by InitGameAfterConfig
        i8 b8e;           // 0x8e
      };
      union {
        u8 area_index;    // 0x8f, its place in that episode
        i8 area_index_8f; // 0x8f
      };
    };
    u8 f_8e[2]; // 0x8e
  };
  i16 area_music; // 0x90
  i16 minikit_id; // 0x92
  i16 boss_id;    // 0x94
  u8 pad_96[0x98 - 0x96];
  union {
    i32 true_hero_targets[2]; // 0x98, indexed by FreePlay (TrueHeroBarActive)
    iptr story_coins;         // 0x98
    struct {
      u32 f_98;            // 0x98
      iptr freeplay_coins; // 0x9c
    };
    struct {
      u8 pad_98[0x9c - 0x98];
      u32 f_9c; // 0x9c
    };
    u32 true_hero_targets_98[2]; // 0x98
  };
  i16 first_line;       // 0xa0
  u8 line_count;        // 0xa2
  u8 alternative_count; // 0xa3
  union {
    void *alternatives; // 0xa4
    u32 f_a4;           // 0xa4
  };
  uptr f_a8; // 0xa8
  union {
    APICHARACTERMODELLIST_s *hub_ids; // 0xac
    uptr f_ac;                        // 0xac
  };
  void *player_item_types; // 0xb0
  u32 coin_total;          // 0xb4
  f32 icon_scale;          // 0xb8
} AREADATA;

typedef struct AREAFIXUP {
  char *name;
  AREADATA **area;
} AREAFIXUP;
