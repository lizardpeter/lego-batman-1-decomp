// batman/, file unknown: status screen stages (0x00481070).

#include "../gameapi/area_unk.h"
#include "../gameapi/characters_unk_vars.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gamestatus_lsw_unk_types.h"
#include "../gameapi/gamestatus_lsw_unk_vars.h"
#include "../gameapi/screen_unk_vars.h"
#include "../gameapi/gameliball.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

#include "../gameapi/characters_unk_api.h"
#include "../gameapi/gamemessages_unk_api.h"
#include "../gameapi/gamepads_unk_api.h"
#include "../gameapi/gamestatus_lsw_unk_api.h"
#include "../gameapi/gizturret_unk_api.h"
#include "../gameapi/gamemenuall_api.h"
#include "../gameapi/playeritems_unk_api.h"
#include "../gameapi/unk_0063feb0_api.h"
#include "../gameapi/unk_0065e670_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "text_unk_api.h"
#include "unk_0041d1c0_api.h"
#include "../gameapi/timer_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00478110
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

static i32 splinetype_flock_batman = LEGO_SPLINETYPE_INVALID;
static i32 splinetype_climbguide_batman = LEGO_SPLINETYPE_INVALID;
static i32 splinetype_pushobstacle_batman = LEGO_SPLINETYPE_INVALID;
static i32 splinetype_penguin_bomb = LEGO_SPLINETYPE_INVALID;

static SPLINETYPE_s splineTypes_Batman[] = {
    {"flock_batman", &splinetype_flock_batman},
    {"climb_batman", &splinetype_climbguide_batman},
    {"pushobstacle_batman", &splinetype_pushobstacle_batman},
    {"penguin_bomb", &splinetype_penguin_bomb},
    {0, 0},
};

// FUNCTION: LEGOBATMAN 0x00478140
void RegisterSplineTypes_Batman(void) {
  edSpline_RegisterSplineTypes(splineTypes_Batman);
  LEGO_SPLINETYPE_CLIMBGUIDE = splinetype_climbguide_batman;
  LEGO_SPLINETYPE_FLOCK = splinetype_flock_batman;
  LEGO_SPLINETYPE_PUSHOBSTACLE = splinetype_pushobstacle_batman;
  LEGO_SPLINETYPE_DETONATORGUIDE = splinetype_penguin_bomb;
}

// FUNCTION: LEGOBATMAN 0x00478190
void Unk_00478190(void) {}

// FUNCTION: LEGOBATMAN 0x004781a0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004781c0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00478210
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004782d0
static f32 NuCosApprox(i32 angle);

struct STATUSPACKET_s {
  u8 pad0[0x20];
  AREADATA *area; // 0x20
  u8 pad24[0x28 - 0x24];
  i32 *score;                      // 0x28
  struct STATUSMISSION_s *mission; // 0x2c
  u8 pad30[0x6c - 0x30];
  f32 f6c;          // 0x6c
  f32 elapsed_time; // 0x70
  u8 pad1[0x80 - 0x74];
  u32 original_score; // 0x80
  i32 reward_score;   // 0x84
  u8 pad88[0xa8 - 0x88];
  u32 fa8; // 0xa8
  u8 pad2[0xb2 - 0xac];
  u8 mission_state;   // 0xb2
  u8 challenge_state; // 0xb3
  u8 padb4[0xbc - 0xb4];
  u32 fbc; // 0xbc
  u8 padc0[0xc5 - 0xc0];
  u8 bc5;   // 0xc5
  char bc6; // 0xc6
  u8 padc7;
  u8 bc8; // 0xc8
  u8 bc9; // 0xc9
  u8 padca[0x128 - 0xca];
  i16 area_id; // 0x128
  u8 pad12a[0x138 - 0x12a];
  STATUS_STAGE_s *stage; // 0x138
};

struct STATUSMISSION_s {
  u8 pad0[0x10];
  u16 time; // 0x10
};

void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 delay, i32 mode);

void FUN_00650410(i32 choice);

// FUNCTION: LEGOBATMAN 0x0047e790
void FUN_0047e790(i32 unused, i32 a) { NextStatusStage((StatusPacket64 *)a); }

struct IconDrawName;
struct nuhspecial_s;
#define FUN_0073c990(e) ((i32)(e))
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

struct Unk47ea60Name {
  i16 text;
};
struct IconDrawName {
  char pad0[0x10];
  Unk47ea60Name *name; // 0x10
  char pad14[0x18 - 0x14];
  u8 type; // 0x18
  char pad19[0x50 - 0x19];
};
struct Unk47ea60Table {
  IconDrawName *items;
};

// GLOBAL: LEGOBATMAN 0x009c6210
static i32 g_unk009c6210;
// GLOBAL: LEGOBATMAN 0x009c61f8
static u32 g_unk009c61f8;
// GLOBAL: LEGOBATMAN 0x009c6214
i32 g_unk009c6214;
// GLOBAL: LEGOBATMAN 0x009c6218
i32 g_unk009c6218;
struct ItemTable;
// GLOBAL: LEGOBATMAN 0x00965a14
extern ItemTable *g_itemTable;
// GLOBAL: LEGOBATMAN 0x009363bc
extern i16 g_unk009363bc;
// GLOBAL: LEGOBATMAN 0x009363c0
extern i16 g_unk009363c0;
// GLOBAL: LEGOBATMAN 0x0093dd60
f32 g_unk0093dd60 = 0.65f;
// GLOBAL: LEGOBATMAN 0x00966b58
extern i32 g_unk00966b58;
// GLOBAL: LEGOBATMAN 0x00966b5c
extern i32 g_unk00966b5c;
// GLOBAL: LEGOBATMAN 0x00ad1a08
extern i32 g_unk00ad1a08;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;

// GLOBAL: LEGOBATMAN 0x00aca450
extern i32 g_itemMask;

// FUNCTION: LEGOBATMAN 0x0047e7a0
void FUN_0047e7a0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
  f32 previous = stage->timer;
  if (stage->state >= 0) {
    stage->timer = elapsed + stage->timer;
  }
  switch (stage->state) {
  case -1:
    return;
  case 0:
    g_unk009c6210 = 0;
    g_unk009c61f8 = packet->fa8;
    stage->duration = 0.15f;
    stage->state = 1;
    break;
  case 1:
    if (stage->timer >= stage->duration) {
      g_unk009c6210++;
      stage->timer = 0.0f;
    }
    if (g_unk009c6210 < 10) {
      break;
    }
    stage->timer = 0.0f;
    stage->duration = 3.0f;
    stage->state = 2;
    g_unk009c6210 = 0;
    do {
      if ((g_unk009c61f8 & (1 << g_unk009c6210)) == 0 &&
          (((u32)g_itemMask) & (1 << g_unk009c6210)) != 0) {
        stage->timer = 0.0f;
        PlaySfx("LegoClicks", 0);
        g_unk009c6214 = 0;
        break;
      }
      g_unk009c6210++;
    } while (g_unk009c6210 < 10);
    if (g_unk009c6210 == 10) {
      stage->duration = 1.0f;
      stage->state = 3;
      stage->timer = 0.0f;
    }
    break;
  case 2:
    if (previous < 2.5f && stage->timer >= 2.5f) {
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
    } else if (stage->timer > stage->duration) {
      g_unk009c61f8 |= 1 << g_unk009c6210;
      for (g_unk009c6210++; g_unk009c6210 < 10; g_unk009c6210++) {
        if ((g_unk009c61f8 & (1 << g_unk009c6210)) == 0 &&
            (((u32)g_itemMask) & (1 << g_unk009c6210)) != 0) {
          stage->timer = 0.0f;
          PlaySfx("LegoClicks", 0);
          g_unk009c6214 = 0;
          break;
        }
      }
    }
    if (g_unk009c6210 == 10) {
      stage->duration = 1.0f;
      stage->state = 3;
      stage->timer = 0.0f;
    }
    break;
  case 3:
    if (stage->timer > stage->duration) {
      NextStatusStage((StatusPacket64 *)packet);
    }
    break;
  }
}

// GLOBAL: LEGOBATMAN 0x00ad1260
extern i16 g_unk00ad1260[];

// FUNCTION: LEGOBATMAN 0x0047f700
void FUN_0047f700(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
  if (stage->state <= 0) {
    stage->state = 1;
  }
  while (g_unk00ad1260[stage->state - 1] != -1) {
    AddToCollection(g_unk00ad1260[stage->state - 1]);
    stage->state++;
  }
  NextStatusStage((StatusPacket64 *)packet);
}

// FUNCTION: LEGOBATMAN 0x0047f770
void FUN_0047f770(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 dt) {
  switch (stage->state) {
  case -1:
    break;
  case 0:
    stage->duration = 1.0f;
    stage->timer += dt;
    if (stage->timer >= stage->duration) {
      stage->state = 1;
      if (g_unk00ad1260[0] == -1) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
        NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
        NextStatusStage((StatusPacket64 *)packet);
      } else {
        stage->timer = 0.0f;
        stage->duration = 3.0f;
      }
    }
    break;
  case 100:
    stage->state = 101;
    stage->timer = 0.0f;
    stage->duration = 1.0f;
    break;
  case 101:
    stage->timer += dt;
    if (stage->timer >= stage->duration) {
      NextStatusStage((StatusPacket64 *)packet);
    }
    break;
  default:
    stage->timer += dt;
    if (stage->timer >= stage->duration) {
      AddToCollection(g_unk00ad1260[stage->state - 1]);
      PlaySfx("LegoClicks", 0);
      stage->state++;
      stage->timer = 0.0f;
      stage->duration = 3.0f;
      if (g_unk00ad1260[stage->state - 1] == -1) {
        stage->state = 100;
      }
    }
    break;
  }
}

// Guess: retail reads a named constant somewhere in 0x0047ea60 and in
// 0x00480420. Other 1.0f sites in them match as well; with literals only,
// they do not.
static const f32 kPanelZ = 1.0f;

// FUNCTION: LEGOBATMAN 0x0047ea60
void FUN_0047ea60(STATUS_STAGE_s *stage, i32 unused, i32 draw) {
  f32 x;
  f32 y;
  f32 alpha;
  f32 radius;
  f64 turn;
  i32 i;

  if (!draw) {
    return;
  }
  switch (stage->state) {
  case -1:
  case 0:
    return;
  case 1:
    for (i = 0; i <= g_unk009c6210; i++) {
      i32 found = (1 << i) & g_unk009c61f8;
      i32 id;
      if (found) {
        if (((Unk47ea60Table *)g_itemTable)->items[i].type == 0x62) {
          id = g_unk009363bc;
        } else {
          id = g_unk009363c0;
        }
      } else {
        id = -1;
      }
      if (i == g_unk009c6210) {
        alpha = stage->timer / stage->duration;
        radius =
            (1.0 -
             (NuSinApprox(0x4000 - (i32)((f32)(stage->timer / stage->duration) *
                                         -32768.0)) +
              1.0) *
                 0.5) *
            g_unk0093dd60;
        turn = i / 10.0;
        x = NuSinApprox((i32)(turn * 65536.0)) * radius;
        y = NuSinApprox(0x4000 - (i32)(turn * -65536.0)) * radius;
        FUN_0061f8f0(id, found ? &((Unk47ea60Table *)g_itemTable)->items[i] : 0,
                     x, y, 0.0f, alpha * 0.2f, 0x86, alpha, alpha, 1, 0);
      } else {
        turn = i / 10.0;
        x = NuSinApprox((i32)(turn * 65536.0)) * g_unk0093dd60;
        y = NuSinApprox(0x4000 - (i32)(turn * -65536.0)) * g_unk0093dd60;
        FUN_0061f8f0(id, found ? &((Unk47ea60Table *)g_itemTable)->items[i] : 0,
                     x, y, 0.0f, 0.2f, 0x86, 1.0f, 1.0f, 1, 0);
      }
    }
    break;
  case 2: {
    radius = g_unk0093dd60;
    for (i = 0; i < 10; i++) {
      i32 found = (1 << i) & g_unk009c61f8;
      i32 id;
      if (found) {
        if (((Unk47ea60Table *)g_itemTable)->items[i].type == 0x62) {
          id = g_unk009363bc;
        } else {
          id = g_unk009363c0;
        }
      } else {
        id = -1;
      }
      turn = i / 10.0;
      x = NuSinApprox((i32)(turn * 65536.0)) * radius;
      y = NuSinApprox(0x4000 - (i32)(turn * -65536.0)) * radius;
      if (i != g_unk009c6210 || stage->timer < 2.5f) {
        FUN_0061f8f0(id, found ? &((Unk47ea60Table *)g_itemTable)->items[i] : 0,
                     x, y, 0.0f, 0.2f, 0x86, 1.0f, 1.0f, 1, 0);
      }
    }
    i32 id;
    IconDrawName *item = &((Unk47ea60Table *)g_itemTable)->items[g_unk009c6210];
    if (((Unk47ea60Table *)g_itemTable)->items[g_unk009c6210].type == 0x62) {
      id = g_unk009363bc;
    } else {
      id = g_unk009363c0;
    }
    if (stage->timer < 1.0f) {
      f32 scale;
      scale = alpha = stage->timer;
      alpha = NuSinApprox((i32)(alpha * 16384.0 + 32768.0) + 0x4000) + 1.0;
      FUN_0061f8f0(id, item, 0.0f, 0.0f, 0.0f, scale * 0.2f, 0x86, alpha, alpha,
                   1, 0);
      SmartTextEx(TTab[((Unk47ea60Table *)g_itemTable)
                           ->items[g_unk009c6210]
                           .name->text],
                  0.0f, -0.25f, kPanelZ, 0.5f, 0.5f, 0.5f, 0, g_unk00966b58,
                  g_unk00966b5c, g_unk00ad1a08, 1.7f, 1, 0, 0,
                  (u16)(alpha * 128.0));
    } else if (stage->timer < 2.0f) {
      FUN_0061f8f0(id, item, 0.0f, 0.0f, 0.0f, 0.2f, 0x86, 1.0f, 1.0f, 1, 0);
      SmartTextEx(TTab[((Unk47ea60Table *)g_itemTable)
                           ->items[g_unk009c6210]
                           .name->text],
                  0.0f, -0.25f, kPanelZ, 0.5f, 0.5f, 0.5f, 0, g_unk00966b58,
                  g_unk00966b5c, g_unk00ad1a08, 1.7f, 1, 0, 0, 0x80);
    } else if (stage->timer < 2.5f) {
      f32 time = stage->timer - 2.0;
      f32 slide = time * 2.0;
      radius = (NuSinApprox((i32)(slide * 16384.0 + 32768.0) + 0x4000) + 1.0) *
               g_unk0093dd60;
      FUN_0061f8f0(
          id, item,
          NuSinApprox((i32)((g_unk009c6210 / 10.0) * 65536.0)) * radius,
          NuSinApprox(0x4000 - (i32)((g_unk009c6210 / 10.0) * -65536.0)) *
              radius,
          0.0f, 0.2f, 0x86, 1.0f, 1.0f, 1, 0);
      time = time / 0.375;
      if (time < 0.0f) {
        time = 0.0f;
      } else if (time > 1.0f) {
        time = 1.0f;
      }
      time =
          NuSinApprox((i32)((1.0f - time) * 16384.0 + 32768.0) + 0x4000) + 1.0;
      SmartTextEx(TTab[((Unk47ea60Table *)g_itemTable)
                           ->items[g_unk009c6210]
                           .name->text],
                  0.0f, -0.25f, kPanelZ, 0.5f, 0.5f, 0.5f, 0, g_unk00966b58,
                  g_unk00966b5c, g_unk00ad1a08, 1.7f, 1, 0, 0,
                  (u16)(time * 128.0));
      if (!g_unk009c6218) {
        PlaySfx("Char_Icon_Slide", 0);
        g_unk009c6218 = 1;
      }
    } else {
      x = NuSinApprox((i32)((g_unk009c6210 / 10.0) * 65536.0)) * g_unk0093dd60;
      y = NuSinApprox(0x4000 - (i32)((g_unk009c6210 / 10.0) * -65536.0)) *
          g_unk0093dd60;
      f32 scale = stage->timer - 2.5;
      scale *= 2.0f;
      scale = 1.0 - NuSinApprox((i32)(scale * 16384.0 + 49152.0) + 0x4000);
      scale = scale * 0.1f + 0.2f;
      if (!g_unk009c6214) {
        PlaySfx("Char_Icon_App", 0);
        g_unk009c6214 = 1;
      }
      FUN_0061f8f0(id, &((Unk47ea60Table *)g_itemTable)->items[g_unk009c6210],
                   x, y, 0.0f, scale, 0x86, 1.0f, 1.0f, 1, 0);
    }
    break;
  }
  case 3:
    for (i = 0; i < 10; i++) {
      i32 found = (1 << i) & g_unk009c61f8;
      i32 id;
      if (found) {
        if (((Unk47ea60Table *)g_itemTable)->items[i].type == 0x62) {
          id = g_unk009363bc;
        } else {
          id = g_unk009363c0;
        }
      } else {
        id = -1;
      }
      alpha = 1.0f - stage->timer / stage->duration;
      turn = i / 10.0;
      x = NuSinApprox((i32)(turn * 65536.0)) * g_unk0093dd60;
      y = NuSinApprox(0x4000 - (i32)(turn * -65536.0)) * g_unk0093dd60;
      FUN_0061f8f0(id, found ? &((Unk47ea60Table *)g_itemTable)->items[i] : 0,
                   x, y, 0.0f, 0.2f, 0x86, alpha, alpha, 1, 0);
    }
    break;
  }
}

