#pragma once

#include "../batman/game_deb_unk_vars.h"
#include "../batman/text_unk_vars.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/numath/nuvec.h"
#include "cheat_types.h"
#include "gameliball_vars.h"
#include "unk_005cf5c0_vars.h"
#include "timer_unk.h"

struct ChainNodeB;
struct PLAYERITEMTYPE_s;
struct nuvec_s;

struct APICHARACTERMODELLIST_s {
  i16 model_id; // 0x0
  union {
    struct {
      u8 load; // 0x2
      union {
        u8 pad03; // 0x3
        u8 attr;  // 0x3
      };
    };
    i16 f_2; // 0x2
  };
};

struct APIDEBRISENTRY_s {
  i32 effect;      // 0x00
  char name[0x10]; // 0x04
};

struct APIDEBRISENTRY_s;
struct Unk43d9d0Fx;
struct Unk4cd9a0Ent;
struct APIDEBRISENTRY_s;
struct APIDEBRISSYS_s {
  i32 named_count; // 0x0
  i32 capacity;    // 0x4
  union {
    APIDEBRISENTRY_s *entries; // 0x8
    Unk43d9d0Fx *p8;           // 0x8
    Unk4cd9a0Ent *ent;         // 0x8
  };
};

typedef struct AREASAVE_s {
  union {
    struct {
      u8 done[2]; // 0x0
      u8 pad_2[0x3 - 0x2];
      u8 area_complete;          // 0x3
      u8 pad_0x4[0x2];           // 0x4
      u8 minikit_complete;       // 0x6
      u8 red_brick_complete : 1; // 0x7:0
      u8 challenge_complete : 1; // 0x7:1
      f32 time_trial_time;       // 0x8
    };
    char b[12];        // 0x0
    u8 story_complete; // 0x0
    struct {
      u8 pad_0[0x1 - 0x0];
      u8 freeplay_complete; // 0x1
      u8 complete;          // 0x2
      char done_3;          // 0x3
      u8 pad_4[0x5 - 0x4];
      u8 minikit_count; // 0x5
      u8 pad_6[0x7 - 0x6];
      u8 flags7; // 0x7
    };
  };
} AREASAVE_s;

typedef struct COINPACKET_s {
  union {
    u32 coins;   // 0x0
    i32 coins_0; // 0x0
  };
  f32 scale; // 0x4
  union {
    u16 lastcoin;  // 0x8
    i16 last_coin; // 0x8
  };
  u8 active;              // 0xa
  u8 field_0xb;           // 0xb
  f32 double_score_timer; // 0xc
} COINPACKET;

struct COLLECTID { // size 0x1c
  i16 id;          // 0x0
  u8 type;         // 0x2
  u8 area_index;   // 0x3
  union {
    u32 price;    // 0x4
    iptr price_4; // 0x4
  };
  u8 can_buy;                   // 0x8
  u8 counts_towards_completion; // 0x9
  u16 gold_bricks;              // 0xa
  union {
    char cheat_code[16]; // 0xc
    struct {
      u8 grid_reserved[8]; // 0xc
      f32 grid_x;          // 0x14
      f32 grid_y;          // 0x18
    };
  };
};

struct ChainNode {
  ChainNode *next;
};

