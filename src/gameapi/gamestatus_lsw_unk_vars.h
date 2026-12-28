#pragma once

// Variables of gamestatus_lsw_unk.cpp that other files use or that are one
// object. Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

struct COLLECTID;
struct COLLECTID;
typedef struct Unk_00ad0bd8_s { // size 0x18
  union {
    i32 f_0[6]; // 0x0
    struct {
      u8 pad_0[0x6 - 0x0];
      u16 f_6; // 0x6
    };
    COLLECTID *list; // 0x0
  };
} Unk_00ad0bd8_s;
// GLOBAL: LEGOBATMAN 0x00ad0bd8
extern Unk_00ad0bd8_s g_unk00ad0bd8;

struct STATUS_STAGE_s;
struct AREADATA_s;
struct MISSIONDATA_s;
struct STATUS_STAGE_s;
struct EpLevelEntry;
typedef struct Unk_00ad18a8_s { // size 0x160
  union {
    void *lsw_packet; // 0x0
    int f0;           // 0x0
  };
  union {
    uptr f_4;                                             // 0x4
    i32 (*init_callback)(void *world, Unk_00ad18a8_s *p); // 0x4
    int f4;                                               // 0x4
  };
  union {
    uptr f_8; // 0x8
    int f8;   // 0x8
  };
  union {
    uptr f_c;                     // 0xc
    void (*cb)(Unk_00ad18a8_s *); // 0xc
  };
  union {
    uptr f_10;                                                // 0x10
    int f10;                                                  // 0x10
    void (*draw_background_callback)(Unk_00ad18a8_s *packet); // 0x10
  };
  union {
    uptr f_14;                               // 0x14
    void (*area_callback)(AREADATA_s *area); // 0x14
    int f14;                                 // 0x14
  };
  union {
    uptr f_18;                                     // 0x18
    void (*completed_callback)(Unk_00ad18a8_s *p); // 0x18
    int f18;                                       // 0x18
  };
  union {
    uptr f_1c;                                 // 0x1c
    void (*final_callback)(Unk_00ad18a8_s *p); // 0x1c
    int f1c;                                   // 0x1c
  };
  union {
    AREADATA_s *f_20; // 0x20
    void *area;       // 0x20
  };
  EpLevelEntry *episode;         // 0x24
  u32 *score;                    // 0x28
  struct MISSIONDATA_s *mission; // 0x2c
  char rumble0[0x14];            // 0x30
  char rumble1[0x14];            // 0x44
  f32 area_time;                 // 0x58
  f32 collected_score;           // 0x5c
  f32 true_hero_target;          // 0x60
  f32 true_hero_percent;         // 0x64
  f32 previous_best_time;        // 0x68
  f32 new_best_time;             // 0x6c
  f32 elapsed_time;              // 0x70
  f32 f_74;                      // 0x74
  u32 previous_best_score;       // 0x78
  u32 new_best_score;            // 0x7c
  u32 original_score;            // 0x80
  u32 reward_score;              // 0x84
  u32 time_reward_score;         // 0x88
  u32 final_reward_score;        // 0x8c
  u32 coins_remaining[2];        // 0x90
  u32 coins_collected[2];        // 0x98
  i32 new_minikits;              // 0xa0
  i32 fa4;                       // 0xa4
  i32 fa8;                       // 0xa8
  union {
    struct {
      i16 f_ac; // 0xac
      i16 f_ae; // 0xae
    };
    i16 player_models[2]; // 0xac
  };
  union {
    u8 f_b0[176]; // 0xb0
    struct {
      u8 player_active[2];  // 0xb0
      u8 f_b2;              // 0xb2
      u8 f_b3;              // 0xb3
      f32 superstory_time;  // 0xb4
      u32 superstory_score; // 0xb8
      u32 f_bc;             // 0xbc
      u8 f_c0;              // 0xc0
      u8 minikit_count;     // 0xc1
      u8 fc2;               // 0xc2
      u8 minikit_max;       // 0xc3
      u8 fc4;               // 0xc4
      u8 stage_count;       // 0xc5
      i8 current;           // 0xc6
      u8 pad_c7[0xc9 - 0xc7];
      u8 f_c9;                  // 0xc9
      u8 previous_completion;   // 0xca
      u8 previous_gold_bricks;  // 0xcb
      u8 displayed_gold_bricks; // 0xcc
      u8 completion_shown;      // 0xcd
      i8 pending_area;          // 0xce
      u8 pad_cf[0xd6 - 0xcf];
      i8 stage_types[0x28];   // 0xd6
      u8 stage_enabled[0x28]; // 0xfe
      i8 chapter;             // 0x126
      u8 pad_127[0x128 - 0x127];
      u16 f_128; // 0x128
      i16 f_12a; // 0x12a
      u8 f_12c;  // 0x12c
      u8 pad_12d[0x130 - 0x12d];
      STATUS_STAGE_s *previous2; // 0x130
      STATUS_STAGE_s *previous;  // 0x134
      u8 pad_138[0x13c - 0x138];
      STATUS_STAGE_s *next_stage; // 0x13c
    };
    struct {
      u8 pad_b0[0xbc - 0xb0];
      struct { // 0xbc
        u32 init : 1;
        u32 f1 : 1;
        u32 true_hero : 1;
        u32 next_in_chapter : 1;
        u32 minikit_gold : 1;
        u32 bonus_winner : 1;
        u32 free_play : 1;
        u32 vehicle : 1;
        u32 bonus : 1;
        u32 super_bonus : 1;
        u32 super_story : 1;
        u32 paused : 1;
        u32 f12 : 1;
      } flags; // 0xbc
      u8 pad_c0[0x128 - 0xc0];
      i16 area_id; // 0x128
      u8 pad_12a[0x12c - 0x12a];
      i8 episode_id; // 0x12c
      u8 pad_12d_[0x138 - 0x12d];
      STATUS_STAGE_s *stage; // 0x138
    };
  };
} Unk_00ad18a8_s;
// GLOBAL: LEGOBATMAN 0x00ad18a8
extern Unk_00ad18a8_s g_unk00ad18a8;

// GLOBAL: LEGOBATMAN 0x00966b48
extern f32 g_unk00966b48;

// GLOBAL: LEGOBATMAN 0x00966b4c
extern f32 g_unk00966b4c;