struct COLLECTION_s {
  struct COLLECTID *list; // 0x00
  u16 count_x;            // 0x04
  u16 count_y;            // 0x06
  u8 pad8[0x10 - 0x8];
  f32 unknown_10; // 0x10
  f32 unknown_14; // 0x14
};
struct CollectEntry_s;
struct Unk00640b80Collection;
struct APICHARACTERMODELLIST_s;
struct TextFontView;
struct TextResetView;
struct Unk4a6580Cdata {
  u32 f0;
  u8 pad4[0x48 - 0x4];
};

void Collection_Draw(Unk00640b80Collection *collection, f32 x, f32 y, f32 scale,
                     APICHARACTERMODELLIST_s *models, f32 alpha,
                     i32 hide_selected);
void Collection_GetPos(COLLECTION_s *collection, i32 id, float *x, float *y);
i32 Text_SelectFont(TextFontView *t);
void TextResetState_0059ef00(TextResetView *view);

// GLOBAL: LEGOBATMAN 0x009c58b8
COLLECTION_s g_unk009c58b8;
// GLOBAL: LEGOBATMAN 0x00965968
extern f32 g_unk00965968;
// GLOBAL: LEGOBATMAN 0x00943810
extern f32 MissionPlayerIconSize;
struct OPTIONSSAVE_s;
// GLOBAL: LEGOBATMAN 0x00ab0578
extern OPTIONSSAVE_s *Game_OptionsSave;
// GLOBAL: LEGOBATMAN 0x00960894
extern struct WORLDINFO_s *WORLD;
struct CHARACTERDATA_s;

// FUNCTION: LEGOBATMAN 0x0047f9b0
void FUN_0047f9b0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw) {
  COLLECTION_s *collection = (packet->fbc & 0x80)
                                 ? VehicleArea_GetCollection(packet->area)
                                 : &g_unk009c58b8;
  if (!draw)
    return;
  switch (stage->state) {
  case -1:
    break;
  case 0: {
    f32 start = -((1.0f - NuFabs(g_unk00965968)) + 1.0f);
    f32 pos = (g_unk00965968 - start) *
                  NuSinApprox(FUN_0073c990(
                      NuFdiv(stage->timer, stage->duration) * 16384.0)) +
              start;
    Collection_Draw((Unk00640b80Collection *)collection, 0.0f, pos,
                    collection->unknown_10, 0, 1.0f, 0);
    break;
  }
  case 100:
  case 101: {
    f32 fade;
    if (stage->state <= 100)
      fade = 1.0f;
    else
      fade = 1.0f - NuFdiv(stage->timer, stage->duration);
    Collection_Draw((Unk00640b80Collection *)collection, 0.0f, g_unk00965968,
                    collection->unknown_10, 0, fade, 0);
    break;
  }
  default: {
    i32 id = g_unk00ad1260[stage->state - 1];
    if (id == -1)
      break;
    Collection_Draw((Unk00640b80Collection *)collection, 0.0f, g_unk00965968,
                    collection->unknown_10, 0, 1.0f, 0);
    f32 x = 0.0f;
    f32 y = 0.5f;
    f32 size = 0.4f;
    f32 alpha;
    f32 fade;
    f32 px;
    f32 py;
    f32 t;
    if (stage->timer < 0.5f) {
      if (stage->timer > 0.25f && g_unk009c6214 == 0) {
        PlaySfx("Char_Icon_App", 0);
        g_unk009c6214 = 1;
      }
      px = 0.0f;
      t = stage->timer * 2.0f;
      alpha = t;
      fade = NuSinApprox(FUN_0073c990(t * 16384.0));
    } else if (stage->timer < 2.0f) {
      fade = 1.0f;
      alpha = 1.0f;
      g_unk009c6214 = 0;
      g_unk009c6218 = 0;
    } else {
      t = (f32)(stage->timer - 2.0);
      alpha = 1.0f;
      fade = 1.0f - NuSinApprox(FUN_0073c990(t * 16384.0));
      if (g_unk009c6218 == 0) {
        PlaySfx("Char_Icon_Slide", 0);
        g_unk009c6218 = 1;
      }
      t = (f32)(1.0 -
                (NuSinApprox(0x4000 - FUN_0073c990(t * -32768.0)) + 1.0f) *
                    0.5);
      if (InCollectList_Index(id, (CollectEntry_s *)collection->list,
                              collection->count_y) != -1) {
        Collection_GetPos(collection, id, &px, &py);
        f32 target = collection->unknown_10 * MissionPlayerIconSize;
        if (((u8 *)Game_OptionsSave) != 0 && ((u8 *)Game_OptionsSave)[0xc] != 0)
          target = (f32)(target * 0.875);
        x = x + (px - x) * t;
        y = y + (py - y) * t;
        size = size + (target - size) * t;
      }
    }
    FUN_0061f8f0(id, 0, x, y, 0.0f, size, 0x86, alpha, alpha, 1, 0);
    Text_SelectFont((TextFontView *)WORLD);
    SmartTextEx(TTab[((Unk4a6580Cdata *)CDataList)[id].f0], 0.0f, 0.06f, 1.0f,
                0.5f, 0.5f, 0.5f, 0, g_unk00966b58, g_unk00966b5c,
                g_unk00ad1a08, 1.7f, 1, 0, 0, FUN_0073c990(fade * 128.0));
    TextResetState_0059ef00((TextResetView *)WORLD);
    break;
  }
  }
}

// GLOBAL: LEGOBATMAN 0x009c61fc
static u16 g_unk009c61fc;
// GLOBAL: LEGOBATMAN 0x009cca78
extern f32 CoinTotalScale;

// FUNCTION: LEGOBATMAN 0x0047ff80
void FUN_0047ff80(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
  if (stage->type == 0x1a && packet->challenge_state == 2) {
    *packet->score = packet->reward_score;
  }
  if (stage->type == 0x17 && packet->mission_state == 2) {
    *packet->score = packet->reward_score;
  }
  NextStatusStage((StatusPacket64 *)packet);
}