struct FreeNode00590df0;
struct ChainNodeW;
struct GMemPool {
  i32 count; // 0x0
  union {
    FreeNode00590df0 *tail; // 0x4
    i32 peak;               // 0x4
  };
  union {
    FreeNode00590df0 *head; // 0x8
    i32 flag8;              // 0x8
  };
  union {
    struct {
      i32 bucket_count[0x8b]; // 0xc
      u8 pad238_bucket_count[0x254 - 0x238];
      char flag; // 0x254
    };
    i32 counts[0x93]; // 0xc
    struct {
      u8 padc_bucket_count[0x254 - 0xc];
      u8 enabled; // 0x254
    };
  };
  union {
    struct {
      ChainNode *bucket_258[0x8b]; // 0x258
      ChainNodeW *head_484;        // 0x484
      ChainNodeW *cur;             // 0x488
      ChainNodeW *sub;             // 0x48c
    };
    ChainNodeB *bucket[0x8b];     // 0x258
    void *lists[0x8b];            // 0x258
    void *buckets[0x238 / 4 + 1]; // 0x258
  };
  char *FUN_00589260(i32 size, i32 clear, iptr a3, i32 a4);
  char *FUN_00590df0(i32 size);
  void Reset(i32 n);
  void Link(char *arg, u32 mask, iptr val, i32 set);
  void Unlink(char *arg, i32 unused);
  i32 Overflow(char *node, i32 size);
  void Release(ChainNodeB *node, i32 size, char keep);
  // Release with a constant size, as inlined into the pool deletes.
  __forceinline void Free(void *p, i32 size) {
    if (p != 0) {
      Unlink((char *)p, size);
      i32 index = (size - 1) / 32;
      ((ChainNode *)p)->next = bucket_258[index];
      bucket_258[index] = (ChainNode *)p;
      count++;
      bucket_count[index]++;
    }
  }
  // Free() of one 0x120-byte BugPitData: bucket 8.
  __forceinline void DeleteData(void *p) {
    if (!p) {
      return;
    }
    ((GMemPool *)this)->Unlink((char *)p, 0x120);
    void **head = &lists[8];
    *(void **)p = *head;
    *head = p;
    count++;
    counts[8]++;
  }
  __forceinline void FreeRounded(void *p, i32 n) {
    if (!p) {
      return;
    }
    i32 rounded = ((((n - 1) > 0 ? n - 1 : 0) / 32) + 1) * 32;
    i32 bucket = (rounded - 1 > 0 ? rounded - 1 : 0) / 32;
    ((GMemPool *)this)->Unlink((char *)p, rounded);
    if (bucket < 0x8b) {
      *(void **)p = lists[bucket];
      lists[bucket] = p;
      count++;
      counts[bucket]++;
    } else {
      i32 r = Overflow((char *)p, rounded);
      if (r > peak) {
        peak = r;
      }
    }
  }
  // Free() of one 0x60-byte node: bucket 2.
  __forceinline void DeleteNode(void *p) {
    if (!p) {
      return;
    }
    ((GMemPool *)this)->Unlink((char *)p, 0x60);
    void **head = &lists[2];
    *(void **)p = *head;
    *head = p;
    count++;
    counts[2]++;
  }
  void Drop(char *t) {
    Unlink(t, 0x6fc0);
    i32 r = Overflow(t, 0x6fc0);
    if (r > *(i32 *)((char *)this + 4)) {
      *(i32 *)((char *)this + 4) = r;
    }
  }
  int Bit() {
    if (flag)
      return 0x10;
    return 0;
  }
  int Bit2() {
    if (flag)
      return 0x10;
    return 0;
  }
  void WalkChain();
};

struct FADETYPE {
  i32 type;
};

struct GAMEMENU_s {
  u8 pad_0x0[0x14];
  i16 menu;
  u8 pad_0x16[0xca];
};

struct GRVPickup;
struct GRVWorld;
struct GameObject_s;
struct Unk636930Item;
struct WORLDINFO_s;
struct GIZMOPICKUPTYPE_s {
  char *name;        // 0x0
  char *sfx;         // 0x4
  char *collect_sfx; // 0x8
  char code;         // 0xc
  u8 variants;       // 0xd
  u8 flags;          // 0xe
  u8 disabled;       // 0xf
  i16 model_id;      // 0x10, the first of the variants
  u16 score;         // 0x12
  f32 f14;           // 0x14
  f32 f18;           // 0x18
  f32 f1c;           // 0x1c
  f32 f20;           // 0x20
  union {
    void (*update)(void *pickup, char *context);       // 0x24
    void (*update_fn)(WORLDINFO_s *, Unk636930Item *); // 0x24
  };
  union {
    void (*collect)(void *pickup, char *context, i32 type, char *player,
                    i32 player_index); // 0x28
    void (*collect_28)(GRVWorld *world, GRVPickup *pickup, i32 a,
                       GameObject_s *object, i32 b); // 0x28
  };
  i16 debris;            // 0x2c
  i16 overlay_model_id;  // 0x2e
  i16 overlay_model_id2; // 0x30
  u8 pad_32[0x34 - 0x32];
  f32 f34; // 0x34
  f32 f38; // 0x38
};
struct GIZMOPICKUPTYPE_s;
struct GIZMOPICKUPTYPE_s;
struct GIZMOPICKUPSYS_s {
  GIZMOPICKUPTYPE_s *types; // 0x0
  u8 *coin_types;           // 0x4
  u16 count;                // 0x8
  i8 type_a;                // 0xa
  i8 type_b;                // 0xb
  i8 type_c;                // 0xc
  i8 type_d;                // 0xd
  i8 type_e;                // 0xe
  u8 pad_f[0x10 - 0xf];
};

typedef struct HINT { // size 0x1c
  union {
    struct {
      i16 id;               // 0x0
      u8 flags;             // 0x2
      i8 colour_index;      // 0x3
      u32 price;            // 0x4
      f32 display_duration; // 0x8
    };
  };
  f32 repeat_delay; // 0xc
  union {
    i32 (*update_fn)(struct HINT *); // 0x10
  };
  union {
    struct {
      u8 completed;     // 0x14
      u8 unknown_15[3]; // 0x15
    };
    u16 count; // 0x14
    struct {
      u8 pad_14[0x16 - 0x14];
      u8 completed_16; // 0x16
    };
  };
  f32 cooldown; // 0x18
} HINT;