// FUNCTION: LEGOBATMAN 0x0047ffe0
void FUN_0047ffe0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
  switch (stage->state) {
  case 0:
    stage->state = 1;
    stage->timer = 0.0f;
    g_unk009c61fc = 0;
    stage->duration = 4.5f;
    break;
  case 1: {
    SetDrawGoldBrick((char *)packet, 1);
    f32 previous = stage->timer;
    stage->timer += elapsed;
    if (stage->timer < 0.5f) {
      g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    } else if (stage->timer < 1.0f) {
      g_unk009c61fc = 0;
    } else if (stage->timer < 1.5f) {
      g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    } else if (stage->timer > stage->duration - 0.5) {
      g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    } else {
      g_unk009c61fc = 0;
    }
    if (stage->timer >= stage->duration) {
      if (packet->stage->type == 0x1a && packet->challenge_state == 2) {
        *packet->score = packet->reward_score;
      }
      if (packet->stage->type == 0x17 && packet->mission_state == 2) {
        *packet->score = packet->reward_score;
      }
      NextStatusStage((StatusPacket64 *)packet);
      return;
    }
    if (previous < 0.5f && stage->timer >= 0.5f) {
      if (packet->stage->type == 0x17 && packet->mission_state == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else if (packet->stage->type == 0x1a && packet->challenge_state == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      return;
    }
    if (previous < 1.5f && stage->timer >= 1.5f) {
      if (packet->stage->type == 0x17 && packet->mission_state == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else if (packet->stage->type == 0x1a && packet->challenge_state == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      return;
    }
    if ((packet->stage->type == 0x1a && packet->challenge_state == 2) ||
        (stage->type == 0x17 && packet->mission_state == 2)) {
      f32 reward_end = stage->duration - 0.75;
      if (previous < reward_end && stage->timer >= reward_end) {
        CoinTotalScale = 1.5f;
        NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
        PlaySfx("Shop_BuyCheat", 0);
      } else if (stage->timer >= 0.75f && stage->timer < reward_end) {
        PlaySfx("PickupCoin", 0);
      }
    }
    break;
  }
  }
}

// GLOBAL: LEGOBATMAN 0x009cd74c
extern i16 g_unk009cd74c;
// GLOBAL: LEGOBATMAN 0x009cd750
extern i16 g_unk009cd750;
// GLOBAL: LEGOBATMAN 0x009cda78
i16 g_unk009cda78;
// GLOBAL: LEGOBATMAN 0x009cda7c
i16 g_unk009cda7c;
// GLOBAL: LEGOBATMAN 0x009cd898
extern i16 g_unk009cd898;
// GLOBAL: LEGOBATMAN 0x009cd6f4
extern i16 g_unk009cd6f4;
// GLOBAL: LEGOBATMAN 0x009cd70c
extern i16 g_unk009cd70c;
// GLOBAL: LEGOBATMAN 0x0093dc50
f32 g_unk0093dc50 = 1.0f;
// GLOBAL: LEGOBATMAN 0x0093dd50
nuvec_s g_unk0093dd50 = {0.0f, -0.017f, 0.1f};
// GLOBAL: LEGOBATMAN 0x00966b50
extern f32 g_unk00966b50;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 STATSPOSY;
// GLOBAL: LEGOBATMAN 0x0094380c
extern f32 g_unk0094380c;

extern AREADATA *ADataList;
void FUN_0064c5d0(void *text, u16 angle, f32 x, f32 y, f32 scale, u32 colour,
                  i32 mode);
void IncreaseScore(u32 *total, unsigned __int64 amount, i32 apply_multiplier);
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes,
                   i32 show_centiseconds, char *text);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);

#define STATUS_RGBA(r, g, b, a)                                                \
  (((((((b) & 0xff) | ((a) << 8)) << 8) | ((g) & 0xff)) << 8) | ((r) & 0xff))

// FUNCTION: LEGOBATMAN 0x00480420
void FUN_00480420(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
  char text[256];
  if (current == 0) {
    return;
  }
  if (stage->state > 0) {
    f32 alpha1;
    f32 scale1;
    f32 alpha2;
    f32 scale2;
    u16 angle1;
    u16 angle2;
    if (stage->timer < 0.5f) {
      scale1 = alpha1 = stage->timer / 0.5f;
      angle1 = g_unk009c61fc;
      angle2 = 0;
      alpha2 = 0.0f;
      scale2 = 0.0f;
    } else if (stage->timer < 1.0f) {
      angle1 = 0;
      angle2 = 0;
      alpha1 = 1.0f;
      scale1 = 1.0f;
      alpha2 = 0.0f;
      scale2 = 0.0f;
    } else if (stage->timer < 1.5f) {
      alpha1 = 1.0f;
      angle1 = 0;
      scale1 = 1.0f;
      angle2 = (u16)-g_unk009c61fc;
      scale2 = alpha2 = (stage->timer - 1.0) / 0.5f;
    } else if (stage->timer > stage->duration - 0.5) {
      alpha2 = stage->duration - stage->timer;
      angle1 = g_unk009c61fc;
      angle2 = (u16)-g_unk009c61fc;
      alpha2 = alpha2 / 0.5f;
      scale2 = alpha2;
      alpha1 = alpha2;
      scale1 = alpha2;
    } else {
      angle2 = 0;
      angle1 = 0;
      alpha2 = 1.0f;
      scale2 = 1.0f;
      alpha1 = 1.0f;
      scale1 = 1.0f;
    }
    if (alpha1 > 0.0f) {
      i32 a1 = alpha1 * 255.0;
      i32 a2 = alpha2 * 255.0;
      if (stage->type == 0xd) {
        FUN_0064c5d0(
            TTab[g_unk009cd74c], angle1, 0.0f, scale1 * g_unk00966b50, scale1,
            STATUS_RGBA(g_unk00966b58, g_unk00966b5c, g_unk00ad1a08, a1), 0);
        FUN_0064c5d0(
            TTab[g_unk009cd750], angle2, 0.0f, -g_unk00966b50 * scale2, scale2,
            STATUS_RGBA(g_unk00966b58, g_unk00966b5c, g_unk00ad1a08, a2), 0);
      } else if (stage->type == 8) {
        FUN_0064c5d0(
            TTab[g_unk009cda78], angle1, 0.0f, scale1 * g_unk00966b50, scale1,
            STATUS_RGBA(g_unk00966b58, g_unk00966b5c, g_unk00ad1a08, a1), 0);
        FUN_0064c5d0(
            TTab[g_unk009cda7c], angle2, 0.0f, -g_unk00966b50 * scale2, scale2,
            STATUS_RGBA(g_unk00966b58, g_unk00966b5c, g_unk00ad1a08, a2), 0);
      } else if (stage->type == 0x17) {
        i32 red;
        i32 green;
        i32 blue;
        if (packet->mission_state == 2) {
          red = green = blue = 0xff;
        } else {
          red = g_unk00966b58;
          green = g_unk00966b5c;
          blue = g_unk00ad1a08;
        }
        FUN_0064c5d0(TTab[g_unk009cd898], angle2, 0.0f, scale2 * g_unk00966b50,
                     scale2, STATUS_RGBA(red, green, blue, a2), 0);
      } else if (stage->type == 0x1a) {
        i32 red;
        i32 green;
        i32 blue;
        i32 id;
        if (packet->challenge_state == 2) {
          id = g_unk009cd6f4;
          red = green = blue = 0xff;
        } else {
          red = g_unk00966b58;
          green = g_unk00966b5c;
          blue = g_unk00ad1a08;
          id = g_unk009cd70c;
        }
        FUN_0064c5d0(TTab[id], angle2, 0.0f, 0.0f, g_unk0093dc50,
                     STATUS_RGBA(red, green, blue, a2), 0);
      }
    }
  }
  if (stage->type == 0x17 || stage->type == 0x1a) {
    if ((stage->type == 0x1a && packet->challenge_state == 2) ||
        (stage->type == 0x17 && packet->mission_state == 2)) {
      f32 progress;
      f32 slide;
      f32 coin_slide;
      u32 score;
      f32 time;
      if (stage->timer < 0.75f) {
        slide = stage->timer / 0.7f;
        progress = 0.0f;
      } else {
        time = stage->duration - 0.75;
        if (stage->timer < time) {
          slide = 1.0f;
          progress = (stage->timer - 0.75f) / (time - 0.75f);
        } else {
          slide = 1.0f - (stage->timer - time) / 0.75f;
          progress = 1.0f;
        }
      }
      coin_slide = slide;
      if (stage->timer >= 0.75f) {
        coin_slide = 1.0f;
      }
      score = packet->original_score;
      IncreaseScore(&score,
                    (i64)((u32)(packet->reward_score - packet->original_score) *
                          progress),
                    0);
      CoinTotal_Draw(score,
                     (STATSPOSY - g_unk0094380c) *
                             NuSinApprox((i32)(coin_slide * 16384.0)) +
                         g_unk0094380c,
                     CoinTotalScale, 1, 1.0f, g_unk00966b58, g_unk00966b5c,
                     g_unk00ad1a08);
      if (stage->type == 0x1a) {
        time = packet->mission->time - packet->elapsed_time;
        if (time < 0.0f) {
          time = 0.0f;
        }
        Text_MakeTime((1.0f - progress) * time, 0, 1, 1, text);
        Text3D(text, 0.0f,
               -((STATSPOSY - g_unk0094380c) *
                     NuSinApprox((i32)(slide * 16384.0)) +
                 g_unk0094380c),
               kPanelZ, 0.6f, 0.6f, 0.6f, 0, g_unk00966b58, g_unk00966b5c,
               g_unk00ad1a08);
      }
      if (stage->type == 0x17) {
        time = ADataList[packet->area_id].challenge_trial_time -
               packet->elapsed_time;
        if (time < 0.0f) {
          time = 0.0f;
        }
        Text_MakeTime((1.0f - progress) * time, 0, 1, 1, text);
        Text3D(text, 0.0f,
               -((STATSPOSY - g_unk0094380c) *
                     NuSinApprox((i32)(slide * 16384.0)) +
                 g_unk0094380c),
               kPanelZ, 0.6f, 0.6f, 0.6f, 0, g_unk00966b58, g_unk00966b5c,
               g_unk00ad1a08);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00480db0
void Unk_00480db0(void *stage, STATUSPACKET_s *packet) {
  NextStatusStage((StatusPacket64 *)packet);
}

// GLOBAL: LEGOBATMAN 0x00ad1270
extern i32 g_unk00ad1270;

// FUNCTION: LEGOBATMAN 0x00480dc0
void FUN_00480dc0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
  switch (stage->state) {
  case 0:
    stage->timer = 0.0f;
    stage->state = 1;
    stage->duration = packet->bc9 != 0 ? 4.0f : 0.5f;
    g_unk00ad1270 = 1;
    break;
  case 1: {
    f32 previous = stage->timer;
    f32 now = stage->timer + elapsed;
    stage->timer = now;
    if (stage->duration <= now) {
      NextStatusStage((StatusPacket64 *)packet);
    } else if (packet->bc9 != 0 && previous < 0.5f && now >= 0.5f) {
      GameAudio_PlaySfx(0x3e, 0, 0, 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
    }
    break;
  }
  }
}

// FUNCTION: LEGOBATMAN 0x00480f10
void FUN_00480f10(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
  if (current == 0) {
    return;
  }
  if (stage->state > 0 && packet->bc9 != 0) {
    f32 alpha;
    if (stage->timer < 0.5f) {
      alpha = (f64)stage->timer * 2.0;
    } else if (stage->timer < 3.5) {
      alpha = 1.0f;
    } else {
      alpha = 1.0 - ((f64)stage->timer - 3.5) * 2.0;
    }
    if (alpha > 0.0f) {
      i32 opacity = (i32)((f64)alpha * 128.0);
      SmartTextEx(TTab[g_unk009cd74c], 0.0f, 0.5f, 1.0f, g_unk0093dc50,
                  g_unk0093dc50, g_unk0093dc50, 0, g_unk00966b58, g_unk00966b5c,
                  g_unk00ad1a08, 1.7f, 1, 0, 0, opacity);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00481060
void Unk_00481060(void) {}

// FUNCTION: LEGOBATMAN 0x00481070
void BonusTime_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 dt) {
  f32 prev;
  f32 now;
  switch (stage->state) {
  case 0:
    stage->state = 1;
    stage->timer = 0.0f;
    stage->duration = 4.0f;
    break;
  case 1:
    SetDrawGoldBrick((char *)packet, packet->bc6);
    prev = stage->timer;
    now = stage->timer + dt;
    stage->timer = now;
    if (stage->duration <= now) {
      NextStatusStage((StatusPacket64 *)packet);
      return;
    }
    if (prev < 0.5f && now >= 0.5f) {
      if (packet->f6c != 0.0f)
        PlaySfx("StatusAward", 0);
      else
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
    }
    break;
  }
}

struct GIZFLOW_s;
struct FLOWBOX_s;
struct GIZAIMESSAGESYS_s;

struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value; // 0x28
};

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;

void FUN_006506c0(STATUS_STAGE_s *entry, u32 *src);
extern STATUS_STAGE_s dat_0093d7b0[];
char dat_009c621c[16];

struct Unk4818e0Player {
  char pad0[0xb2];
  char b2;
  char b3;
  char pad4[0x8];
  u32 flags;
  char pad_c0[8];
  char c8;
};
i32 MenuAutosaveBusyCheck(void);

struct StatusPacket64;
void FUN_0064fa60(StatusPacket64 *packet, f32 position, i32 alpha);

static __forceinline f32 getFinishedStatusAlpha(STATUSPACKET_s *packet) {
  if (packet->stage->type == 12 || packet->stage->type == 11 ||
      packet->stage->type == 10)
    return 0.0f;
  if (packet->stage == 0)
    return 0.0f;
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x004811a0
void FUN_004811a0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
  f32 alpha;
  if (current != 0) {
    if (stage->state > 0) {
      f32 time = 0.0f;
      if (stage->timer < 0.5f) {
        alpha = (f64)stage->timer + (f64)stage->timer;
      } else {
        alpha = 1.0f;
        if (stage->timer < 3.0f) {
          time = 0.0f;
        } else {
          time = (f64)stage->timer - 3.0;
        }
      }
      {
        i32 opacity = (i32)((f64)alpha * 128.0);
        i32 angle = (i32)((f64)time * -32768.0);
        f32 position = 1.0 - ((f64)NuSinApprox(0x4000 - angle) + 1.0) * 0.5;
        FUN_0064fa60((StatusPacket64 *)packet, position, opacity);
      }
    }
  } else if (stage->shown != 0) {
    alpha = getFinishedStatusAlpha(packet);
    i32 opacity = (i32)((f64)alpha * 128.0);
    FUN_0064fa60((StatusPacket64 *)packet, 1.0f, opacity);
  }
}

// FUNCTION: LEGOBATMAN 0x004812f0
void Unk_004812f0(void) {}

struct GAMEMESSAGE_s;

void FUN_004de370(f32 y, i32 active0, i32 active1, f32 alpha, i32 *scores);
extern "C" int sprintf(char *buf, const char *fmt, ...);

// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x00ab0878
i32 g_unk00ab0878[1];
// GLOBAL: LEGOBATMAN 0x00ad12a4
extern f32 g_unk00ad12a4;
// GLOBAL: LEGOBATMAN 0x009cd788
extern i16 g_unk009cd788;

// FUNCTION: LEGOBATMAN 0x00481300
void BonusWin_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet,
                     f32 elapsed) {
  switch (stage->state) {
  case 0:
    stage->state = 1;
    stage->timer = 0.0f;
    stage->duration = 4.0f;
    break;
  case 1: {
    f32 previous = stage->timer;
    f32 accumulated = stage->timer + elapsed;
    stage->timer = accumulated;
    if (stage->duration <= accumulated) {
      NextStatusStage((StatusPacket64 *)packet);
    } else if (previous < 2.0f && accumulated >= 2.0f) {
      ADDGAMEMSG message = AddGameMsg_Default;
      char text[256];
      nuvec_s position;
      PlaySfx("TrueJedi_100pc", 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      g_unk00ab0878[(packet->fbc >> 5) & 1]++;
      sprintf(text, "%i", g_unk00ab0878[(packet->fbc >> 5) & 1]);
      if ((packet->fbc & 0x20) == 0) {
        position.x = -0.015f;
        message.b4f = 8;
      } else {
        position.x = 0.015f;
        message.b4f = 2;
      }
      position.y = STATSPOSY;
      position.z = 1.0f;
      message.text = text;
      message.position = &position;
      message.target_position = &position;
      message.scale = 0.7f;
      message.target_scale = 2.1f;
      message.flags = 0x4028;
      message.duration = 1.0f;
      AddGameMsg(&message);
    } else if (accumulated < 2.0f && (f64)NuFmod(previous, 0.2f) < (f64)0.1f &&
               (f64)NuFmod(stage->timer, 0.2f) >= (f64)0.1f) {
      PlaySfx("PickupHeart", 0);
    }
    break;
  }
  }
}

static inline f32 StatusFinishedAlpha(STATUSPACKET_s *packet) {
  if (packet->stage->type == 12 || packet->stage->type == 11 ||
      packet->stage->type == 10 || packet->stage == 0) {
    return 0.0f;
  }
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00481630
void BonusWin_Draw(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
  if (current != 0) {
    if (stage->state == 0) {
      g_unk00ad12a4 = 0.0f;
      return;
    }
    if (stage->timer >= 0.5f) {
      g_unk00ad12a4 = 1.0f;
    } else {
      g_unk00ad12a4 = (f64)stage->timer + (f64)stage->timer;
    }
    if (stage->timer < 2.0f && (f64)NuFmod(stage->timer, 0.2f) >= (f64)0.1f) {
      i32 second = (packet->fbc >> 5) & 1;
      f32 winner_x = second == 0 ? -0.675f : 0.675f;
      i32 opacity = (i32)((f64)g_unk00ad12a4 * 128.0);
      SmartTextEx(TTab[g_unk009cd788], winner_x, STATSPOSY, 1.0f, 0.7f, 0.7f,
                  0.7f, second != 0 ? 8 : 2, 0, 255, 0, 0.35f, 1, 0, 0,
                  opacity);
    }
    FUN_004de370(STATSPOSY, g_unk00ad18a8.f_b0[0], g_unk00ad18a8.f_b0[1],
                 g_unk00ad12a4, g_unk00ab0878);
  } else if (stage->shown != 0) {
    f32 alpha = StatusFinishedAlpha(packet);
    if (packet->stage->type != 0x19) {
      FUN_004de370(STATSPOSY, g_unk00ad18a8.f_b0[0], g_unk00ad18a8.f_b0[1],
                   alpha, g_unk00ab0878);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00481860
void FUN_00481860(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
  if (stage->state >= 0) {
    stage->timer = (f64)elapsed + (f64)stage->timer;
  }
  if (stage->timer >= stage->duration) {
    NextStatusStage((StatusPacket64 *)packet);
    if (packet->bc6 < packet->bc5 - 1) {
      stage->duration = 0.1f;
    } else {
      FUN_00650410(packet->bc8);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004818e0
void FUN_004818e0(STATUS_STAGE_s *s, Unk4818e0Player *p, f32 dt) {
  f32 x;
  switch (s->state) {
  case 0:
    s->state = 1;
    s->timer = 0.0f;
    s->duration = 0.5f;
    return;
  case 1:
    x = dt + s->timer;
    s->timer = x;
    if (s->duration < x) {
      if (MenuAutosaveBusyCheck() == 0) {
        s->state = 2;
        Text_FillInExtendedSaveInfo();
        if (TriggerAutoSave() == 0) {
          s->state = 3;
          NewMenuBatte(1000, -1, -1);
        }
      }
    }
    return;
  case 2:
  case 3:
    if (MenuAutosaveBusyCheck() == 0) {
      s->state = 4;
      s->timer = 0.0f;
      s->duration = 1.0f;
    }
    return;
  case 4:
    x = dt + s->timer;
    s->timer = x;
    if (s->duration <= x) {
      u32 f = p->flags;
      if (!(f & 0x400) && p->c8 == 0 && !(f & 0x40) && p->b3 == 0 &&
          p->b2 == 0) {
        p->flags = f | 0x1000;
      }
      NextStatusStage((StatusPacket64 *)p);
    }
    return;
  }
}

// FUNCTION: LEGOBATMAN 0x00481a70
void FUN_00481a70(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
  switch (stage->state) {
  case 0:
    stage->state = 1;
    stage->timer = 0.0f;
    stage->duration = 0.6f;
    break;
  case 1: {
    f32 now = stage->timer;
    now += elapsed;
    stage->timer = now;
    if (stage->timer >= stage->duration) {
      FUN_00650410(packet->bc8);
      g_unk00a97d6c.FadeSysFade = 1.0f;
    }
    break;
  }
  }
}
i32 FUN_004787b0(void);
void FUN_004787a0(i32 **obj);
i32 Unk_00478800(void);
struct Unk478810Obj;
void FUN_00478810(Unk478810Obj *obj);
struct Unk478900Obj;
void FUN_00478900(Unk478900Obj *obj);
int FUN_0064f380(u8 *p);
struct Unk0064f480Obj;
i32 FUN_0064f480(Unk0064f480Obj *o);

// FUNCTION: LEGOBATMAN 0x00481af0
void FUN_00481af0(void) {
  u32 buf[12];
  memset(buf, 0, sizeof(buf));
  *(f32 *)&buf[8] = 2.0f;
  buf[0] = (u32)dat_009c621c;
  buf[1] = (u32)FUN_004787b0;
  buf[3] = (u32)FUN_004787a0;
  buf[2] = (u32)Unk_00478800;
  buf[5] = (u32)FUN_00478810;
  buf[6] = (u32)FUN_0064f380;
  buf[7] = (u32)FUN_0064f480;
  buf[4] = (u32)FUN_00478900;
  FUN_006506c0(dat_0093d7b0, buf);
}

// FUNCTION: LEGOBATMAN 0x00482ed0
void GizAction_SetAIMessage(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                            int count) {
  f32 value = 0.0f;
  i32 mode = 0;
  char *name = 0;
  for (i32 index = 0; index < count; index++) {
    char *argument = NuStrIStr(params[index], "Name");
    if (argument != 0)
      name = argument + NuStrLen("Name") + 1;
    else if ((argument = NuStrIStr(params[index], "Val")) != 0) {
      argument += NuStrLen("Val") + 1;
      value = NuAToF(argument);
    } else if ((argument = NuStrIStr(params[index], "increment=")) != 0) {
      argument += NuStrLen("increment=");
      value = NuAToF(argument);
      mode = 1;
    } else if ((argument = NuStrIStr(params[index], "decrement=")) != 0) {
      argument += NuStrLen("decrement=");
      value = NuAToF(argument);
      mode = -1;
    }
  }
  GIZAIMESSAGE_s *message = CheckGizAIMessage(gizaimessagesys, name, 0);
  switch (mode) {
  case 0:
    message->value = value;
    break;
  case 1:
    message->value = message->value + value;
    break;
  case -1:
    message->value = message->value - value;
    break;
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_status_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}

// batman/status_unk.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/characters_unk_vars.h"
#include "../gameapi/cheat_types.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamestatus_lsw_unk_types.h"
#include "../gameapi/gamestatus_lsw_unk_vars.h"
#include "../gameapi/unk_00648950_vars.h"
#include "../gameapi/utilities_unk_vars.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <string.h>

#include "../gameapi/carrying_unk_api.h"
#include "../gameapi/characters_unk_api.h"
#include "../gameapi/gamemessages_unk_api.h"
#include "../gameapi/gamepads_unk_api.h"
#include "../gameapi/gamestatus_lsw_unk_api.h"
#include "../gameapi/playeritems_unk_api.h"
#include "../gameapi/terrain_unk_api.h"
#include "../gameapi/unk_0063feb0_api.h"
#include "../gameapi/utilities_unk_api.h"
#include "../nu2api/nu3d/nu3d_pc_includes_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "hub_unk_vars.h"
#include "unk_004dbbc0_api.h"

// FUNCTION: LEGOBATMAN 0x004782f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004782f0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk_00478320 {
  f32 a;
  f32 b;
  void SetB(f32 v);
};
// FUNCTION: LEGOBATMAN 0x00478320
void Unk_00478320::SetB(f32 v) { b = v; }

struct Unk478810Ent {
  u16 w[12];
  u8 b18;
  u8 b19;
  u8 b1a;
  u8 flags1b;
  u8 pad1c[4];
};
struct Unk478810Obj {
  u8 pad0[0x84];
  u8 b84;
};
struct EDATA_s;
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;

struct WORLDINFO_s;

// FUNCTION: LEGOBATMAN 0x00478330
void Status_SceneName(WORLDINFO_s *world, char *out) {
  char hero[] = "stuff\\status\\hero_";
  char villain[] = "stuff\\status\\villain_";
  char name[4];
  i32 mode = 0;
  if (world == 0) {
    return;
  }
  memset(out, 0, 32);
  name[0] = name[1] = name[2] = name[3] = 0;
  if (*(u32 *)(*(char **)((char *)world + 0x130) + 0x7c) & 4) {
    if (*(u32 *)(*(char **)((char *)world + 0x130) + 0x7c) & 0x4000) {
      mode = 0;
    } else if (*(u32 *)(*(char **)((char *)world + 0x130) + 0x7c) & 0x8000) {
      mode = 1;
    }
  } else if (*(u32 *)(*(char **)((char *)world + 0x130) + 0x7c) & 0x4000) {
    mode = 2;
  } else if (*(u32 *)(*(char **)((char *)world + 0x130) + 0x7c) & 0x8000) {
    mode = 3;
  }
  switch (mode) {
  case 0:
    NuStrCpy(out, hero);
    NuSPrintf(name, "%d", qrand() / 21846 + 1);
    break;
  case 1:
    NuStrCpy(out, villain);
    NuSPrintf(name, "%d", qrand() / 21846 + 1);
    break;
  case 2:
    NuStrCpy(out, hero);
    NuSPrintf(name, "%d",
              *(char *)(*(char **)((char *)world + 0x130) + 0x8e) + 1);
    break;
  case 3:
    NuStrCpy(out, villain);
    NuSPrintf(name, "%d",
              *(char *)(*(char **)((char *)world + 0x130) + 0x8e) - 2);
    break;
  }
  NuStrCat(out, name);
}

struct Unk4785a0Special {
  i32 a;
  i32 b;
  i32 c;
};
struct STATUSPACKET_s;
struct STATUS_STAGE_s;
void FUN_00480420(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current);
void FUN_0047ffe0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed);
void FUN_0047ff80(STATUS_STAGE_s *stage, STATUSPACKET_s *packet);
struct Unk47be50Packet;
void FUN_0047be50(STATUS_STAGE_s *stage, Unk47be50Packet *packet, i32 current);
void FUN_0047bae0(STATUS_STAGE_s *stage, void *packet, f32 elapsed);
void FUN_0047bad0(i32 unused, StatusPacket64 *packet);
void FUN_0047ea60(STATUS_STAGE_s *stage, i32 unused, i32 draw);
void FUN_0047e7a0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed);
void FUN_0047e790(i32 unused, i32 a);
void FUN_0047f9b0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 draw);
void FUN_0047f770(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 dt);
void FUN_0047f700(STATUS_STAGE_s *stage, STATUSPACKET_s *packet);
struct Unk47c860Player;
void FUN_0047c860(STATUS_STAGE_s *stage, Unk47c860Player *packet, i32 current);
void FUN_0047c410(STATUS_STAGE_s *stage, StatusPacket64 *packet, f32 dt);
struct Unk0047c3c0Obj;
void FUN_0047c3c0(i32 unused, Unk0047c3c0Obj *obj);
void TrueHero_Draw(STATUS_STAGE_s *stage, void *pkt, i32 current);
void TrueHero_Update(STATUS_STAGE_s *stage, void *pkt, f32 dt);
void FUN_00478f30(i32 unused, StatusPacket64 *packet);
struct Unk47e300Player;
void FUN_0047ae20(STATUS_STAGE_s *ctx, Unk47e300Player *player, f32 x);
void MiniKit_Update(STATUS_STAGE_s *stage, void *pkt, f32 dt);
void FUN_0047a600(STATUS_STAGE_s *stage, StatusPacket64 *packet);
void FUN_0047b790(STATUS_STAGE_s *stage, void *packet, i32 current);
void FUN_0047b660(STATUS_STAGE_s *stage, void *packet, f32 elapsed);
void FUN_0047b640(i32 unused, StatusPacket64 *packet);
struct Unk47d990Packet;
void FUN_0047d990(STATUS_STAGE_s *stage, Unk47d990Packet *packet, i32 current);
struct Unk47d2a0Packet;
void FUN_0047d2a0(STATUS_STAGE_s *stage, Unk47d2a0Packet *packet, f32 elapsed);
void FUN_0047d280(i32 unused, StatusPacket64 *packet);
void FUN_00480f10(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current);
void FUN_00480dc0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed);
void Unk_00480db0(void *stage, STATUSPACKET_s *packet);
void BonusWin_Draw(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current);
void BonusWin_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet,
                     f32 elapsed);
void Unk_004812f0(void);
void FUN_004811a0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current);
void BonusTime_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 dt);
void Unk_00481060(void);
void FUN_0047e300(STATUS_STAGE_s *ctx, Unk47e300Player *player, i32 active);
struct Unk47e030Packet;
void FUN_0047e030(STATUS_STAGE_s *ctx, Unk47e030Packet *packet, f32 elapsed);
void FUN_00481860(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed);
struct Unk4818e0Player;
void FUN_004818e0(STATUS_STAGE_s *s, Unk4818e0Player *p, f32 dt);
void FUN_00481a70(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed);
// GLOBAL: LEGOBATMAN 0x0093d7b0
STATUS_STAGE_s dat_0093d7b0[23] = {
    {FUN_00480420, FUN_0047ffe0, FUN_0047ff80, 13, 3, "status_01"},
    {(void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, i32))FUN_0047be50,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, f32))FUN_0047bae0,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *))FUN_0047bad0, 18, 4,
     "status_02"},
    {(void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, i32))FUN_0047ea60,
     FUN_0047e7a0, (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *))FUN_0047e790,
     5, 5, "status_03"},
    {FUN_0047f9b0, FUN_0047f770, FUN_0047f700, 35, 6, "status_04"},
    {(void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, i32))FUN_0047c860,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, f32))FUN_0047c410,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *))FUN_0047c3c0, 3, 7,
     "status_05"},
    {(void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, i32))TrueHero_Draw,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, f32))TrueHero_Update,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *))FUN_00478f30, 1, 8,
     "status_06"},
    {(void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, i32))TrueHero_Draw,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, f32))TrueHero_Update,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *))FUN_00478f30, 2, 3,
     "status_07"},
    {(void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, i32))FUN_0047ae20,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, f32))MiniKit_Update,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *))FUN_0047a600, 4, 4,
     "status_08"},
    {(void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, i32))FUN_0047b790,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, f32))FUN_0047b660,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *))FUN_0047b640, 17, 5,
     "status_09"},
    {(void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, i32))FUN_0047d990,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, f32))FUN_0047d2a0,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *))FUN_0047d280, 19, 6,
     "status_01"},
    {FUN_00480420, FUN_0047ffe0, FUN_0047ff80, 8, 7, "status_02"},
    {FUN_00480420, FUN_0047ffe0, FUN_0047ff80, 14, 8, "status_03"},
    {FUN_00480420, FUN_0047ffe0, FUN_0047ff80, 23, 3, "status_04"},
    {FUN_00480420, FUN_0047ffe0, FUN_0047ff80, 26, 4, "status_05"},
    {FUN_00480f10, FUN_00480dc0,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *))Unk_00480db0, 22, 5,
     "status_06"},
    {BonusWin_Draw, BonusWin_Update,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *))Unk_004812f0, 20, 6,
     "status_04"},
    {FUN_004811a0, BonusTime_Update,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *))Unk_00481060, 21, 65535},
    {(void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, i32))FUN_0047e300,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, f32))FUN_0047e030, 0, 9, 6,
     "status_07"},
    {(void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, i32))FUN_0047e300,
     (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, f32))FUN_0047e030, 0, 9, 6,
     "status_07"},
    {0, FUN_00481860, 0, 10, 65535},
    {0, (void (*)(STATUS_STAGE_s *, STATUSPACKET_s *, f32))FUN_004818e0, 0, 11,
     65535},
    {0, FUN_00481a70, 0, 12, 65535},
    {0, 0, 0, -1, 65535}};
f32 g_unk0093d774 = 2.3f;
f32 g_unk0093d778 = 2.3f;
f32 g_unk009c61ec;
f32 g_unk009c61f0;
f32 g_unk009c61f4;
// GLOBAL: LEGOBATMAN 0x00965318
extern i32 g_unk00965318[];
// GLOBAL: LEGOBATMAN 0x0096531c
extern i32 g_unk0096531c;

// FUNCTION: LEGOBATMAN 0x004785a0
void FUN_004785a0(char *obj) {
  i32 count = 0;
  if (obj != 0) {
    if (*(Unk4785a0Special **)(obj + 0x53c0) == 0) {
      u32 p = (*(u32 *)(obj + 0x104) + 3) & ~3u;
      *(u32 *)(obj + 0x104) = p;
      if (p + 0x6c <= *(u32 *)(obj + 0x108)) {
        *(u32 *)(obj + 0x53c0) = p;
        *(u32 *)(obj + 0x104) = p + 0x6c;
      }
    }
    Unk4785a0Special found;
    Unk4785a0Special *specials = *(Unk4785a0Special **)(obj + 0x53c0);
    for (i32 k = 0; dat_0093d7b0[k].type != -1; k++) {
      memset(&found, 0, sizeof found);
      if (NuSpecialFind((nugscn_s *)*(void **)(obj + 0x140),
                        (nuhspecial_s *)&found, dat_0093d7b0[k].name, 0)) {
        i32 j = 0;
        do {
          if (NuSpecialExistsFn((nuhspecial_s *)&specials[j])) {
            if (NuSpecialCompare((nuhspecial_s *)&specials[j],
                                 (nuhspecial_s *)&found) != 0) {
              dat_0093d7b0[k].special = &specials[j];
              break;
            }
          } else {
            count++;
            specials[j] = found;
            dat_0093d7b0[k].special = &specials[j];
            break;
          }
          j++;
        } while (j <= count);
        nuvec_s mx;
        nuvec_s mn;
        NuSpecialGetBounds((nuhspecial_s *)specials, (nuvec_s *)&mn.x,
                           (nuvec_s *)&mx.x);
        g_unk0093d774 = mx.x - mn.x;
        g_unk0093d778 = mx.z - mn.z;
        g_unk009c61ec = -g_unk0093d774;
        g_unk009c61f0 = -g_unk0093d778;
      }
    }
  }
}

struct Unk478770Info {
  i32 pad0[3];
  i32 kind; // 0xc
};
struct Unk478770Obj {
  u8 pad0[0x138];
  Unk478770Info *info; // 0x138
};