typedef struct HINTSYS { // size 0x1c
  HINT *hints;           // 0x00
  HINT *active_hint;     // 0x04
  u8 unknownc;           // 0x08
  u8 state;              // 0x09
  u8 unknowne[2];        // 0x0a
  u32 *save_bits;        // 0x0c
  i32 save_word_count;   // 0x10
  f32 display_elapsed;   // 0x14
  f32 alpha;             // 0x18
} HINTSYS;

struct Unk5f4e00Seek;
struct PLAYERITEMTYPE_s;
struct PLAYERITEMTYPE_s;
struct PIItemId {
  u32 flags;
  u32 plug_flags;
};
struct Unk5f4e00Seek;
struct PLAYERITEMTYPE_s;
struct Unk5f3720Id {
  u32 a;
  u32 b;
};
struct Unk005f2190Info;
struct Unk5f4e00Seek;
struct PLAYERITEMTYPE_s;
struct Unk5f4e00Seek;
struct PLAYERITEMTYPE_s;
struct PLAYERITEMTYPE_s;
struct PLAYERITEMTYPE_s;
struct PLAYERITEM_s {
  union {
    NULISTLNK link; // 0x0
    u32 w0;         // 0x0
    struct {
      u8 pad_0[0x4 - 0x0];
      u32 w1; // 0x4
    };
  };
  union {
    PLAYERITEMTYPE_s *type; // 0x8
    int f8;                 // 0x8
  };
  union {
    nuvec_s pos; // 0xc
    u32 fc;      // 0xc
    struct {
      u8 pad_c[0x10 - 0xc];
      u32 f10; // 0x10
    };
    PIItemId id;      // 0xc
    Unk5f3720Id id_c; // 0xc
    struct {
      u8 pad_c_[0x14 - 0xc];
      Unk5f4e00Seek *anim; // 0x14
    };
    struct {
      u8 pad_c__[0x14 - 0xc];
      Unk005f2190Info *info; // 0x14
    };
  };
  union {
    f32 f18; // 0x18
    u32 w6;  // 0x18
  };
  f32 f1c;    // 0x1c
  f32 f20;    // 0x20
  u8 b24;     // 0x24
  u8 flags25; // 0x25
  u8 b26;     // 0x26
  u8 flags;   // 0x27
};

typedef struct PLAYERSTARTENTRY_s {
  nuvec_s *pos;
  u8 pad_0x4[0x8];
  i16 angle;
  u16 pade;
} PLAYERSTARTENTRY;

struct Unk0040c390Obj;
typedef struct SHARDSYS_s {
  i16 *list;                                              // 0x00, -1 terminated
  void (*colour)(struct Unk0040c390Obj *shard, u32 *out); // 0x04
  i32 count;                                              // 0x08
} SHARDSYS;

struct Unk5e7600Ent {
  i32 a;
  u32 mask;
};

struct Unk5e7600Obj {
  char pad0[0xc];
  i32 *flags;
};

typedef struct edanim_param_s { // size 0x2d4
  i32 instance_id;              // 0x000
  i32 effect_count;             // 0x004
  i32 sound_count;              // 0x008
  i32 control_mode;             // 0x00c
  i32 control_switch;           // 0x010
  f32 control_distance;         // 0x014
  f32 switch_delay;             // 0x018
  char effect_names[8][16];     // 0x01c
  i32 effect_ids[8];            // 0x09c
  i32 effect_intervals[8];      // 0x0bc
  i32 effect_flags[8];          // 0x0dc
  f32 effect_positions[8][3];   // 0x0fc
  i16 effect_angles[8];         // 0x15c
  i16 effect_angle_ranges[8];   // 0x16c
  f32 previous_time;            // 0x17c
  char sound_names[8][16];      // 0x180
  i32 sound_ids[8];             // 0x200
  i32 sound_flags[8];           // 0x220
  f32 sound_values[8];          // 0x240
  NUVEC sound_positions[8];     // 0x260
  iptr platform_id;             // 0x2c0
  f32 bounce_impulse;           // 0x2c4
  f32 bounce_spring;            // 0x2c8
  f32 bounce_damping;           // 0x2cc
  i8 page;                      // 0x2d0
  u8 unknown_2d1[3];            // 0x2d1
} EDANIM_PARAM;

typedef struct partdebrisentry_s { // size 0x14
  i32 id;                          // 0x00
  char name[16];                   // 0x04
} PARTDEBRISENTRY;