// FUNCTION: LEGOBATMAN 0x00478770
f32 FUN_00478770(Unk478770Obj *obj) {
  Unk478770Info *p = obj->info;
  if (p->kind != 0xc && p->kind != 0xb && p->kind != 0xa && obj->info != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004787a0
void FUN_004787a0(i32 **obj) { **obj = 0; }

// FUNCTION: LEGOBATMAN 0x004787b0
i32 FUN_004787b0(void) {
  g_unk009c61ec = -g_unk0093d774;
  (*(i32 *)&g_unk00965318) = g_unk0096531c = 0xa2;
  g_unk009c61f0 = -g_unk0093d778;
  g_unk009c61f4 = -3.0f;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00478800
i32 Unk_00478800(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00478810
void FUN_00478810(Unk478810Obj *obj) {
  i32 k;
  i32 i;
  i32 n;
  if (obj == 0) {
    return;
  }
  n = EPISODECOUNT;
  i = 0;
  k = -1;
  for (; i < n; i++) {
    if (((Unk478810Ent *)EDataList)[i].flags1b & 1) {
      k++;
      if ((i16)((Unk478810Ent *)EDataList)[i]
              .w[((Unk478810Ent *)EDataList)[i].b19 + 1] == obj->b84) {
        i32 j = -1;
        for (i = 0; i < n; i++) {
          if (((Unk478810Ent *)EDataList)[i].flags1b & 2) {
            j++;
            if (j == k) {
              ((u8 *)Game_)[((i16 *)((Unk478810Ent *)EDataList))[i * 16 + 2] *
                                12 +
                            0x77da] = 1;
              return;
            }
          }
        }
        return;
      }
    }
  }
}

struct Unk478900Sel {
  i32 pad0[3];
  i32 id; // 0xc
  i16 s10;
  char pad12[0x20 - 0x12];
  i32 i20;
  f32 f24;
};
struct Unk478900Obj {
  char pad0[0xbc];
  u8 flagsbc;
  char padbd[0x130 - 0xbd];
  Unk478900Sel *p130;
  Unk478900Sel *p134;
  Unk478900Sel *p138;
};
i32 g_unk0093d784 = 3;
f32 g_unk0093d780 = 1.5f;
extern f32 g_unk009c61f4;
extern f32 FRAMETIME;
f32 SeekLinearF(f32 current, f32 target, f32 step);

struct Unk47c410Kind {
  u8 pad0[0xc];
  i32 type;
};
struct StatusPacket64 {
  u8 pad0[0x20];
  u8 *area; // 0x20
  u8 pad24[0x28 - 0x24];
  u32 *score; // 0x28
  u8 pad2c[0x90 - 0x2c];
  u32 remaining[2]; // 0x90
  u32 collected[2]; // 0x98
  u8 pada0[0xb2 - 0xa0];
  u8 challenge; // 0xb2
  u8 mission;   // 0xb3
  u8 padb4[0xbc - 0xb4];
  u32 flags; // 0xbc
  u8 pad_c0;
  u8 count_c1; // 0xc1
  u8 padc2[0x138 - 0xc2];
  Unk47c410Kind *kind; // 0x138
};
void IncreaseScore(u32 *total, unsigned __int64 amount, i32 apply_multiplier);
// GLOBAL: LEGOBATMAN 0x00aca594
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;

// FUNCTION: LEGOBATMAN 0x00478900
void FUN_00478900(Unk478900Obj *obj) {
  i32 i = 0;
  i32 slot = -1;
  i32 hit = 0;
  nuvec_s v = g_unk00ab056c.v000_2;
  f32 w;
  f32 z = 0.0f;
  if (g_unk009c61f4 < z) {
    f32 t = (f32)((g_unk009c61f4 - -3.0) / 3.0);
    w = NuSinApprox((i32)(t * 16384.0 + 49152.0) + 0x4000);
  } else {
    f32 t = (f32)(1.0 - (g_unk009c61f4 - z) / (0.5 - z));
    w = (f32)(NuSinApprox((i32)(t * 16384.0 + 49152.0) + 0x4000) * 0.75 + 0.25);
  }
  for (; dat_0093d7b0[i].type != -1; i++) {
    i32 s = i % 9;
    Unk478900Sel *a = obj->p138;
    if (a->s10 == -1 && obj->p134 != 0) {
      Unk478900Sel *b = obj->p134;
      if (b->s10 == -1 && obj->p130 != 0) {
        if (dat_0093d7b0[i].type == obj->p130->id) {
          hit = 1;
          slot = s;
        }
      } else if (dat_0093d7b0[i].type == b->id) {
        hit = 1;
        slot = s;
      }
    } else if (dat_0093d7b0[i].type == a->id) {
      slot = s;
    }
    if (i < 9) {
      numtx_s m;
      i32 row = s % g_unk0093d784;
      i32 col = -(s / g_unk0093d784);
      NuMtxSetIdentity(&m);
      NuMtxSetRotationX(&m, -0x4000);
      v.x = row * g_unk0093d774 + g_unk009c61ec;
      v.y = col * g_unk0093d778 - g_unk009c61f0;
      v.z = (f32)(0.88f - g_unk009c61f4);
      NuMtxTranslate(&m, &v);
      NuSpecialDrawAtAlpha((nuhspecial_s *)dat_0093d7b0[i].special, &m, w);
    }
  }
  if (obj->p138->i20 == -1) {
    f32 q;
    Unk478900Sel *a = obj->p138;
    f32 lim = 3.1f;
    if (hit != 0 && a->f24 < lim) {
      a->f24 = lim;
    }
    obj->p138->f24 = obj->p138->f24 + FRAMETIME;
    a = obj->p138;
    if (a->f24 < 1.0f) {
      q = (f32)(1.0 -
                (NuSinApprox(0x4000 - (i32)(a->f24 * -32768.0)) + 1.0) * 0.5);
      q = (f32)(q * 0.25);
      g_unk009c61f4 = SeekLinearF(g_unk009c61f4, 0.0f, q);
    } else if (a->f24 < 2.0f) {
      q = (f32)(a->f24 - 1.0);
      q = (f32)(NuSinApprox((i32)(q * 16384.0 + 32768.0) + 0x4000) + 1.0);
      g_unk009c61ec =
          g_unk009c61ec +
          ((f32)(-slot % g_unk0093d784) * g_unk0093d774 - g_unk009c61ec) * q;
      g_unk009c61f0 =
          g_unk009c61f0 +
          ((f32) - (slot / g_unk0093d784) * g_unk0093d778 - g_unk009c61f0) * q;
    } else if (a->f24 < 2.1f && !(obj->flagsbc & 2)) {
      q = (f32)(a->f24 - 2.0);
      q = (f32)(1.0 - q / 0.1f);
      q = NuSinApprox((i32)(q * 16384.0 + 49152.0) + 0x4000);
      g_unk009c61ec =
          g_unk009c61ec +
          ((f32)(-slot % g_unk0093d784) * g_unk0093d774 - g_unk009c61ec) * q;
      g_unk009c61f0 =
          g_unk009c61f0 +
          ((f32) - (slot / g_unk0093d784) * g_unk0093d778 - g_unk009c61f0) * q;
    } else if (a->f24 < lim && !(obj->flagsbc & 2)) {
      q = (f32)(a->f24 - 2.1f);
      if (g_unk0093d780 == 1.1f) {
        a->f24 = lim;
        return;
      }
      q = (f32)(1.0 - (NuSinApprox(0x4000 - (i32)(q * -32768.0)) + 1.0) * 0.5);
      q = (f32)(q * 0.25);
      g_unk009c61f4 = SeekLinearF(g_unk009c61f4, 0.5f, q);
    } else {
      a->f24 = 0.0f;
      obj->p138->i20 = 0;
      obj->p130 = 0;
    }
  }
}

struct Unk47e300Char {
  u32 pad0[0x21];
  u8 index; // 0x84
};
struct Unk47e300Player {
  u32 pad0[8];
  Unk47e300Char *chr; // 0x20
  u32 pad24;
  u32 *total; // 0x28
  u32 pad2c[(0xa0 - 0x2c) / 4];
  i32 fa0; // 0xa0
  u32 pada4[(0xb0 - 0xa4) / 4];
  u8 prompt0; // 0xb0
  u8 prompt1; // 0xb1
};
// GLOBAL: LEGOBATMAN 0x00ad1280
extern f32 g_unk00ad1280;
// GLOBAL: LEGOBATMAN 0x00ad1274
extern i32 g_unk00ad1274;
// GLOBAL: LEGOBATMAN 0x00ad12b4
extern i32 g_unk00ad12b4;
// GLOBAL: LEGOBATMAN 0x00ad1a08
extern i32 g_unk00ad1a08;
// GLOBAL: LEGOBATMAN 0x00966b58
extern i32 g_unk00966b58;
// GLOBAL: LEGOBATMAN 0x00966b5c
extern i32 g_unk00966b5c;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 STATSPOSY;
// GLOBAL: LEGOBATMAN 0x0094380c
extern f32 g_unk0094380c;
// GLOBAL: LEGOBATMAN 0x0093d7a0
static f32 g_unk0093d7a0 = 10.0f;
// GLOBAL: LEGOBATMAN 0x0093d7a4
static f32 g_unk0093d7a4 = 0.7f;
// GLOBAL: LEGOBATMAN 0x0093d7a8
static f32 g_unk0093d7a8 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009c620c
static f32 g_unk009c620c;
// GLOBAL: LEGOBATMAN 0x00966b50
extern f32 g_unk00966b50;
// GLOBAL: LEGOBATMAN 0x009cca78
extern f32 CoinTotalScale;
// GLOBAL: LEGOBATMAN 0x009cd904
i16 g_unk009cd904;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;

void FUN_00650790(f32 a, f32 b, f32 c, f32 d, f32 e, i32 index,
                  Unk47e300Player *player, f32 f, i32 g);
void FUN_0064c5d0(void *text, u16 angle, f32 x, f32 y, f32 scale, u32 colour,
                  i32 mode);

struct Unk478f40Type {
  u32 pad0[3];
  i32 type; // 0xc
};
// GLOBAL: LEGOBATMAN 0x00ad1278
extern f32 g_unk00ad1278;
// GLOBAL: LEGOBATMAN 0x0093d790
static f32 g_unk0093d790 = 5.0f;
// GLOBAL: LEGOBATMAN 0x00ad15ac
extern i32 g_unk00ad15ac;

struct Unk0047c3c0Obj;
void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 delay, i32 mode);
void PlaySfx(char *name, nuvec_s *pos);
extern f32 STATSPOSY;
void AddFancyMessage(char *text, float x, float y, float scale, float duration,
                     i32 message_id, i32 colour_type);

// FUNCTION: LEGOBATMAN 0x00478f30
void FUN_00478f30(i32 unused, StatusPacket64 *packet) {
  NextStatusStage(packet);
}

#define KIND(r) ((*(Unk478f40Type **)((r) + 0x138))->type)

// FUNCTION: LEGOBATMAN 0x00478f40
void TrueHero_Update(STATUS_STAGE_s *stage, void *pkt, f32 dt) {
  u8 *raw = (u8 *)pkt;
  f32 now;
  f32 *percent = (f32 *)(raw + 0x64);
  if (g_unk00ad1278 > 0.0f) {
    g_unk00ad1278 -= dt;
  } else {
    g_unk00ad1278 = 0.0f;
  }
  switch (stage->state) {
  case -1:
    return;
  case 0:
    stage->state = 1;
    stage->timer = 0.0f;
    g_unk009c61fc = 0;
    stage->duration = 0.5f;
    *percent = 0.0f;
    break;
  case 1:
    stage->timer += dt;
    g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
    if (stage->timer >= stage->duration) {
      stage->timer = 0.0f;
      stage->state = 2;
      stage->duration = 0.5f;
    }
    break;
  case 2:
    stage->timer += dt;
    g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
    if (stage->timer >= stage->duration) {
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      stage->timer = 0.0f;
      stage->state = 3;
      stage->duration = 0.5f;
      *(f32 *)(raw + 0x64) = 0.0f;
      g_unk0093d790 = 5.0f;
      if (KIND(raw) == 0x17 && raw[0xb2] == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else if (KIND(raw) == 0x1a && raw[0xb3] == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
    }
    break;
  case 3:
    g_unk009c61fc = 0;
    stage->timer += dt;
    if (stage->timer >= stage->duration) {
      stage->timer = 0.0f;
      stage->state = 4;
      stage->duration = 0.5f;
    }
    break;
  case 4:
    stage->timer += dt;
    g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
    if (stage->timer >= stage->duration) {
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      stage->timer = 0.0f;
      stage->state = 5;
      stage->duration = 3.0f;
      if (KIND(raw) == 0x17 && raw[0xb2] == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else if (KIND(raw) == 0x1a && raw[0xb3] == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
    }
    break;
  case 5:
    SetDrawGoldBrick((char *)pkt, 3);
    if ((*(u32 *)(raw + 0xbc) & 4) == 0) {
      now = *(f32 *)(raw + 0x5c) * 100.0 / *(f32 *)(raw + 0x60);
      if (now > 99.0f) {
        now = 99.0f;
      }
    } else {
      now = 100.0f;
    }
    stage->timer = stage->timer + dt;
    *percent = 100.0 / stage->duration * dt + *percent;
    if (now < *percent) {
      *percent = now;
    } else if (*percent >= g_unk0093d790) {
      PlaySfx("Status_GoldBarDec", 0);
      g_unk0093d790 += 10.0;
    }
    if (stage->timer > stage->duration) {
      stage->timer = 0.0f;
      stage->duration = 1.0f;
      if (KIND(raw) == 2) {
        stage->state = 7;
        PlaySfx("TrueJedi_NOT", 0);
      } else {
        stage->state = 6;
        GameAudio_PlaySfx(0x3f, 0, 0, 0);
      }
    }
    break;
  case 6:
    if (stage->timer == 0.0f) {
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
    }
  case 7:
    g_unk009c61fc = 0;
    stage->timer += dt;
    if (stage->timer >= stage->duration) {
      stage->timer = 0.0f;
      stage->state = 8;
      stage->duration = 1.0f;
    }
    break;
  case 8:
    stage->timer += dt;
    g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
    if (stage->timer >= stage->duration) {
      if (KIND(raw) == 2) {
        NextStatusStage((StatusPacket64 *)pkt);
        return;
      }
      stage->timer = 0.0f;
      stage->state = 9;
      stage->duration = 0.0f;
      g_unk00ad15ac = raw[0xc2];
      g_unk009c61fc = 0;
    }
    break;
  case 9:
    stage->timer += dt;
    if (stage->timer >= 0.0f && stage->timer < 1.0f &&
        stage->duration == 1.0f) {
      g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
      g_unk00ad1280 = 1.0f;
    } else if (stage->duration == 2.0f) {
      g_unk009c61fc = 0;
      if (stage->duration < stage->timer) {
        char text[8];
        i32 n = raw[0xc2] + *(i32 *)(raw + 0xa4);
        g_unk00ad1278 = 0.5f;
        g_unk00ad15ac = n;
        g_unk00ad1280 = 0.0f;
        NuSPrintf(text, "%i/%i", n, raw[0xc4]);
        AddFancyMessage(text, 0.0f, g_unk00966b50, g_unk00966b50, 0.5f, 0, 0);
        NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
        GameAudio_PlaySfx(0x39, 0, 0, 0);
      } else if (stage->timer >
                     stage->duration - g_unk00966b48 - g_unk00966b4c &&
                 stage->timer <= stage->duration - g_unk00966b48) {
        g_unk00ad1280 =
            (stage->duration - stage->timer - g_unk00966b48) / g_unk00966b4c;
      }
    } else if (stage->duration == 3.0f) {
      g_unk009c61fc = 0;
    } else if (stage->duration == 4.0f) {
      NextStatusStage((StatusPacket64 *)pkt);
    }
    if (stage->timer >= stage->duration) {
      if (stage->duration == 1.0f) {
        if (KIND(raw) == 0x17 && raw[0xb2] == 3) {
          GameAudio_PlaySfx(0x45, 0, 0, 0);
        } else if (KIND(raw) == 0x1a && raw[0xb3] == 3) {
          GameAudio_PlaySfx(0x45, 0, 0, 0);
        } else {
          GameAudio_PlaySfx(0x3e, 0, 0, 0);
        }
      }
      stage->duration = stage->duration + 1.0;
      if (stage->duration == 1.0f) {
        stage->timer = 0.0f;
      }
      g_unk009c61fc = 0;
    }
    break;
  }
}

struct Unk479990Flags {
  u32 pad0[0x1f];
  u32 flags; // 0x7c
};
struct Unk479990World {
  u32 pad0[0x4c];
  Unk479990Flags *p130; // 0x130
};

// GLOBAL: LEGOBATMAN 0x009cd6ec
extern i16 g_unk009cd6ec;
// GLOBAL: LEGOBATMAN 0x009cd6f0
extern i16 g_unk009cd6f0;
// GLOBAL: LEGOBATMAN 0x009cd8d8
extern i16 g_unk009cd8d8;
// GLOBAL: LEGOBATMAN 0x009cd8dc
extern i16 g_unk009cd8dc;
// GLOBAL: LEGOBATMAN 0x009cd908
i16 g_unk009cd908;
// GLOBAL: LEGOBATMAN 0x009cd90c
i16 g_unk009cd90c;
// GLOBAL: LEGOBATMAN 0x009c6204
f32 g_unk009c6204;
// GLOBAL: LEGOBATMAN 0x0093d788
f32 g_unk0093d788 = 0.333f;
// GLOBAL: LEGOBATMAN 0x0093d78c
f32 g_unk0093d78c = 0.7f;
// GLOBAL: LEGOBATMAN 0x0093d79c
f32 g_unk0093d79c = 1.0f;

extern "C" int sprintf(char *buf, const char *fmt, ...);

static __inline f32 StatusFadeRatio(STATUS_STAGE_s *stage, f32 length) {
  f32 ratio = 0.0f;
  if (stage->duration > 1.0f && stage->timer > stage->duration - length) {
    ratio = (stage->timer - (stage->duration - length)) / length;
  }
  return ratio;
}
static __inline f32 StatusFadeRatio2(f32 time, f32 duration, f32 length) {
  f32 ratio = 0.0f;
  if (duration > 1.0f && time > duration - length) {
    ratio = (time - (duration - length)) / length;
  }
  return ratio;
}
// Packs an alpha byte and the panel's three colour bytes.
#define PACK_COLOUR(a, r, g, b)                                                \
  ((((((((u32)(a)) << 8) | ((r) & 0xff)) << 8) | ((g) & 0xff)) << 8) |         \
   ((b) & 0xff))
#define PANEL_COLOUR(a)                                                        \
  PACK_COLOUR(a, g_unk00ad1a08, g_unk00966b5c, g_unk00966b58)

// Guess: retail reads a named constant somewhere in 0x00479990 and 0x0047be50.
// Any other 1.0f in them matches as well; with literals only, neither does.

// FUNCTION: LEGOBATMAN 0x00479990
void TrueHero_Draw(STATUS_STAGE_s *stage, void *pkt, i32 current) {
  u8 *raw = (u8 *)pkt;
  char text[32];
  f32 full_fade = 1.0f;
  f32 scale_in = 1.0f;
  f32 scale_out = 1.0f;
  f32 title_alpha;
  f32 bar_alpha;
  f32 percent_alpha;
  f32 percent_scale;
  f32 mode_scale;
  f32 title_scale;
  f32 extra;
  u16 title_angle;
  u16 mode_angle;
  u32 percent_angle;
  Unk479990World *world;
  i32 step;
  u32 colour;
  world = (Unk479990World *)WorldInfo_CurrentlyActive();
  extra = 0.0f;
  if (current == 0) {
    return;
  }
  title_alpha = 0.0f;
  bar_alpha = 0.0f;
  percent_alpha = 0.0f;
  percent_scale = 0.0f;
  mode_scale = 0.0f;
  title_scale = 0.0f;
  mode_angle = 0;
  title_angle = 0;
  percent_angle = 0;
  step = stage->state;
  switch (step) {
  case -1:
    return;
  case 0:
    percent_angle = 0;
    mode_angle = 0;
    g_unk0093d788 = 0.33f;
    title_angle = 0;
    g_unk0093d78c = -0.7f;
    title_scale = 0.0f;
    mode_scale = 0.0f;
    bar_alpha = 0.0f;
    title_alpha = 0.0f;
    break;
  case 1:
    bar_alpha =
        (f32)(1.0 - (NuSinApprox(0x4000 -
                                 (i32)(NuFdiv(stage->timer, stage->duration) *
                                       -32768.0)) +
                     1.0) *
                        0.5);
    percent_angle = g_unk009c61fc;
    mode_angle = 0;
    title_angle = 0;
    title_alpha = bar_alpha;
    percent_scale = bar_alpha;
    title_scale = 0.0f;
    mode_scale = 0.0f;
    break;
  case 2:
    bar_alpha = 1.0f;
    title_alpha = 1.0f;
    percent_scale = 1.0f;
    title_scale =
        (f32)(NuSinApprox(
                  (i32)(stage->timer / stage->duration * 16384.0 + 32768.0) +
                  0x4000) +
              1.0);
    title_angle = g_unk009c61fc;
    mode_angle = 0;
    percent_angle = 0;
    mode_scale = 0.0f;
    break;
  case 3:
    mode_angle = 0;
    title_angle = 0;
    bar_alpha = 1.0f;
    percent_angle = 0;
    title_alpha = 1.0f;
    percent_scale = 1.0f;
    title_scale = 1.0f;
    mode_scale = 0.0f;
    break;
  case 4:
    bar_alpha = 1.0f;
    title_alpha = 1.0f;
    percent_scale = 1.0f;
    title_scale = 1.0f;
    mode_scale =
        (f32)(NuSinApprox(
                  (i32)(stage->timer / stage->duration * 16384.0 + 32768.0) +
                  0x4000) +
              1.0);
    percent_angle = 0;
    title_angle = 0;
    mode_angle = (u16)-g_unk009c61fc;
    break;
  case 5:
    percent_angle = 0;
    mode_angle = 0;
    title_angle = 0;
    bar_alpha = 1.0f;
    title_alpha = 1.0f;
    percent_scale = 1.0f;
    mode_scale = 1.0f;
    title_scale = 1.0f;
    full_fade = stage->timer;
    if (full_fade > 1.0f) {
      full_fade = 1.0f;
    }
    full_fade =
        (f32)(1.0 -
              (NuSinApprox(0x4000 - (i32)(full_fade * -32768.0)) + 1.0) * 0.5);
    break;
  case 6:
    percent_angle = 0;
    mode_angle = 0;
    title_angle = 0;
    bar_alpha = 1.0f;
    title_alpha = 1.0f;
    percent_scale = 1.0f;
    mode_scale = 1.0f;
    title_scale = 1.0f;
    if (stage->timer < 1.0f) {
      full_fade = stage->timer;
    } else {
      full_fade = stage->timer < stage->duration ? 1.0f : 1.0f;
    }
    full_fade =
        (f32)(1.0 -
              (NuSinApprox(0x4000 - (i32)(full_fade * -32768.0)) + 1.0) * 0.5);
    if (full_fade < 1.0f) {
      scale_in = (f32)(1.0 + full_fade * 0.5);
      scale_out = (f32)(1.0 - full_fade * 0.5);
    }
    break;
  case 7:
    percent_angle = 0;
    mode_angle = 0;
    title_angle = 0;
    percent_scale = 1.0f;
    mode_scale = 1.0f;
    title_scale = 1.0f;
    bar_alpha = 1.0f;
    title_alpha = 1.0f;
    percent_alpha =
        (f32)(1.0 -
              (1.0 - (NuSinApprox(0x4000 - (i32)(stage->timer /
                                                 stage->duration * -32768.0)) +
                      1.0) *
                         0.5));
    break;
  case 8:
    if (stage->timer < 1.0f) {
      full_fade = 1.0f - stage->timer;
    } else {
      full_fade = 0.0f;
    }
    percent_angle = g_unk009c61fc;
    title_angle = g_unk009c61fc;
    mode_angle = (u16)-g_unk009c61fc;
    full_fade = NuSinApprox((i32)(full_fade * 16384.0 + 49152.0) + 0x4000);
    bar_alpha = full_fade;
    title_alpha = full_fade;
    percent_scale = full_fade;
    mode_scale = full_fade;
    title_scale = full_fade;
    break;
  case 9:
    percent_scale = 1.0f;
    mode_scale = 1.0f;
    title_scale = 1.0f;
    if (stage->duration > 1.0f &&
        stage->timer > stage->duration - g_unk00966b48) {
      extra =
          (stage->timer - (stage->duration - g_unk00966b48)) / g_unk00966b48;
    } else {
      extra = 0.0f;
    }
    if (stage->timer < 1.0f) {
      full_fade = stage->timer;
    } else if (stage->timer >= stage->duration) {
      full_fade = 1.0f;
      g_unk0093d79c = 1.0f;
    } else {
      full_fade = 1.0f;
    }
    break;
  }
  if (step <= 0) {
    return;
  }
  if (world->p130->flags & 0x4000) {
    NuStrCpy(text, (char *)((void **)TTab)[g_unk009cd6ec]);
  } else {
    NuStrCpy(text, (char *)((void **)TTab)[g_unk009cd6f0]);
  }
  colour = PANEL_COLOUR((u8)(title_alpha * 255.0));
  FUN_0064c5d0(text, title_angle, title_scale * g_unk009c6204,
               g_unk00966b50 * title_scale, title_scale, colour, 0);
  NuStrCpy(
      text,
      (char *)((void **)TTab)[(*(u32 *)(raw + 0xbc) & 0x40) ? g_unk009cd8dc
                                                            : g_unk009cd8d8]);
  FUN_0064c5d0(text, mode_angle, mode_scale * g_unk009c6204,
               -g_unk00966b50 * mode_scale, mode_scale,
               PANEL_COLOUR((u8)(title_alpha * 255.0)), 0);
  if (stage->state == 6) {
    FUN_0064c5d0("100%%", 0, 0.0f, -0.2f, scale_in,
                 PANEL_COLOUR((u8)((1.0f - full_fade) * 64.0)), 0);
    FUN_0064c5d0("100%%", 0, 0.0f, -0.2f, scale_out,
                 PANEL_COLOUR((u8)((1.0f - full_fade) * 64.0)), 0);
  } else if (stage->state == 7) {
    sprintf(text, "%i%%", (i32) * (f32 *)(raw + 0x64));
    FUN_0064c5d0(text, percent_angle, 0.0f, -0.2f, percent_scale,
                 PANEL_COLOUR((u8)(percent_alpha * 255.0)), 0);
  } else if (stage->state < 6) {
    sprintf(text, "%i%%", (i32) * (f32 *)(raw + 0x64));
    FUN_0064c5d0(text, percent_angle, 0.0f, -0.2f, percent_scale,
                 PANEL_COLOUR((u8)(title_alpha * 255.0)), 0);
  } else if (stage->state == 9) {
    percent_alpha = stage->timer;
    if (stage->timer >= 0.0f && stage->timer < 1.0f && stage->duration < 2.0f) {
      percent_alpha =
          (f32)(1.0 -
                (NuSinApprox(0x4000 - (i32)(percent_alpha * -32768.0)) + 1.0) *
                    0.5);
    } else {
      if (stage->timer >= 0.0f && stage->timer < 1.0f &&
          stage->duration >= 3.0f) {
        percent_alpha =
            (f32)(1.0 - (1.0 - (NuSinApprox(0x4000 -
                                            (i32)(percent_alpha * -32768.0)) +
                                1.0) *
                                   0.5));
      } else {
        percent_alpha = 1.0f;
      }
    }
    if (stage->duration < 5.0f) {
      f32 t = (f32)(percent_alpha * 0.333f);
      FUN_00650790(0.0f, 0.0f, kPanelZ, t, t, raw[0xc2] + *(i32 *)(raw + 0xa4),
                   (Unk47e300Player *)raw, extra, g_unk00ad12b4);
      FUN_0064c5d0(
          ((void **)TTab)[((*(Unk479990Flags **)(raw + 0x20))->flags & 0x4000)
                              ? (i32)g_unk009cd908
                              : (i32)g_unk009cd90c],
          (u16)(percent_alpha * 196608.0), 0.0f, -g_unk00966b50, percent_alpha,
          PANEL_COLOUR(-1), 0);
    }
  }
  if (stage->state != 9) {
    FUN_004dda50(0.0f, percent_scale * -0.0, (i32) * (f32 *)(raw + 0x64), 100,
                 1.0f, (f32)(percent_scale * 1.5), bar_alpha, percent_angle);
  }
}

// GLOBAL: LEGOBATMAN 0x00ad125c
extern i32 g_unk00ad125c;
// GLOBAL: LEGOBATMAN 0x009c622c
static f32 g_unk009c622c;
// GLOBAL: LEGOBATMAN 0x0093dd50
extern nuvec_s g_unk0093dd50;

struct GAMEMESSAGE_s;
void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, unsigned char red,
                     unsigned char green, unsigned char blue, float field_0xd4);
int FUN_0064e810(int unused, f32 *p);
void FUN_0064ef10(i32 count, i32 id);

// FUNCTION: LEGOBATMAN 0x0047a600
void FUN_0047a600(STATUS_STAGE_s *stage, StatusPacket64 *packet) {
  g_unk00ad1274 = packet->count_c1;
  if (packet->flags & 0x10) {
    if ((stage->state != 5 || !(stage->timer >= stage->duration)) &&
        stage->state != -1) {
      i32 done = AllMiniKitsDone((char *)((u8 *)Game_AreaSave),
                                 *(u32 *)(packet->area + 0x7c) & 0xc000);
      unsigned __int64 amount;
      if (done) {
        amount = 1000000;
      } else {
        amount = 50000;
      }
      IncreaseScore(packet->score, amount, 0);
      stage->timer = stage->duration;
      stage->state = 5;
      NextStatusStage(packet);
    }
  } else {
    NextStatusStage(packet);
  }
}

// FUNCTION: LEGOBATMAN 0x0047a6c0
void MiniKit_Update(STATUS_STAGE_s *stage, void *pkt, f32 dt) {
  u8 *raw = (u8 *)pkt;
  f32 now;
  if (g_unk00ad1278 > 0.0f) {
    g_unk00ad1278 -= dt;
  } else {
    g_unk00ad1278 = 0.0f;
  }
  switch (stage->state) {
  case 0:
    g_unk00ad125c = *(i32 *)(raw + 0xa0);
    if (g_unk00ad125c <= 0) {
      g_unk00ad1274 = ((u8 *)Game_)[(*(u8 **)(raw + 0x20))[0x84] * 12 + 0x77dd];
    } else {
      g_unk00ad1274 =
          ((u8 *)Game_)[(*(u8 **)(raw + 0x20))[0x84] * 12 + 0x77dd] -
          g_unk00ad125c;
    }
    stage->timer = 0.0f;
    stage->duration = 1.0f;
    g_unk009c61fc = 0;
    stage->state = 1;
    break;
  case 1:
    g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
    stage->timer += dt;
    if (stage->duration <= stage->timer) {
      stage->timer = 0.0f;
      if (g_unk00ad125c == 0 &&
          ((u8 *)Game_)[(*(u8 **)(raw + 0x20))[0x84] * 12 + 0x77de] == 0) {
        PlaySfx("TrueJedi_NOT", 0);
        stage->duration = 1.0f;
        stage->state = 4;
        g_unk009c622c = 0.0f;
      } else {
        stage->state = 2;
        stage->duration = 0.5f;
        g_unk00ad1280 = 1.0f;
        if ((KIND(raw) == 0x17 && raw[0xb2] == 3) ||
            (KIND(raw) == 0x1a && raw[0xb3] == 3)) {
          GameAudio_PlaySfx(0x45, 0, 0, 0);
        } else {
          GameAudio_PlaySfx(0x3e, 0, 0, 0);
        }
      }
    }
    break;
  case 2:
    now = stage->timer + dt;
    g_unk009c61fc = 0;
    stage->timer = now;
    if (stage->duration <= now) {
      stage->timer = 0.0f;
      stage->duration = 0.4f;
      stage->state = 3;
      PlaySfx("Jump", 0);
    }
    break;
  case 3:
    if (g_unk00ad125c > 0) {
      f32 previous = stage->timer;
      stage->timer += dt;
      now = stage->duration - g_unk00966b48;
      if (previous < now && stage->timer >= now) {
        NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
        GameAudio_PlaySfx(0x39, 0, 0, 0);
      }
      if (FUN_0064e810((int)pkt, (f32 *)stage) == 1) {
        char text[8];
        NuSPrintf(text, "%i/%i", g_unk00ad1274, raw[0xc3]);
        AddFancyMessage(text, 0.0f, -g_unk00966b50, g_unk00966b50, 0.5f, 0, 0);
        if (g_unk00ad1274 >= raw[0xc1]) {
          stage->state = 4;
          stage->duration = 1.0f;
          stage->timer = 0.0f;
          g_unk009c622c = 0.0f;
        } else {
          stage->state = 2;
          stage->duration = 0.5f;
          stage->timer = 0.0f;
        }
      }
    } else {
      stage->timer = 0.0f;
      stage->state = 4;
      stage->duration = 3.0f;
      g_unk009c622c = 0.0f;
      AddGameMsgCount(&g_unk0093dd50, g_unk00ad1274, raw[0xc3], 0xff, 0xff,
                      0xff, 0.8f);
    }
    if (stage->state == 4) {
      if (raw[0xbc] & 0x10) {
        stage->duration = 1.0f;
        stage->state = 5;
      } else {
        PlaySfx("TrueJedi_NOT", 0);
      }
    }
    break;
  case 4:
    g_unk009c61fc = 0;
    stage->timer += dt;
    if (stage->duration <= stage->timer) {
      NextStatusStage((StatusPacket64 *)pkt);
    }
    break;
  case 5: {
    SetDrawGoldBrick((char *)pkt, 5);
    f32 previous = stage->timer;
    stage->timer += dt;
    if (stage->duration <= stage->timer) {
      if (previous < stage->duration) {
        if (AllMiniKitsDone((char *)((u8 *)Game_AreaSave),
                            *(u32 *)(*(u8 **)(raw + 0x20) + 0x7c) & 0xc000)) {
          FUN_0064ef10(0x14, 3);
        } else {
          FUN_0064ef10(0xa, 2);
        }
        NewStatusRumbleBuzz(-1, 1.0f, 0.1f, 0);
        GameAudio_PlaySfx(0x83, 0, 0, 0);
      } else if (!FindGameMsgs(1, 0, 0, -1, 0, 0)) {
        PlaySfx("Shop_BuyCheat", 0);
        NextStatusStage((StatusPacket64 *)pkt);
      }
    } else {
      u32 frame = ((u32)GameTimer.update_count);
      if (frame % 6 < 3 && (frame - 1) % 6 >= 3) {
        NewStatusRumbleBuzz(-1, 0.0f, 0.0f, 2);
      }
    }
    break;
  }
  }
}

// FUNCTION: LEGOBATMAN 0x0047ae20
void FUN_0047ae20(STATUS_STAGE_s *ctx, Unk47e300Player *player, f32 x) {
  f32 b = 1.0f;
  f32 a = 1.0f;
  f32 c = 0.0f;
  f32 d = 0.0f;
  i32 idx = 0;
  if (*(i32 *)&x == 0) {
    return;
  }
  switch (ctx->state) {
  case -1:
    return;
  case 0:
    b = 0.0f;
    g_unk009c620c = 0.0f;
    g_unk0093d7a4 = 0.7f;
    g_unk0093d7a8 = g_unk0093d7a0;
    break;
  case 1:
    a = ctx->timer / ctx->duration;
    b = a;
    a = (f32)(1.0 - (NuSinApprox(0x4000 - (i32)(a * -32768.0)) + 1.0) * 0.5);
    c = a;
    {
      f32 s = NuSinApprox(0x4000 -
                          (i32)(NuFdiv(ctx->timer, ctx->duration) * -32768.0));
      g_unk0093d7a8 =
          (f32)(1.0 + (1.0 - (1.0 - (s + 1.0) * 0.5)) * g_unk0093d7a0);
    }
    if (player->fa0 <= 0) {
      idx = ((u8 *)Game_)[player->chr->index * 12 + 0x77dd];
    } else {
      idx = g_unk00ad1274;
    }
    if (idx < 0) {
      idx = 0;
    }
    break;
  case 2:
    a = 1.0f;
    b = 1.0f;
    c = 1.0f;
    {
      if (ctx->timer < ctx->duration - 0.25) {
        g_unk0093d7a8 =
            (f32)(NuSinApprox(
                      (i32)(NuFdiv(ctx->timer, ctx->duration - 0.25) * 16384.0 +
                            49152.0) +
                      0x4000) *
                  (f64)0.333f);
      } else {
        g_unk0093d7a8 = 0.333f;
      }
    }
    if (player->fa0 <= 0) {
      idx = ((u8 *)Game_)[player->chr->index * 12 + 0x77dd];
    } else {
      idx = g_unk00ad1274;
    }
    if (idx < 0) {
      idx = 0;
    }
    break;
  case 3:
    c = 1.0f;
    a = 1.0f;
    b = 1.0f;
    {
      if (ctx->timer > ctx->duration - g_unk00966b48) {
        d = (ctx->timer - (ctx->duration - g_unk00966b48)) / g_unk00966b48;
      } else {
        d = 0.0f;
      }
      g_unk0093d7a8 = 1.0f;
    }
    if (player->fa0 <= 0) {
      idx = ((u8 *)Game_)[player->chr->index * 12 + 0x77dd];
    } else {
      idx = g_unk00ad1274;
    }
    idx = idx + 1;
    if (idx < 0) {
      idx = 0;
    }
    {
      f32 s = NuSinApprox(0x4000 - (i32)(d * -32768.0));
      s = NuFabs(s);
      d = (f32)(1.0 + (f32)(1.0 - s) * 0.25);
    }
    break;
  case 4: {
    i32 t = g_unk00ad1274;
    b = 1.0f;
    f32 q = (f32)(ctx->timer / (ctx->duration * 0.5)) - 1.0;
    a = NuFabs(q);
    c = 1.0f;
    if (player->fa0 <= 0) {
      idx = ((u8 *)Game_)[player->chr->index * 12 + 0x77dd];
    } else {
      idx = t;
    }
    if (t == 0) {
      g_unk0093d7a8 = 1.0f;
    } else {
      f32 s = NuSinApprox(0x4000 -
                          (i32)(NuFdiv(ctx->timer, ctx->duration) * -32768.0));
      g_unk0093d7a8 = (f32)(1.0 - (s + 1.0) * 0.5);
    }
    break;
  }
  case 5:
    a = 1.0f;
    c = 1.0f;
    {
      f64 r = ctx->timer / ctx->duration;
      b = (f32)(1.0f - r);
      g_unk0093d7a8 = 1.0f;
      if (player->fa0 <= 0) {
        idx = ((u8 *)Game_)[player->chr->index * 12 + 0x77dd];
      } else {
        idx = g_unk00ad1274;
      }
      if (ctx->timer < ctx->duration) {
        f32 y = g_unk0094380c +
                (STATSPOSY - g_unk0094380c) * NuSinApprox((i32)(r * 16384.0));
        CoinTotal_Draw(*player->total, y, CoinTotalScale, 1, 1.0f,
                       g_unk00966b58, g_unk00966b5c, g_unk00ad1a08);
      } else {
        f32 y = (STATSPOSY - g_unk0094380c) + g_unk0094380c;
        CoinTotal_Draw(*player->total, y, CoinTotalScale, 1, 1.0f,
                       g_unk00966b58, g_unk00966b5c, g_unk00ad1a08);
      }
    }
    break;
  default:
    break;
  }
  if (ctx->state <= 0) {
    return;
  }
  if (ctx->state < 5 || ctx->timer < ctx->duration) {
    u32 colour = ((u32)(u8)(i32)(b * 255.0) << 24) |
                 ((u32)(u8)g_unk00ad1a08 << 16) |
                 ((u32)(u8)g_unk00966b5c << 8) | (u8)g_unk00966b58;
    FUN_0064c5d0(((void **)TTab)[g_unk009cd904], g_unk009c61fc, 0.0f,
                 c * g_unk00966b50, c, colour, 0);
  }
  if (idx == 0) {
    u32 colour = ((u32)(u8)(i32)(a * 255.0) << 24) |
                 ((u32)(u8)g_unk00ad1a08 << 16) |
                 ((u32)(u8)g_unk00966b5c << 8) | (u8)g_unk00966b58;
    FUN_0064c5d0("?", idx, 0.0f, 0.0f, (f32)(c * (f64)1.2f), colour, idx);
    return;
  }
  if (ctx->state < 5 || ctx->timer < ctx->duration) {
    FUN_0064e8a0(0.0f, 0.0f, 1.1f, 0.333f, (f32)(g_unk0093d7a8 * (f64)0.333f),
                 idx, (StatusPacket64 *)player, d);
  }
}

// FUNCTION: LEGOBATMAN 0x0047b640
void FUN_0047b640(i32 unused, StatusPacket64 *packet) {
  AddToCollection(-1);
  NextStatusStage(packet);
}

// FUNCTION: LEGOBATMAN 0x0047b660
void FUN_0047b660(STATUS_STAGE_s *stage, void *packet, f32 elapsed) {
  switch (stage->state) {
  case 0:
    stage->state = 1;
    stage->timer = 0.0f;
    stage->duration = 6.5f;
    break;
  case 1: {
    f32 previous = stage->timer;
    stage->timer = stage->timer + elapsed;
    if (stage->timer >= stage->duration) {
      NextStatusStage((StatusPacket64 *)packet);
    } else if (previous < 0.5f && stage->timer >= 0.5f) {
      GameAudio_PlaySfx(0x3e, 0, 0, 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
    } else if (previous < 4.0f && stage->timer >= 4.0f) {
      PlaySfx("Char_Icon_App", 0);
    }
    break;
  }
  }
}

struct IconDrawName;
#include "../nu2api/nu3d/nuhspecial.h"
struct CHARACTERDATA_s;
// GLOBAL: LEGOBATMAN 0x009cd764
extern i16 g_unk009cd764;
// GLOBAL: LEGOBATMAN 0x0093d7ac
f32 g_unk0093d7ac = 0.7f;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

// FUNCTION: LEGOBATMAN 0x0047b790
void FUN_0047b790(STATUS_STAGE_s *stage, void *packet, i32 current) {
  f32 icon_alpha = 0.0f;
  f32 title_alpha;
  i32 sliding;
  if (current == 0 || stage->state <= 0) {
    return;
  }
  sliding = 1;
  if (stage->timer < 0.5f) {
    title_alpha = stage->timer * 2.0f;
  } else if (stage->timer < 3.5) {
    title_alpha = 1.0f;
  } else if (stage->timer < 4.0f) {
    icon_alpha = (stage->timer - 3.5) * 2.0;
    title_alpha = 1.0f - icon_alpha;
  } else {
    title_alpha = 0.0f;
    if (stage->timer < 6.0f) {
      icon_alpha = 1.0f;
    } else if (stage->timer < 6.5) {
      icon_alpha = 1.0f - (stage->timer - 6.0) * 2.0;
      sliding = 0;
    } else {
      return;
    }
  }
  if (icon_alpha > 0.0f) {
    FUN_0061f8f0(
        -1, NULL, 0.0f,
        (sliding ? (1.0f - NuSinApprox((i32)(icon_alpha * 16384.0f))) * -0.5f
                 : 0.0f) +
            0.225f,
        0.0f, 0.4f, 0x86, icon_alpha, icon_alpha, 1, NULL);
    SmartTextEx((char *)((void **)TTab)[*(i32 *)(((char *)CDataList) - 0x48)],
                0.0f, -0.1f, 1.0f, 0.5f, 0.5f, 0.5f, 0, (u8)g_unk00966b58,
                (u8)g_unk00966b5c, (u8)g_unk00ad1a08, 1.7f, 1, NULL, 0,
                (i32)(icon_alpha * 128.0f));
  }
  if (title_alpha > 0.0f) {
    FUN_0064c5d0(((void **)TTab)[g_unk009cd764], g_unk009c61fc, 0.0f, 0.225f,
                 g_unk0093d7ac,
                 ((u32)(title_alpha * 255.0) << 24) |
                     ((u32)(u8)g_unk00ad1a08 << 16) |
                     ((u32)(u8)g_unk00966b5c << 8) | (u8)g_unk00966b58,
                 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0047bad0
void FUN_0047bad0(i32 unused, StatusPacket64 *packet) {
  NextStatusStage(packet);
}

// FUNCTION: LEGOBATMAN 0x0047bae0
void FUN_0047bae0(STATUS_STAGE_s *stage, void *packet, f32 elapsed) {
  if (stage->state >= 0) {
    stage->timer = elapsed + stage->timer;
  }
  switch (stage->state) {
  case 0:
    g_unk009c61fc = 0;
    stage->timer = 0.0f;
    stage->state = 1;
    stage->duration = 0.5f;
    break;
  case 1:
    g_unk009c61fc = 0;
    if (stage->timer >= stage->duration) {
      stage->timer = 0.0f;
      stage->state = 2;
      stage->duration = 0.5f;
    }
    break;
  case 2:
    g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    if (stage->timer >= stage->duration) {
      GameAudio_PlaySfx(0x3f, 0, 0, 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      stage->timer = 0.0f;
      stage->duration = 0.5f;
      stage->state = 3;
    }
    break;
  case 3:
    g_unk009c61fc = 0;
    if (stage->timer >= stage->duration) {
      stage->timer = 0.0f;
      stage->state = 4;
      stage->duration = 0.5f;
    }
    break;
  case 4:
    g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    if (stage->timer >= stage->duration) {
      GameAudio_PlaySfx(0x3f, 0, 0, 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      stage->timer = 0.0f;
      stage->duration = 0.5f;
      stage->state = 5;
    }
    break;
  case 5:
    g_unk009c61fc = 0;
    if (stage->timer >= stage->duration) {
      stage->timer = 0.0f;
      stage->state = 6;
      stage->duration = 0.5f;
    }
    break;
  case 6:
    g_unk009c61fc = 0;
    if (stage->timer >= stage->duration) {
      stage->timer = 0.0f;
      stage->state = 7;
      stage->duration = 0.5f;
    }
    break;
  case 7:
    g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    if (stage->timer >= stage->duration) {
      NextStatusStage((StatusPacket64 *)packet);
    }
    break;
  }
}

struct Unk47c860Panel {
  u8 pad0[0xe];
  u8 on; // 0xe
  u8 pad0f;
};
struct Unk47c860World {
  u8 pad0[0x2b04];
  Unk47c860Panel *panels; // 0x2b04
};
struct nuhspecial_s;
struct CHEATSYSTEM_s {
  CHEATENTRY_s *cheats;
};
struct Unk47be50Area {
  u8 pad0[0x86];
  i8 cheat; // 0x86
};
struct Unk47be50Packet {
  u8 pad0[0x20];
  Unk47be50Area *area; // 0x20
};
// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00960af4
extern CHEATSYSTEM_s *CheatSystem;
// GLOBAL: LEGOBATMAN 0x009cd76c
extern i16 g_unk009cd76c;
float NuFmod(float a, float b);
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                             f32 scale_z, u16 rotate_x, u16 rotate_y,
                             u16 rotate_z, nuhspecial_s *special,
                             i32 rotate_order);

// FUNCTION: LEGOBATMAN 0x0047be50
void FUN_0047be50(STATUS_STAGE_s *stage, Unk47be50Packet *packet, i32 current) {
  if (current == 0 || stage->state <= 0) {
    return;
  }
  f32 title_scale = 0.0f;
  f32 cheat_scale = 0.0f;
  f32 title_alpha = 0.0f;
  f32 cheat_alpha = 0.0f;
  f32 brick_scale = 1.0f;
  i32 title_angle = 0;
  i32 cheat_angle = 0;
  switch (stage->state) {
  case 1:
    brick_scale =
        1.0 - (NuSinApprox(0x4000 -
                           (i32)(stage->timer / stage->duration * -32768.0)) +
               1.0) *
                  0.5;
    title_angle = 0;
    cheat_angle = 0;
    cheat_alpha = 0.0f;
    cheat_scale = 0.0f;
    title_alpha = 0.0f;
    title_scale = 0.0f;
    break;
  case 2:
    cheat_alpha =
        1.0 - (NuSinApprox(0x4000 -
                           (i32)(stage->timer / stage->duration * -32768.0)) +
               1.0) *
                  0.5;
    cheat_angle = g_unk009c61fc;
    title_angle = 0;
    cheat_scale = cheat_alpha;
    title_alpha = 0.0f;
    title_scale = 0.0f;
    break;
  case 3:
    cheat_alpha = 1.0f;
    title_angle = 0;
    cheat_scale = 1.0f;
    cheat_angle = 0;
    title_alpha = 0.0f;
    title_scale = 0.0f;
    break;
  case 4:
    cheat_alpha = 1.0f;
    cheat_scale = 1.0f;
    title_alpha =
        1.0 - (NuSinApprox(0x4000 -
                           (i32)(stage->timer / stage->duration * -32768.0)) +
               1.0) *
                  0.5;
    cheat_angle = 0;
    title_angle = (u16)-g_unk009c61fc;
    title_scale = title_alpha;
    break;
  case 5:
    cheat_alpha = 1.0f;
    title_angle = 0;
    cheat_scale = 1.0f;
    cheat_angle = 0;
    title_alpha = 1.0f;
    title_scale = 1.0f;
    break;
  case 6:
    title_alpha = 1.0f;
    title_angle = 0;
    title_scale = 1.0f;
    cheat_angle = 0;
    cheat_alpha = 1.0f;
    cheat_scale = 1.0f;
    brick_scale =
        NuSinApprox((i32)(stage->timer / stage->duration * 32768.0)) * 0.25 +
        1.0;
    break;
  case 7:
    title_alpha =
        1.0 - (1.0 - (NuSinApprox(0x4000 - (i32)(stage->timer /
                                                 stage->duration * -32768.0)) +
                      1.0) *
                         0.5);
    cheat_angle = g_unk009c61fc;
    title_angle = (u16)-g_unk009c61fc;
    cheat_alpha = title_alpha;
    title_scale = title_alpha;
    cheat_scale = title_alpha;
    brick_scale = title_alpha;
    break;
  }
  FUN_0064c5d0(
      ((void **)TTab)[*CheatSystem->cheats[packet->area->cheat].cheat->text],
      cheat_angle, 0.0f, cheat_scale * g_unk00966b50, cheat_scale,
      ((u32)(cheat_alpha * 255.0) << 24) | ((u32)(u8)g_unk00ad1a08 << 16) |
          ((u32)(u8)g_unk00966b5c << 8) | (u8)g_unk00966b58,
      0);
  u16 rotation =
      (u16)(NuFmod(g_unk00a95ff0.time_elapsed, 4.0f) * 0.25 * 65536.0);
  DrawPanel3DObjectNoAlpha(
      0.0f, 0.0f, kPanelZ, brick_scale, brick_scale, brick_scale,
      (u16)(NuSinApprox(rotation * 2) * 1820.0), rotation, 0,
      (nuhspecial_s *)(((Unk47c860World *)WORLD)->panels + 180), 2);
  FUN_0064c5d0(((void **)TTab)[g_unk009cd76c], title_angle, 0.0f,
               title_scale * -g_unk00966b50, title_scale,
               ((u32)(title_alpha * 255.0) << 24) |
                   ((u32)(u8)g_unk00ad1a08 << 16) |
                   ((u32)(u8)g_unk00966b5c << 8) | (u8)g_unk00966b58,
               0);
}

struct Unk0047c3c0Obj {
  char pad0[0x28];
  u32 *total;
  char pad2c[0x90 - 0x2c];
  u32 f90;
  u32 f94;
};

// FUNCTION: LEGOBATMAN 0x0047c3c0
void FUN_0047c3c0(i32 unused, Unk0047c3c0Obj *obj) {
  IncreaseScore(obj->total, obj->f90 + obj->f94, 0);
  obj->f90 = 0;
  obj->f94 = 0;
  NextStatusStage((StatusPacket64 *)obj);
}

// GLOBAL: LEGOBATMAN 0x00ad1270
extern i32 g_unk00ad1270;
// GLOBAL: LEGOBATMAN 0x009c6230
i32 g_unk009c6230;

// FUNCTION: LEGOBATMAN 0x0047c410
void FUN_0047c410(STATUS_STAGE_s *stage, StatusPacket64 *packet, f32 dt) {
  switch (stage->state) {
  case 0:
    stage->timer = 0.0f;
    stage->state = 1;
    stage->duration = 1.5f;
    g_unk00ad1270 = 1;
    g_unk009c61fc = 0;
    break;
  case 1: {
    f32 previous = stage->timer;
    stage->timer += dt;
    g_unk00ad1270 = 1;
    if (previous <= 0.5f && stage->timer >= 0.5f) {
      if (packet->kind->type == 0x17 && packet->challenge == 3 ||
          packet->kind->type == 0x1a && packet->mission == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
    }
    if (stage->timer >= stage->duration) {
      stage->state = 2;
      if (packet->kind->type == 0x17 && packet->challenge == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else if (packet->kind->type == 0x1a && packet->mission == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
    }
    g_unk009c61fc += (u16)(dt * 65536.0 * 8.0);
    break;
  }
  case 2: {
    g_unk009c6230 = 0;
    g_unk009c61fc = 0;
    g_unk00ad1270 = 1;
    for (i32 i = 0; i < 2; i++) {
      u32 remaining = packet->remaining[i];
      if (remaining > 0) {
        i32 rate = 40;
        u32 threshold = 100;
        while (packet->remaining[i] >= threshold) {
          threshold *= 10;
          rate *= 10;
        }
        i32 amount = (i32)((f32)rate * dt);
        if ((u32)amount > remaining) {
          amount = remaining;
        } else if (amount < 1) {
          amount = 1;
        }
        packet->remaining[i] = remaining - amount;
        IncreaseScore(packet->score, amount, 0);
        if (packet->remaining[i] == 0) {
          g_unk009c6230++;
        }
      } else {
        g_unk009c6230++;
      }
    }
    PlaySfx("PickupCoin", 0);
    if (g_unk009c6230 == 2) {
      stage->state = 3;
      stage->timer = 0.0f;
      stage->duration = 1.0f;
      if (packet->collected[0] + packet->collected[1] == 0) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
        NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      } else {
        PlaySfx("Shop_BuyCheat", 0);
        NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      }
    }
    break;
  }
  case 3:
    stage->timer += dt;
    g_unk00ad1270 = 1;
    if (stage->timer >= stage->duration) {
      stage->timer = 0.0f;
      stage->state = 4;
      stage->duration = 0.5f;
    }
    break;
  case 4: {
    f32 now = stage->timer + dt;
    stage->timer = now;
    g_unk009c61fc += (u16)(dt * 65536.0 * 4.0);
    if (now >= stage->duration) {
      NextStatusStage(packet);
    }
    break;
  }
  }
}

struct Unk47c860Player {
  u32 pad0[10];
  u32 *total; // 0x28
  u32 pad2c[(0x90 - 0x2c) / 4];
  u32 score[2]; // 0x90
  u32 pad98[(0xb0 - 0x98) / 4];
  u8 flag[2]; // 0xb0
};

// GLOBAL: LEGOBATMAN 0x009437f0
extern f32 PANEL_COINX;
// GLOBAL: LEGOBATMAN 0x009437f4
extern f32 PANEL_COINY;
// GLOBAL: LEGOBATMAN 0x009437f8
extern f32 HudScoreX;
// GLOBAL: LEGOBATMAN 0x00943800
extern f32 PANEL_COINSCALE_END;
// GLOBAL: LEGOBATMAN 0x00943804
extern f32 HudScoreScale;
// GLOBAL: LEGOBATMAN 0x00965308
extern f32 g_unk00965308;
// GLOBAL: LEGOBATMAN 0x0096530c
extern f32 g_unk0096530c;
// GLOBAL: LEGOBATMAN 0x00965310
extern f32 g_unk00965310;
// GLOBAL: LEGOBATMAN 0x00ad7290
extern f32 text3d_width;
// GLOBAL: LEGOBATMAN 0x009cd910
i16 g_unk009cd910;

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
void Text_MakeScore(u32 score, char *text);

// FUNCTION: LEGOBATMAN 0x0047c860
void FUN_0047c860(STATUS_STAGE_s *stage, Unk47c860Player *packet, i32 current) {
  f32 players_scale = 0.0f;
  f32 total_scale = 0.0f;
  f32 total_ratio = 0.0f;
  f32 title_alpha = 1.0f;
  f32 y_offset = g_unk0094380c;
  u16 title_angle = 0;
  f32 players_y;
  f32 blend;
  i32 player;
  char text[8];
  if (current == 0) {
    return;
  }
  switch (stage->state) {
  case 0:
    title_alpha = 0.0f;
    break;
  case 1:
    if (stage->timer < 0.5f) {
      total_scale =
          1.0 - (NuSinApprox(0x4000 -
                             (i32)((stage->timer + stage->timer) * -32768.0)) +
                 1.0) *
                    0.5;
      title_angle = g_unk009c61fc;
      players_scale = 0.0f;
    } else if (stage->timer < 1.0f) {
      total_scale = 1.0f;
      players_scale =
          1.0 - (NuSinApprox(0x4000 -
                             (i32)(((stage->timer - 0.5) * 2.0) * -32768.0)) +
                 1.0) *
                    0.5;
      title_angle = 0;
    } else {
      total_scale = 1.0f;
      players_scale = 1.0f;
      title_angle = 0;
    }
    title_alpha = stage->timer;
    blend = stage->timer / stage->duration;
    blend = 1.0 - (NuSinApprox(0x4000 - (i32)(blend * -32768.0)) + 1.0) * 0.5;
    y_offset =
        (STATSPOSY - g_unk0094380c) * blend + g_unk0094380c + PANEL_COINY;
    break;
  case 2:
    title_angle = 0;
    y_offset = (STATSPOSY - g_unk0094380c) + g_unk0094380c + PANEL_COINY;
    players_scale = 1.0f;
    total_scale = 1.0f;
    break;
  case 3:
    title_angle = 0;
    y_offset = (STATSPOSY - g_unk0094380c) + g_unk0094380c + PANEL_COINY;
    players_scale = 1.0f;
    total_scale = 1.0f;
    total_ratio = stage->timer / stage->duration;
    break;
  case 4:
    title_angle = g_unk009c61fc;
    title_alpha = 1.0f - stage->timer;
    players_scale =
        1.0 -
        (NuSinApprox(0x4000 - (i32)((1.0f - stage->timer / stage->duration) *
                                    -32768.0)) +
         1.0) *
            0.5;
    total_scale = players_scale;
    blend = stage->timer / stage->duration;
    blend =
        1.0 -
        (NuSinApprox(0x4000 - (i32)((1.0f - blend) * -32768.0)) + 1.0) * 0.5;
    y_offset =
        (STATSPOSY - g_unk0094380c) * blend + g_unk0094380c + PANEL_COINY;
    break;
  }
  if (stage->state <= 0) {
    return;
  }
  players_y = y_offset - (f64)0.01f;
  for (player = 0; player < 2; player++) {
    f32 alpha;
    f32 coin_x;
    f32 text_x;
    u32 coins;
    i32 object_index;
    if (packet->flag[player] != 0) {
      alpha = 1.0f;
    } else {
      alpha = title_alpha * 0.25;
    }
    coins = packet->score[player];
    object_index = coins >= 10000  ? 0xbc
                   : coins >= 1000 ? 0xa2
                   : coins >= 100  ? 0x9a
                                   : 0x92;
    if (player == 0) {
      coin_x = -PANEL_COINX;
      text_x = -HudScoreX;
    } else {
      coin_x = PANEL_COINX;
      text_x = HudScoreX;
    }
    if (((Unk47c860World *)WORLD)->panels[object_index].on != 0) {
      DrawPanel3DObject(
          coin_x, y_offset - (f64)0.04f, 1.0f, PANEL_COINSCALE_END,
          PANEL_COINSCALE_END, PANEL_COINSCALE_END, 0, 0, 0,
          (nuhspecial_s *)&((Unk47c860World *)WORLD)->panels[object_index], 0,
          alpha);
    }
    Text_MakeScore(packet->score[player], text);
    FUN_0064c5d0(text, 0, (player != 0 ? 0.12f : -0.12f) + text_x, players_y,
                 HudScoreScale + (f64)0.13f,
                 PACK_COLOUR((u8)(alpha * 255.0), (u8)g_unk00ad1a08,
                             (u8)g_unk00966b5c, (u8)g_unk00966b58),
                 player != 0 ? 8 : 2);
  }
  if (stage->state == 3) {
    char total[32];
    f64 size;
    f32 grow;
    f32 shrink;
    f32 coin_scale;
    f32 coin_size;
    Text_MakeScore(*packet->total, total);
    size = g_unk00965308 * players_scale * total_scale * 1.5;
    grow = 1.0f + total_ratio * 0.5;
    grow = grow * size;
    shrink = 1.0f - total_ratio * 0.5;
    shrink = shrink * size;
    Text3DEx(total, 0.0f, 0.0f, 1.0f, shrink, shrink, shrink, 0,
             (u8)g_unk00966b58, (u8)g_unk00966b5c, (u8)g_unk00ad1a08,
             (u8)(i32)((1.0f - total_ratio) * 128.0));
    Text3DEx(total, 0.0f, 0.0f, 1.0f, grow, grow, grow, 0, (u8)g_unk00966b58,
             (u8)g_unk00966b5c, (u8)g_unk00ad1a08,
             (u8)(i32)((1.0f - total_ratio) * 128.0));
    coin_scale = total_scale * 1.5;
    coin_size =
        g_unk0096530c * coin_scale * NuSinApprox((i32)(title_alpha * 16384.0));
    if (((Unk47c860World *)WORLD)->panels[(*(i32 *)&g_unk00965318)].on != 0) {
      DrawPanel3DObject(-(text3d_width * 0.5) - coin_scale * g_unk00965310,
                        0.0f, 1.0f, coin_size, coin_size, coin_size, 0, 0, 0,
                        (nuhspecial_s *)&((Unk47c860World *)WORLD)
                            ->panels[(*(i32 *)&g_unk00965318)],
                        0, 1.0f);
    }
    if (((Unk47c860World *)WORLD)->panels[g_unk0096531c].on != 0) {
      DrawPanel3DObject(
          coin_scale * g_unk00965310 + text3d_width * 0.5, 0.0f, 1.0f,
          coin_size, coin_size, coin_size, 0, 0, 0,
          (nuhspecial_s *)&((Unk47c860World *)WORLD)->panels[g_unk0096531c], 0,
          1.0f);
    }
  } else {
    CoinTotal_Draw(*packet->total, 0.0f, total_scale * 1.5, 1, title_alpha,
                   g_unk00966b58, g_unk00966b5c, g_unk00ad1a08);
  }
  if (title_alpha < 0.0f) {
    title_alpha = 0.0f;
  } else if (title_alpha > 1.0f) {
    title_alpha = 1.0f;
  }
  FUN_0064c5d0(((void **)TTab)[g_unk009cd910], title_angle, 0.0f,
               total_scale * g_unk00966b50, total_scale,
               PACK_COLOUR((u32)(title_alpha * 255.0), (u8)g_unk00ad1a08,
                           (u8)g_unk00966b5c, (u8)g_unk00966b58),
               0);
}

// FUNCTION: LEGOBATMAN 0x0047d280
void FUN_0047d280(i32 unused, StatusPacket64 *packet) {
  if (((u8 *)Game_)[0x7bd6] <= 0x3c) {
    NextStatusStage(packet);
  }
}

struct Unk47d2a0Packet {
  u8 pad0[0x28];
  u32 *total; // 0x28
  u8 pad2c[0xbc - 0x2c];
  u8 flags; // 0xbc
  u8 padbd[0xcc - 0xbd];
  u8 displayed; // 0xcc
  u8 padcd[0x140 - 0xcd];
  i16 messages[1]; // 0x140
};
void Text_MakeScore(u32 score, char *text);

// FUNCTION: LEGOBATMAN 0x0047d2a0
void FUN_0047d2a0(STATUS_STAGE_s *stage, Unk47d2a0Packet *packet, f32 elapsed) {
  f32 previous = stage->timer;
  char text[256];
  nuvec_s position;
  f32 accumulated = elapsed + stage->timer;
  stage->timer = accumulated;
  switch (stage->state) {
  case 0:
    g_unk009c61fc = 0;
    stage->timer = g_unk00ad1278 = 0.0f;
    stage->state = 1;
    stage->duration = 0.5f;
    break;
  case 1:
    g_unk009c61fc = 0;
    if (stage->duration <= accumulated) {
      stage->timer = 0.0f;
      stage->state = 2;
      stage->duration = 0.5f;
    }
    break;
  case 2:
    g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    if (stage->duration <= accumulated) {
      GameAudio_PlaySfx(0x3f, 0, 0, 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      stage->timer = 0.0f;
      stage->duration = 0.5f;
      stage->state = 3;
    }
    break;
  case 3:
    g_unk009c61fc = 0;
    if (stage->duration <= accumulated) {
      stage->timer = 0.0f;
      stage->state = 4;
      stage->duration = 0.5f;
    }
    break;
  case 4:
    g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    if (stage->duration <= accumulated) {
      stage->timer = 0.0f;
      stage->state = 5;
      stage->duration = 0.5f;
    }
    break;
  case 5:
    g_unk009c61fc = 0;
    if (stage->duration <= accumulated) {
      stage->timer = 0.0f;
      stage->state = 6;
      stage->duration = 2.5f;
    }
    break;
  case 6:
    g_unk009c61fc = 0;
    if (stage->duration <= accumulated) {
      if (packet->displayed < ((u8 *)Game_)[0x7bd6]) {
        stage->timer = 0.0f;
        stage->duration = 2.5f;
        stage->state = 6;
      } else {
        stage->timer = 0.0f;
        stage->duration = 0.5f;
        stage->state = 7;
      }
    } else if (previous == 0.0f) {
      i16 message_id;
      char *message;
      GameAudio_PlaySfx(0x3f, 0, 0, 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      packet->displayed++;
      position.x = 0.0f;
      position.y = 0.0375f;
      position.z = 1.0f;
      message_id = packet->messages[packet->displayed];
      if (message_id == g_unk009cd6ec || message_id == g_unk009cd6f0) {
        NuStrCpy(text, (char *)((void **)TTab)[message_id]);
        NuStrCat(text, " - ");
        NuStrCat(text, (char *)((void **)TTab)[(packet->flags & 0x40) != 0
                                                   ? g_unk009cd8dc
                                                   : g_unk009cd8d8]);
        message = text;
      } else {
        message = (char *)((void **)TTab)[message_id];
      }
      AddGameMessage(message, &position, 0.7f, &position, 0.7f, 255, 0, 127,
                     0x4020, 2.0f);
      if (packet->displayed > 60) {
        IncreaseScore(packet->total, 100000, 0);
        CoinTotalScale = 1.5f;
        PlaySfx("Shop_BuyCheat", 0);
        Text_MakeScore(100000, text);
        AddFancyMessage(text, 0.0f, -STATSPOSY, 0.5f, 1.25f, 0, 0);
      }
    }
    break;
  case 7:
    g_unk009c61fc = 0;
    if (stage->duration <= accumulated) {
      stage->state = 8;
      stage->timer = 0.0f;
      stage->duration = 0.5f;
    }
  case 8:
    g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    if (stage->timer >= stage->duration) {
      NextStatusStage((StatusPacket64 *)packet);
    }
    break;
  }
}

struct Unk47d990Packet {
  u8 pad0[0x28];
  i32 *total; // 0x28
  u8 pad2c[0xa0];
  u8 displayed; // 0xcc
};
// GLOBAL: LEGOBATMAN 0x009cd7a4
extern i16 g_unk009cd7a4;
// GLOBAL: LEGOBATMAN 0x009cd7a8
extern i16 g_unk009cd7a8;
// GLOBAL: LEGOBATMAN 0x00ab0930
extern i32 GOLDBRICKPOINTS;
void FUN_0064c930(i32 current, i32 total, f32 x, f32 y, u16 angle, f32 scale,
                  u32 colour, f32 animation, f32 animation_duration);

// FUNCTION: LEGOBATMAN 0x0047d990
void FUN_0047d990(STATUS_STAGE_s *stage, Unk47d990Packet *packet, i32 current) {
  if (current == 0 || stage->state <= 0) {
    return;
  }
  f32 brick_scale = 0.0f;
  f32 count_scale = 0.0f;
  f32 title_scale = 0.0f;
  f32 count_alpha = 0.0f;
  f32 title_alpha = 0.0f;
  i32 count_angle = 0;
  i32 title_angle = 0;
  switch (stage->state) {
  case 1:
    brick_scale =
        1.0 - (NuSinApprox(0x4000 -
                           (i32)(stage->timer / stage->duration * -32768.0)) +
               1.0) *
                  0.5;
    count_angle = 0;
    title_angle = 0;
    title_alpha = 0.0f;
    title_scale = 0.0f;
    count_alpha = 0.0f;
    count_scale = 0.0f;
    break;
  case 2:
    brick_scale = 1.0f;
    title_alpha =
        1.0 - (NuSinApprox(0x4000 -
                           (i32)(stage->timer / stage->duration * -32768.0)) +
               1.0) *
                  0.5;
    title_angle = g_unk009c61fc;
    count_angle = 0;
    title_scale = title_alpha;
    count_alpha = 0.0f;
    count_scale = 0.0f;
    break;
  case 3:
    brick_scale = 1.0f;
    count_angle = 0;
    title_alpha = 1.0f;
    title_angle = 0;
    title_scale = 1.0f;
    count_alpha = 0.0f;
    count_scale = 0.0f;
    break;
  case 4:
    brick_scale = 1.0f;
    title_alpha = 1.0f;
    title_scale = 1.0f;
    count_alpha =
        1.0 - (NuSinApprox(0x4000 -
                           (i32)(stage->timer / stage->duration * -32768.0)) +
               1.0) *
                  0.5;
    title_angle = 0;
    count_angle = (u16)-g_unk009c61fc;
    count_scale = count_alpha;
    break;
  case 5:
    brick_scale = 1.0f;
    count_angle = 0;
    title_alpha = 1.0f;
    title_angle = 0;
    title_scale = 1.0f;
    count_alpha = 1.0f;
    count_scale = 1.0f;
    break;
  case 6:
  case 7:
    title_alpha = 1.0f;
    count_angle = 0;
    title_scale = 1.0f;
    title_angle = 0;
    count_alpha = 1.0f;
    count_scale = 1.0f;
    if (stage->timer < 0.5f) {
      brick_scale =
          NuSinApprox((i32)(stage->timer / 0.5f * 32768.0)) * 0.25 + 1.0;
    } else {
      brick_scale = 1.0f;
    }
    break;
  case 8:
    count_alpha =
        1.0 - (1.0 - (NuSinApprox(0x4000 - (i32)(stage->timer /
                                                 stage->duration * -32768.0)) +
                      1.0) *
                         0.5);
    title_angle = g_unk009c61fc;
    count_angle = (u16)-g_unk009c61fc;
    title_alpha = count_alpha;
    count_scale = count_alpha;
    title_scale = count_alpha;
    brick_scale = count_alpha;
    break;
  }
  i32 displayed = packet->displayed;
  if (displayed > 1) {
    FUN_0064c5d0(((void **)TTab)[g_unk009cd7a8], title_angle, 0.0f,
                 title_scale * g_unk00966b50, title_scale,
                 ((u32)(title_alpha * 255.0) << 24) | 0xc8ff, 0);
  } else {
    FUN_0064c5d0(((void **)TTab)[g_unk009cd7a4], title_angle, 0.0f,
                 title_scale * g_unk00966b50, title_scale,
                 ((u32)(title_alpha * 255.0) << 24) | 0xc8ff, 0);
  }
  u16 rotation =
      (u16)(NuFmod(g_unk00a95ff0.time_elapsed, 4.0f) * 0.25 * 65536.0);
  DrawPanel3DObjectNoAlpha(
      0.0f, 0.0f, 1.0f, brick_scale, brick_scale, brick_scale,
      (u16)(NuSinApprox(rotation * 2) * 1820.0), rotation, 0,
      (nuhspecial_s *)(((Unk47c860World *)WORLD)->panels + 181), 2);
  if (stage->state == 6 && stage->timer < 1.0f) {
    FUN_0064c930(displayed, GOLDBRICKPOINTS, 0.0f, -g_unk00966b50 * count_scale,
                 count_angle, count_scale, 0xbf00c8ff, stage->timer, 1.0f);
  } else {
    FUN_0064c930(displayed, GOLDBRICKPOINTS, 0.0f, -g_unk00966b50 * count_scale,
                 count_angle, count_scale,
                 ((u32)(count_alpha * 255.0) << 24) | 0xc8ff, 0.0f, 0.0f);
  }
  if (((u8 *)Game_)[0x7bd6] > 0x3c) {
    static const f32 phase = 1.0f;
    CoinTotal_Draw(*packet->total,
                   (STATSPOSY - g_unk0094380c) * title_alpha + g_unk0094380c,
                   CoinTotalScale, 1, phase, 0xff, 0xbf, 0);
  }
}

#include "../gameapi/gamepads_unk.h"
struct Unk47e030Area {
  u8 pad0[0x7c];
  u8 flags; // 0x7c
};
struct Unk47e030Packet {
  u8 pad0[0x20];
  Unk47e030Area *area; // 0x20
  u8 pad24[0xb0 - 0x24];
  u8 active[2]; // 0xb0
  u8 challenge; // 0xb2
  u8 mission;   // 0xb3
  u8 padb4[0xbc - 0xb4];
  u32 flags; // 0xbc
  u8 padc0[0xc8 - 0xc0];
  u8 choice; // 0xc8
  u8 padc9[0x12a - 0xc9];
  i16 next_area; // 0x12a
};
struct Unk47e030Save {
  u8 complete;
  u8 pad1[11];
};

// GLOBAL: LEGOBATMAN 0x0095f740
extern i32 GAMEPAD_DUP;
// GLOBAL: LEGOBATMAN 0x0095f744
extern i32 GAMEPAD_DDOWN;
// GLOBAL: LEGOBATMAN 0x0095f778
extern i32 g_unk0095f778;
// GLOBAL: LEGOBATMAN 0x00ad1884
extern i32 g_unk00ad1884;

// FUNCTION: LEGOBATMAN 0x0047e030
void FUN_0047e030(STATUS_STAGE_s *ctx, Unk47e030Packet *packet, f32 elapsed) {
  i32 selected = 0;
  i32 moved_up = 0;
  i32 moved_down = 0;
  if (ctx->state == 0) {
    ctx->timer = elapsed + ctx->timer;
    g_unk00ad1270 = 1;
    if (ctx->timer >= 0.5f) {
      for (i32 i = 0;
           i < 2 && selected == 0 && moved_up == 0 && moved_down == 0; i++) {
        GAMEPAD_s *pad = &GamePad[i];
        if (packet->active[i] != 0) {
          if (pad->buttons_pressed & ((u32)g_unk0095f778)) {
            selected = 1;
          } else if ((!(packet->flags & 0x40) && (packet->flags & 8) &&
                      (packet->next_area == -1 ||
                       (packet->area->flags & 2) != 0 ||
                       ((Unk47e030Save *)(((u8 *)Game_) +
                                          0x77da))[packet->next_area]
                               .complete != 0)) ||
                     (packet->flags & 0x100) || packet->challenge != 0 ||
                     packet->mission != 0) {
            if (g_unk00ad1884 > 0 && ((pad->left_pressed & GAMEPAD_DUP) ||
                                      (pad->buttons_pressed & GAMEPAD_DUP))) {
              GameAudio_PlaySfx(0x42, NULL, 0, 0);
              g_unk00ad1884--;
              moved_up = 1;
            } else if (g_unk00ad1884 < 1 &&
                       ((pad->left_pressed & GAMEPAD_DDOWN) ||
                        (pad->buttons_pressed & GAMEPAD_DDOWN))) {
              GameAudio_PlaySfx(0x42, NULL, 0, 0);
              g_unk00ad1884++;
              moved_down = 1;
            }
          }
        }
      }
      if (selected != 0) {
        if ((packet->flags & 8) && packet->next_area != -1 &&
            !(packet->area->flags & 2) &&
            ((Unk47e030Save *)(((u8 *)Game_) + 0x77da))[packet->next_area]
                    .complete == 0) {
          packet->choice = 1;
        } else {
          packet->choice = (u8)g_unk00ad1884;
        }
        GameAudio_PlaySfx(0x43, NULL, 0, 0);
        ctx->timer = 0.0f;
        ctx->state = 1;
        ctx->duration = 0.5f;
      }
    }
  } else if (ctx->state == 1) {
    f32 t = elapsed + ctx->timer;
    ctx->timer = t;
    if (ctx->timer > ctx->duration) {
      NextStatusStage((StatusPacket64 *)packet);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0047e300
void FUN_0047e300(STATUS_STAGE_s *ctx, Unk47e300Player *player, i32 active) {
  f32 x;
  f32 y;
  if (active == 0) {
    return;
  }
  switch (ctx->state) {
  case -1:
    break;
  case 0:
    if (ctx->timer < 0.5f) {
      x = NuSinApprox((i32)(ctx->timer * 2.0f * 16384.0));
      FUN_0064f500((StatusPacket64 *)player, 0, x);
    } else {
      static const f32 full_scale = 1.0f;
      x = full_scale;
      FUN_0064f500((StatusPacket64 *)player, 1, x);
      DrawPlayerIconPrompts(player->prompt0, g_unk009cd8bc, 1.0f, -1, -1, -1,
                            -1, player->prompt1, g_unk009cd8bc, 1.0f, -1, -1,
                            -1, -1);
    }
    y = NuSinApprox((i32)(x * 16384.0));
    if (x > 0.0f ? 1 : 0) {
      g_unk00ad1280 = 0.0f;
      y = (f32)(y * (f64)0.2f);
      g_unk00ad1274 = ((u8 *)Game_)[player->chr->index * 12 + 0x77dd];
      FUN_0064e8a0(-0.62f, -0.65f, 1.1f, y, y,
                   ((u8 *)Game_)[player->chr->index * 12 + 0x77dd],
                   (StatusPacket64 *)player, 0.0f);
      FUN_00650790(0.65f, -0.65f, 1.1f, y, y,
                   ((u8 *)Game_)[g_unk00ad12b4 + 0x7bdc], player, 0.0f,
                   g_unk00ad12b4);
      CoinTotal_Draw(*player->total,
                     (STATSPOSY - g_unk0094380c) + g_unk0094380c, 1.0f, 1, x,
                     g_unk00966b58, g_unk00966b5c, g_unk00ad1a08);
    }
    break;
  case 1:
  case 2:
    x = 1.0f - NuSinApprox((i32)(ctx->timer / ctx->duration * 16384.0));
    FUN_0064f500((StatusPacket64 *)player, 0, x);
    y = NuSinApprox((i32)(x * 16384.0));
    if (x > 0.0f ? 1 : 0) {
      y = (f32)(y * (f64)0.2f);
      g_unk00ad1274 = ((u8 *)Game_)[player->chr->index * 12 + 0x77dd];
      FUN_0064e8a0(-0.62f, -0.65f, 1.1f, y, y,
                   ((u8 *)Game_)[player->chr->index * 12 + 0x77dd],
                   (StatusPacket64 *)player, 0.0f);
      FUN_00650790(0.65f, -0.65f, 1.1f, y, y,
                   ((u8 *)Game_)[g_unk00ad12b4 + 0x7bdc], player, 0.0f,
                   g_unk00ad12b4);
      CoinTotal_Draw(*player->total,
                     (STATSPOSY - g_unk0094380c) + g_unk0094380c, 1.0f, 1, x,
                     g_unk00966b58, g_unk00966b5c, g_unk00ad1a08);
    }
    break;
  default:
    return;
  }
}