typedef struct partdebrissys_s { // size 0xc
  i32 named_count;               // 0x0
  i32 capacity;                  // 0x4
  PARTDEBRISENTRY *entries;      // 0x8
} PARTDEBRISSYS;

struct GIZMOPICKUPSYS_s;
struct vufnt_s;
typedef float f32;
typedef short i16;
typedef unsigned int u32;

extern EDANIM_PARAM AnimParams[64];
extern GIZMOPICKUPSYS_s *GizmoPickupSys;
// GLOBAL: LEGOBATMAN 0x00ac6f20
extern HINTSYS hintsys;
extern char *g_unk00936e6c[5];
extern f32 DAT_00850fac;
extern f32 MenuAlpha;
extern f32 STATSPOSY;
extern f32 default_path_heighttol;
extern f32 g_unk00851124;
extern f32 g_unk0095e22c;
extern f32 g_unk00a97d4c;
extern f32 memcard_deletemessage_delay;
extern f32 memcard_formatmessage_delay;
extern i16 g_unk00960a2c[];
extern i32 *IndGrassClumpsUsed;
extern i32 BonusArea;
extern i32 BonusWinFlag;
extern i32 BonusWinner;
extern i32 CHARCOUNT;
extern i32 CUTSTOPGAME;
extern i32 EPISODECOUNT;
extern i32 EdgraMaxClumps;
extern "C" i32 IgnoreWallSplines;
extern i32 LEGOCONTEXT_TECHNO;
extern i32 MenuStopDraw;
extern i32 Menu_Overwriteflag;
extern i32 NewMode;
extern i32 Paused;
extern i32 edanim_nearest_param_id;
extern i32 edgra_clumps_used;
extern i32 edgra_ind_clumps_used;
extern i32 edgra_page_on[8];
extern i32 edgra_page_used[8];
extern i32 GAMEPAD_SKIP;
extern i32 g_unk0095f834;
extern i32 g_unk00960478;
extern i32 g_unk0096049c;
extern i32 g_unk009604a4;
extern i32 LEGOCONTEXT_SPECIALMOVE2;
extern i32 g_unk00960a28;
extern i32 g_unk00962144;
extern i32 g_unk009631b8;
extern i32 g_unk00966720;
extern i32 GameMenuLevel;
extern i32 g_unk009c5a00;
extern i32 g_unk009c9f50;
extern i32 g_unk009c9f54;
extern i32 g_unk009e89a8;
extern i32 PLAYERCOUNT;
extern i32 g_unk00aca428;
extern i32 g_unk00acb110;
extern i32 g_unk00acb788;
extern i32 g_unk00ad0bf0;
extern i32 memcard_cardchanged;
extern i32 memcard_deletefailed;
extern i32 memcard_deleteneeded;
extern i32 memcard_formatfailed;
extern i32 memcard_formatme;
extern i32 memcard_formatting;
extern i32 memcard_savefailed;
extern i32 memcard_saveneeded;
extern i32 memcard_savestarted;
extern i32 netclient;
extern i32 numspherecolldata;
extern i32 numtoruscolldata;
extern i32 saveload_savepresent;
extern i32 saveload_status;
// GLOBAL: LEGOBATMAN 0x00a96384
extern struct nupad_s **Game_NuPad;
extern struct vufnt_s *QFont2D;
extern struct vufnt_s *QFont3DZ;
extern u32 g_unk00aca1f0;
extern u8 (*g_unk00ad68ec)(char *name);
extern u8 *Game_CharacterSave;
extern void *edgra_page_scene[8];

// What the game keeps of a level of the current area. Names of the form
// f_<offset> are made up.
typedef struct LEVELPROGRESS_s { // size 0x2e90
  u8 scene_progress[0x2800];     // 0x0
  union {
    u32 flags;    // 0x2800, 1 completed
    u8 flags2800; // 0x2800, bit 0 = completed
  };
  u8 pad_2804[0x2810 - 0x2804];
  f32 x;      // 0x2810
  f32 f_2814; // 0x2814
  f32 z;      // 0x2818
  u8 b281c;   // 0x281c
  u8 b281d;   // 0x281d
  u8 pad_281e[0x2824 - 0x281e];
  u32 f_2824; // 0x2824
  u8 pad_2828[0x2e7c - 0x2828];
  u32 debris_off[4]; // 0x2e7c
  u8 pad_2e8c[0x2e90 - 0x2e8c];
} LEVELPROGRESS;

typedef struct CHARCONTEXTINFO_s {
  union {
    struct {
      char *name; // 0x0
      i32 f_4;    // 0x4
    };
    u64 f_0; // 0x0
  };
  unsigned __int64 flags; // 0x8, 0x10: the context owns the animation
} CHARCONTEXTINFO;
