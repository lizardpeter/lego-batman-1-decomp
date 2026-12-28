// gameapi/specialmove_unk.cpp: SpecialMove_* (Mac); file name unproven.

#include "specialmove_unk_api.h"

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/numath_includes_vars.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "characters_unk_vars.h"
#include "contextopponent_unk.h"
#include "gameapi_types.h"
#include <string.h>

#include "../batman/creaturecrate_unk_api.h"
#include "../batman/players_unk_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/numath/nufloat_unk_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "gameliball_api.h"
#include "apiobject_unk_api.h"
#include "characters_unk_api.h"
#include "gamelib/terrain_api.h"
#include "gamepads_unk_api.h"
#include "gizmoblowups_unk_api.h"
#include "playeritems_unk_api.h"
#include "scoremultiplier_unk_api.h"
#include "terrain_unk_api.h"
#include "unk_00639330_api.h"
#include "utilities_unk_api.h"
#include "../batman/gamecharacterdata_s.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0062ddd0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0062de70
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0062de80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// 0x9c bytes per special move (fields as SpecialMoves_Configure parses them).
struct SPECIALMOVE_s {
  i16 attacker_action;       // 0x00
  i16 victim_action;         // 0x02
  i16 attacker_move_action;  // 0x04
  i16 victim_move_action;    // 0x06
  u32 attacker_bits[11];     // 0x08
  u32 victim_bits[11];       // 0x34
  f32 attacker_speed_x;      // 0x60
  f32 attacker_speed_z;      // 0x64
  f32 victim_speed_x;        // 0x68
  f32 victim_speed_z;        // 0x6c
  f32 distance_apart;        // 0x70
  u16 flags;                 // 0x74
  u8 percent_chance;         // 0x76
  u8 layer_bits;             // 0x77
  u8 start_attacker_trans_x; // 0x78
  u8 end_attacker_trans_x;   // 0x79
  u8 start_attacker_trans_z; // 0x7a
  u8 end_attacker_trans_z;   // 0x7b
  u8 start_victim_trans_x;   // 0x7c
  u8 end_victim_trans_x;     // 0x7d
  u8 start_victim_trans_z;   // 0x7e
  u8 end_victim_trans_z;     // 0x7f
  u8 b80;
  u8 b81;
  u8 start_attacker_rot_y; // 0x82
  u8 end_attacker_rot_y;   // 0x83
  i32 d84;
  i32 attacker_rot_dist_y; // 0x88
  i16 sfx;                 // 0x8c
  i16 sfx_delay;           // 0x8e
  f32 min_duration;        // 0x90
  f32 max_duration;        // 0x94
  i8 next_phase;           // 0x98, -1 = single phase
  u8 fps;                  // 0x99
  u8 kill_victim_frame;    // 0x9a
  u8 doomed_sfx;           // 0x9b
};

// GLOBAL: LEGOBATMAN 0x00acd800
static SPECIALMOVE_s *SpecialMoves;

// GLOBAL: LEGOBATMAN 0x00960528
extern i32 LEGOCONTEXT_SPECIALMOVE;

// GLOBAL: LEGOBATMAN 0x0096052c
extern i32 LEGOCONTEXT_SPECIALMOVE2;

// FUNCTION: LEGOBATMAN 0x0062dea0
i32 SpecialMove_HasNextPhase(GameObject_s *object) {
  if (LEGOCONTEXT_SPECIALMOVE != -1 &&
      object->b9db == LEGOCONTEXT_SPECIALMOVE &&
      SpecialMoves[object->special_move].next_phase > 0)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062dee0
i32 SpecialMove_IsInMultiPhase(GameObject_s *object) {
  if (object != 0 &&
      (object->b9db == LEGOCONTEXT_SPECIALMOVE ||
       object->b9db == LEGOCONTEXT_SPECIALMOVE2) &&
      object->special_move != -1 &&
      SpecialMoves[object->special_move].next_phase != -1)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062df30
void SpecialMove_AdjustLayerBits(GameObject_s *object, u32 &bits) {
  if (object == 0)
    return;
  if ((LEGOCONTEXT_SPECIALMOVE != -1 &&
       object->b9db == LEGOCONTEXT_SPECIALMOVE) ||
      (LEGOCONTEXT_SPECIALMOVE2 != -1 &&
       object->b9db == LEGOCONTEXT_SPECIALMOVE2))
    bits |= SpecialMoves[object->special_move].layer_bits;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_specialmove_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct GAMECHARACTERDATA_s;

// FUNCTION: LEGOBATMAN 0x0062df90
static void SpecialMove_ConfigParticipant(NUFPAR *parser, u32 *bits,
                                          i16 *action, i16 *move_action) {
  iptr character = -1;
  i32 variant = -1;
  u8 except = 0;
  u8 all = 0;
  u8 girls = 0;
  u8 boys = girls;
  i32 i;
  while (NuFParGetWord(parser)) {
    if (NuStrICmp(parser->word_buf, "except") == 0) {
      except = 1;
    } else if (NuStrICmp(parser->word_buf, "character") == 0) {
      if (NuFParGetWord(parser))
        character = CharIDFromName(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "variant") == 0) {
      if (NuFParGetWord(parser))
        variant = CharVariant_Find(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "moveaction") == 0) {
      if (NuFParGetWord(parser))
        *move_action = ActionFromName(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "action") == 0) {
      if (NuFParGetWord(parser))
        *action = ActionFromName(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "all") == 0) {
      all = 1;
    } else if (NuStrICmp(parser->word_buf, "All_Girls") == 0) {
      girls = 1;
    } else if (NuStrICmp(parser->word_buf, "All_Boys") == 0) {
      boys = 1;
    }
  }
  if (all) {
    for (i = 0; i < 10; i++)
      bits[i] = (u32)-1;
  }
  if (girls) {
    GAMECHARACTERDATA_s *g = ((GAMECHARACTERDATA_s *)GCDataList);
    for (i = 0; i < CHARCOUNT; i++, g++) {
      if (g->flags13c & 0x20000) {
        if (except)
          bits[i / 32] &= ~(1 << (i % 32));
        else
          bits[i / 32] |= (1 << (i % 32));
      }
    }
  }
  if (boys) {
    GAMECHARACTERDATA_s *g = ((GAMECHARACTERDATA_s *)GCDataList);
    for (i = 0; i < CHARCOUNT; i++, g++) {
      if (!(g->flags13c & 0x20000)) {
        if (except)
          bits[i / 32] &= ~(1 << (i % 32));
        else
          bits[i / 32] |= (1 << (i % 32));
      }
    }
  }
  if (character != -1) {
    if (except)
      bits[character / 32] &= ~(1 << (character % 32));
    else
      bits[character / 32] |= (1 << (character % 32));
  }
  if (variant != -1) {
    GAMECHARACTERDATA_s *g = ((GAMECHARACTERDATA_s *)GCDataList);
    for (i = 0; i < CHARCOUNT; i++, g++) {
      if (g->weapon22b == variant) {
        if (except)
          bits[i / 32] &= ~(1 << (i % 32));
        else
          bits[i / 32] |= (1 << (i % 32));
      }
    }
  }
}

void Unk_0062ddc0(void);

struct SPECIALMOVEFIXUP_s {
  char *name; // 0x00
  u16 *id;    // 0x04
};

// GLOBAL: LEGOBATMAN 0x00acd804
static i32 SpecialMoveCount;

// FUNCTION: LEGOBATMAN 0x0062e360
void SpecialMoves_Configure(char *filename, variptr_u *buffer,
                            variptr_u *buffer_end, SPECIALMOVEFIXUP_s *fixup) {
  SPECIALMOVE_s *move;
  u16 *id;
  NUFPAR *parser;
  i32 i;
  i32 done;
  SpecialMoves = 0;
  SpecialMoveCount = 0;
  parser = NuFParCreate(filename);
  if (parser == 0) {
    ((void (*)(char *))Unk_0062ddc0)(filename);
    return;
  }
  buffer->addr = (buffer->addr + 3) & ~3;
  SpecialMoves = (SPECIALMOVE_s *)buffer->void_ptr;
  while (NuFParGetLine(parser)) {
    if (!NuFParGetWord(parser) ||
        NuStrICmp(parser->word_buf, "specialmove_start") != 0)
      continue;
    move = &SpecialMoves[SpecialMoveCount];
    memset(move->attacker_bits, 0, 7 * sizeof(u32));
    move->attacker_action = -1;
    move->victim_action = -1;
    move->attacker_move_action = -1;
    move->victim_move_action = -1;
    memset(move->victim_bits, 0, 7 * sizeof(u32));
    move->flags = 0;
    move->distance_apart = 0.0f;
    move->end_attacker_trans_x = 0xff;
    move->attacker_speed_x = 0.0f;
    move->end_attacker_trans_z = 0xff;
    move->attacker_speed_z = 0.0f;
    move->start_attacker_trans_x = 0;
    move->victim_speed_x = 0.0f;
    move->start_attacker_trans_z = 0;
    move->victim_speed_z = 0.0f;
    move->end_victim_trans_x = 0xff;
    move->min_duration = 0.0f;
    move->end_victim_trans_z = 0xff;
    move->max_duration = 8.0f;
    move->sfx_delay = 0;
    move->sfx = -1;
    move->next_phase = -1;
    move->fps = 0;
    move->kill_victim_frame = 0xff;
    move->doomed_sfx = 0xff;
    move->layer_bits = 0;
    move->b80 = 0;
    move->b81 = 0xff;
    move->start_attacker_rot_y = 0;
    move->end_attacker_rot_y = 0xff;
    move->d84 = 0;
    move->attacker_rot_dist_y = 0;
    id = 0;
    done = 0;
    move->percent_chance = 100;
    while (!done && NuFParGetLine(parser) && NuFParGetWord(parser)) {
      if (NuStrICmp(parser->word_buf, "specialmove_end") == 0) {
        u8 attacker = 0;
        u8 victim = 0;
        for (i = 0; i < 7; i++) {
          if (move->attacker_bits[i])
            attacker = 1;
          if (move->victim_bits[i])
            victim = 1;
          if (attacker && victim)
            break;
        }
        if (attacker && move->attacker_action != -1 && victim &&
            move->victim_action != -1) {
          if (id)
            *id = SpecialMoveCount;
          SpecialMoveCount++;
        }
        done = 1;
      } else if (NuStrICmp(parser->word_buf, "attacker") == 0) {
        SpecialMove_ConfigParticipant(parser, move->attacker_bits,
                                      &move->attacker_action,
                                      &move->attacker_move_action);
      } else if (NuStrICmp(parser->word_buf, "victim") == 0) {
        SpecialMove_ConfigParticipant(parser, move->victim_bits,
                                      &move->victim_action,
                                      &move->victim_move_action);
      } else if (NuStrICmp(parser->word_buf, "distance_apart") == 0) {
        move->distance_apart = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "kill_victim_at_end") == 0) {
        move->flags |= 2;
      } else if (NuStrICmp(parser->word_buf, "kill_victim_at_release") == 0) {
        move->flags |= 4;
      } else if (NuStrICmp(parser->word_buf, "flash_victim_at_attack_end") ==
                 0) {
        move->flags |= 8;
      } else if (NuStrICmp(parser->word_buf, "throw_kill_parts_up") == 0) {
        move->flags |= 0x10;
      } else if (NuStrICmp(parser->word_buf, "can_always_do") == 0) {
        move->flags |= 1;
      } else if (NuStrICmp(parser->word_buf, "can_use_on_boss") == 0) {
        move->flags |= 0x1000;
      } else if (NuStrICmp(parser->word_buf, "victim_ignores_attacks") == 0) {
        move->flags |= 0x20;
      } else if (NuStrICmp(parser->word_buf, "last_opponent_only") == 0) {
        move->flags |= 0x40;
      } else if (NuStrICmp(parser->word_buf, "stun_victim_at_end") == 0) {
        move->flags |= 0x80;
      } else if (NuStrICmp(parser->word_buf, "ai_only") == 0) {
        move->flags |= 0x800;
      } else if (NuStrICmp(parser->word_buf, "attacker_speed_x") == 0) {
        move->attacker_speed_x = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "attacker_speed_z") == 0) {
        move->attacker_speed_z = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "victim_speed_x") == 0) {
        move->victim_speed_x = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "victim_speed_z") == 0) {
        move->victim_speed_z = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "start_victim_trans_x") == 0) {
        move->start_victim_trans_x = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_victim_trans_x") == 0) {
        move->end_victim_trans_x = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_victim_trans_z") == 0) {
        move->start_victim_trans_z = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_victim_trans_z") == 0) {
        move->end_victim_trans_z = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_victim_trans") == 0) {
        move->start_victim_trans_z = move->start_victim_trans_x =
            NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_victim_trans") == 0) {
        move->end_victim_trans_z = move->end_victim_trans_x =
            NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_attacker_trans_x") == 0) {
        move->start_attacker_trans_x = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_attacker_trans_x") == 0) {
        move->end_attacker_trans_x = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_attacker_trans_z") == 0) {
        move->start_attacker_trans_z = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_attacker_trans_z") == 0) {
        move->end_attacker_trans_z = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_attacker_trans") == 0) {
        move->start_attacker_trans_z = move->start_attacker_trans_x =
            NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_attacker_trans") == 0) {
        move->end_attacker_trans_z = move->end_attacker_trans_x =
            NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "percent_chance") == 0) {
        move->percent_chance = NuFParGetInt(parser);
        if (move->percent_chance > 100)
          move->percent_chance = 100;
      } else if (NuStrICmp(parser->word_buf, "sfx") == 0) {
        if (NuFParGetWord(parser))
          move->sfx = GetSfxId(parser->word_buf);
        else
          move->sfx = 1;
      } else if (NuStrICmp(parser->word_buf, "sfx_delay") == 0 &&
                 NuFParGetWord(parser)) {
        move->sfx_delay = (i32)(NuAToF(parser->word_buf) * 100.0);
      } else if (NuStrICmp(parser->word_buf, "doomed_sfx") == 0 &&
                 NuFParGetWord(parser)) {
        move->doomed_sfx = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "name") == 0 &&
                 NuFParGetWord(parser)) {
        for (i = 0; fixup && fixup[i].name; i++) {
          if (NuStrICmp(fixup[i].name, parser->word_buf) == 0) {
            id = fixup[i].id;
            break;
          }
        }
      } else if (NuStrICmp(parser->word_buf, "button") == 0) {
        if (NuFParGetWord(parser)) {
          if (NuStrICmp(parser->word_buf, "special") == 0)
            move->flags |= 0x200;
          else if (NuStrICmp(parser->word_buf, "auto") == 0)
            move->flags |= 0x400;
        }
      } else if (NuStrICmp(parser->word_buf, "phase") == 0 &&
                 NuFParGetWord(parser)) {
        move->next_phase = NuAToI(parser->word_buf) - 1;
      } else if (NuStrICmp(parser->word_buf, "min_duration") == 0 &&
                 NuFParGetWord(parser)) {
        move->min_duration = NuAToF(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "max_duration") == 0 &&
                 NuFParGetWord(parser)) {
        move->max_duration = NuAToF(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "fps") == 0 &&
                 NuFParGetWord(parser)) {
        move->fps = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "kill_victim_frame") == 0 &&
                 NuFParGetWord(parser)) {
        move->kill_victim_frame = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "extra_layer") == 0 &&
                 NuFParGetWord(parser)) {
        move->layer_bits |= 1 << NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "start_attacker_rot_y") == 0 &&
                 NuFParGetWord(parser)) {
        move->start_attacker_rot_y = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "end_attacker_rot_y") == 0 &&
                 NuFParGetWord(parser)) {
        move->end_attacker_rot_y = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "attacker_rot_dist_y") == 0 &&
                 NuFParGetWord(parser)) {
        move->attacker_rot_dist_y = (NuAToI(parser->word_buf) << 16) / 360;
      }
    }
    if (move->end_attacker_trans_x != -1 &&
        move->end_attacker_trans_x < move->start_attacker_trans_x) {
      u8 t = move->end_attacker_trans_x;
      move->end_attacker_trans_x = move->start_attacker_trans_x;
      move->start_attacker_trans_x = t;
    }
    if (move->end_attacker_trans_z != -1 &&
        move->end_attacker_trans_z < move->start_attacker_trans_z) {
      u8 t = move->end_attacker_trans_z;
      move->end_attacker_trans_z = move->start_attacker_trans_z;
      move->start_attacker_trans_z = t;
    }
    if (move->end_victim_trans_x != -1 &&
        move->end_victim_trans_x < move->start_victim_trans_x) {
      u8 t = move->end_victim_trans_x;
      move->end_victim_trans_x = move->start_victim_trans_x;
      move->start_victim_trans_x = t;
    }
    if (move->end_victim_trans_z != -1 &&
        move->end_victim_trans_z < move->start_victim_trans_z) {
      u8 t = move->end_victim_trans_z;
      move->end_victim_trans_z = move->start_victim_trans_z;
      move->start_victim_trans_z = t;
    }
  }
  NuFParDestroy((NuPadUnk006dd5b0 *)parser);
  if (SpecialMoveCount > 0)
    buffer->void_ptr = SpecialMoves + SpecialMoveCount;
  else
    SpecialMoves = 0;
}

struct SMAnimView_s {
  u8 pad0[4];
  u32 flags4; // 0x04
};
struct SMAnimList_s {
  u8 pad0[8];
  SMAnimView_s **anims; // 0x08
};
struct SMObjView_s {
  u8 pad0[0x50];
  SMAnimList_s *list50; // 0x50
  u8 pad54[0x9db - 0x54];
  i8 b9db;
  u8 pad9dc[2];
  i8 move9de; // 0x9de
};
struct SMMoveView_s {
  i16 anim; // 0x00
  u8 pad2[0x9c - 2];
};

struct SMObjView2_s {
  u8 pad0[0x39]; // 0x0
  u8 b39;        // 0x39
  u8 pad_3a[0x40 - 0x3a];
  u16 w40; // 0x40
  u8 pad_42[0x50 - 0x42];
  struct SMList2_s *list50; // 0x50
  union {
    struct {
      u8 pad54[0x9db - 0x54]; // 0x54
      i8 b9db;                // 0x9db
    };
    struct {
      u8 pad_54[0x5a - 0x54];
      u16 f_5a; // 0x5a
      u8 pad_5c[0x60 - 0x5c];
      f32 f_60; // 0x60
      u8 pad_64[0x97c - 0x64];
      f32 f_97c; // 0x97c
      u8 pad_980[0x984 - 0x980];
      f32 f_984; // 0x984
      u8 pad_988[0x9a8 - 0x988];
      char *f_9a8; // 0x9a8
      u8 pad_9ac[0x9ce - 0x9ac];
      u16 f_9ce; // 0x9ce
    };
  };
  u8 pad_9dc[0x9de - 0x9dc];
  i8 move9de; // 0x9de
  u8 pad_9df[0x9e0 - 0x9df];
};
struct SMList2_s {
  u8 pad0[8];
  SMAnimView_s **anims;
  i32 *c;
};
struct SMMove2_s {
  u16 w0;
  u8 pad2[2];
  i16 anim;
  u8 pad6[0x9c - 6];
};

// FUNCTION: LEGOBATMAN 0x0062eed0
u32 FUN_0062eed0(SMObjView2_s *obj) {
  if (obj != 0 && obj->b9db == LEGOCONTEXT_SPECIALMOVE) {
    i32 a = ((SMMove2_s *)SpecialMoves)[obj->move9de].anim;
    SMMove2_s *m = (SMMove2_s *)SpecialMoves + obj->move9de;
    if (a != -1 && obj->list50->c[a] != 0 &&
        (obj->b39 == 0 || (i16)obj->w40 == a || obj->w40 == m->w0)) {
      return obj->list50->anims[a]->flags4 & 2;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062ef40
static i32 SpecialMove_AnimFlag2(SMObjView_s *obj) {
  if (LEGOCONTEXT_SPECIALMOVE != -1 && obj != 0 &&
      obj->b9db == LEGOCONTEXT_SPECIALMOVE) {
    i32 a = ((SMMoveView_s *)SpecialMoves)[obj->move9de].anim;
    return obj->list50->anims[a]->flags4 & 2;
  }
  return 0;
}

struct SMShortView_s {
  i16 value;
  char pad2[0x9c - 2];
};

struct SMMove0062f070 {
  u16 w0;
  u16 w2;
  u16 w4;
  u16 w6;
  char pad8[0x9c - 8];
};

struct SMObj0062ef90 {
  char pad0[8];
  char packet[0x9a8 - 8];
  GameObject_s *p9a8;
  char pad9ac[0x9db - 0x9ac];
  i8 b9db;
  char pad9dc[2];
  i8 b9de;
  char pad9df[0x9e4 - 0x9df];
  u32 f9e4;
};

// FUNCTION: LEGOBATMAN 0x0062ef90
f32 *__fastcall FUN_0062ef90(SMObj0062ef90 *obj) {
  if (obj != 0 && LEGOCONTEXT_SPECIALMOVE != -1) {
    if (LEGOCONTEXT_SPECIALMOVE2 != -1) {
      if (obj->b9db == LEGOCONTEXT_SPECIALMOVE) {
        SMMove0062f070 *m =
            (SMMove0062f070 *)((char *)SpecialMoves + obj->b9de * 0x9c);
        if (obj->f9e4 & 0x400) {
          return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)m->w4, 1, 1);
        }
        return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)m->w0, 1, 1);
      } else if (obj->b9db == LEGOCONTEXT_SPECIALMOVE2) {
        SMMove0062f070 *m =
            (SMMove0062f070 *)((char *)SpecialMoves + obj->b9de * 0x9c);
        u16 v = m->w6;
        if ((i16)v != -1 && (obj->p9a8->flags9e4 & 0x400)) {
          return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)v, 1, 1);
        }
        return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)m->w2, 1, 1);
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062f070
void SpecialMove_PickAnim_0062f070(GameObject_s *obj) {
  if (obj != 0 && LEGOCONTEXT_SPECIALMOVE != -1) {
    if (LEGOCONTEXT_SPECIALMOVE2 != -1) {
      if (obj->context_id == LEGOCONTEXT_SPECIALMOVE) {
        SMMove0062f070 *m =
            (SMMove0062f070 *)((char *)SpecialMoves + obj->b9de * 0x9c);
        if (obj->flags9e4 & 0x400) {
          obj->anim_packet.requested_animation_3a = m->w4;
        } else {
          obj->anim_packet.requested_animation_3a = m->w0;
        }
      } else if (obj->context_id == LEGOCONTEXT_SPECIALMOVE2) {
        SMMove0062f070 *m =
            (SMMove0062f070 *)((char *)SpecialMoves + obj->b9de * 0x9c);
        if ((obj->force_target->flags9e4 & 0x400) && (i16)m->w6 != -1) {
          obj->anim_packet.requested_animation_3a = m->w6;
        } else {
          obj->anim_packet.requested_animation_3a = m->w2;
        }
        obj->h9d0 = obj->anim_packet.requested_animation_3a;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062f130
i32 FUN_0062f130(i32 idx) {
  if (idx != -1) {
    return ((SMShortView_s *)SpecialMoves)[idx].value;
  }
  return -1;
}

struct SMFloatView_s {
  char pad0[0x70];
  f32 value;
  char pad74[0x9c - 0x74];
};

// FUNCTION: LEGOBATMAN 0x0062f150
i32 FUN_0062f150(i32 idx) {
  if (idx != -1) {
    return SpecialMoves[idx].victim_action;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0062f170
f32 FUN_0062f170(i32 idx) {
  if (idx != -1) {
    return ((SMFloatView_s *)SpecialMoves)[idx].value;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0062f190
void FUN_0062f190(i32 idx, f32 *x, f32 *z) {
  if (idx >= 0 && idx < SpecialMoveCount) {
    if (x != 0) {
      *x = SpecialMoves[idx].attacker_speed_x;
    }
    if (z != 0) {
      *z = SpecialMoves[idx].attacker_speed_z;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062f1e0
void FUN_0062f1e0(i32 idx, f32 *x, f32 *z) {
  if (idx >= 0 && idx < SpecialMoveCount) {
    if (x != 0) {
      *x = SpecialMoves[idx].victim_speed_x;
    }
    if (z != 0) {
      *z = SpecialMoves[idx].victim_speed_z;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062f230
f32 FUN_0062f230(char *obj) {
  if (obj != 0 && (u8)obj[0x9de] != 0xff) {
    char *move = (char *)SpecialMoves + (i8)obj[0x9de] * 0x9c;
    i32 type = (i8)obj[0x9db];
    i32 idx;
    if (type == LEGOCONTEXT_SPECIALMOVE) {
      idx = *(i16 *)move;
    } else if (type == LEGOCONTEXT_SPECIALMOVE2) {
      idx = *(i16 *)(move + 2);
    } else {
      return 1.0f;
    }
    u8 d = (u8)move[0x99];
    if (d != 0) {
      char *anim = (*(char ***)&((GameObject_s *)obj)->model->anims)[idx];
      return (f32)d / (f32)(i8)anim[0xe];
    }
  }
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0062f2b0
u32 FUN_0062f2b0(char *obj) {
  if (obj != 0 && ((GameObject_s *)obj)->b9db == LEGOCONTEXT_SPECIALMOVE &&
      *(u8 *)&((GameObject_s *)obj)->special_move != 0xff) {
    return (((GameObject_s *)obj)->flags9e4 >> 10) & 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062f2e0
u32 FUN_0062f2e0(i32 idx, u32 mask) {
  if (idx != -1) {
    if (mask != 0) {
      return *(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74) & mask;
    }
    return *(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74);
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x0096052c
extern i32 LEGOCONTEXT_SPECIALMOVE2;

extern i32 nbaddies_can_see_players;
extern u16 g_unk00936530;
extern void *g_unk009ca8a8;

// FUNCTION: LEGOBATMAN 0x0062f320
i32 SpecialMove_CanUse_0062f320(i32 idx, char *obj, char *player, u32 flags) {
  if (idx != -1) {
    u32 mf = *(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74);
    if ((mf & 0x40) && nbaddies_can_see_players > 1) {
      return 0;
    }
    if ((mf ^ flags) & 0x600) {
      return 0;
    }
    WORLDINFO_s *w = (WORLDINFO_s *)WorldInfo_CurrentlyActive();
    if (!(((GameObject_s *)player)->s15b0 == g_unk00936530 && w != 0 &&
          w->f12c_12c == ((iptr)g_unk009ca8a8) &&
          !(((GameObject_s *)player)->f1534 > 0.0f) &&
          !(((GameObject_s *)player)->flags1410 & 0x4000000))) {
      if (((GameObject_s *)player)->flags140c & 0x80000000) {
        if (!(*(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74) & 0x1000)) {
          return 0;
        }
      }
    }
    if (*(u16 *)((char *)SpecialMoves + idx * 0x9c + 0x74) & 0x800) {
      if (((GameObject_s *)obj)->b1fc & 0x80) {
        return 0;
      }
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062f3e0
i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj_) {
  char *obj = (char *)obj_;
  if (obj != 0 && ((GameObject_s *)obj)->b9db == LEGOCONTEXT_SPECIALMOVE2 &&
      *(u8 *)&((GameObject_s *)obj)->special_move != 0xff) {
    if (*(u16 *)((char *)SpecialMoves +
                 ((GameObject_s *)obj)->special_move * 0x9c + 0x74) &
        0x20)
      return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062f420

void FUN_0062f420(i32 idx, char *obj, f32 *out) {
  if (obj != 0 && out != 0 && idx >= 0 && idx < SpecialMoveCount) {
    f32 s = FUN_0062f170(idx);
    u16 a = *(u16 *)(obj + 0x5a);
    out[0] = NuSinApprox(a) * s;
    out[1] = 0.0f;
    out[2] = NuSinApprox(*(u16 *)(obj + 0x5a) + 0x4000) * s;
  }
}

extern u32 g_unk009623b4;

// FUNCTION: LEGOBATMAN 0x0062f480
static i32 FUN_0062f480(char *obj, char *other) {
  f32 a[3];
  f32 d[3];
  a[0] = ((GameObject_s *)obj)->pos[0];
  a[1] = ((GameObject_s *)obj)->top1528 * ((GameObject_s *)obj)->scale +
         ((GameObject_s *)obj)->position.min[1];
  a[2] = ((GameObject_s *)obj)->position.min[2];
  if (NuVecDist(&((GameObject_s *)other)->position,
                &((GameObject_s *)obj)->position, (nuvec_s *)d) != 0.0f) {
    if (NewRayCastScaleYMask((nuvec_s *)a, (nuvec_s *)d, 0.0f, 1.0f, 0,
                             g_unk009623b4 | g_unk00aca1f0 | 0x5f)) {
      return 1;
    }
  }
  return 0;
}

extern i32 g_unk00960594;

static inline i32 RandMod_0062f510(i32 n) { return qrand() % n; }

// FUNCTION: LEGOBATMAN 0x0062f510
i32 SpecialMove_Check(char *player, char *target, u32 flags, i32 type) {
  i32 i = 0;
  u64 mask = 0;
  i32 count = 0;
  if (SpecialMoves == 0)
    return -1;
  if ((((GameObject_s *)player)->b1fc & 0x80) &&
      ((GameObject_s *)player)->loc[26].m20 > 0.0f)
    return -1;
  if (LEGOCONTEXT_SPECIALMOVE == -1 || LEGOCONTEXT_SPECIALMOVE2 == -1)
    return -1;
  if (g_unk00960594 != -1 && ((GameObject_s *)target)->b9db == g_unk00960594)
    return -1;
  if (((GameObject_s *)target)->f1534 > 0.0f ||
      (((GameObject_s *)target)->flags1410 & 0x4000000) ||
      ((GameObject_s *)target)->b9db == LEGOCONTEXT_SPECIALMOVE ||
      FUN_0062f480(player, target) != 0)
    return -1;
  {
    {
      i32 r = RandMod_0062f510(100);
      if (SpecialMoveCount > 0) {
        char *p = (char *)SpecialMoves + 0x98;
        do {
          if ((((i8)*p == -1 && type == 0) || (i8)*p == type) &&
              SpecialMove_CanUse_0062f320(i, player, target, flags)) {
            i32 b = ((GameObject_s *)player)->type15b0;
            if ((*(u32 *)(p + (b / 32) * 4 - 0x90) & (1 << (b % 32))) &&
                *(i32 *)(*(char **)&((GameObject_s *)player)->model->tab +
                         *(i16 *)(p - 0x98) * 4) != 0) {
              b = ((GameObject_s *)target)->type15b0;
              if ((*(u32 *)(p + (b / 32) * 4 - 0x64) & (1 << (b % 32))) &&
                  *(i32 *)(*(char **)&((GameObject_s *)target)->model->tab +
                           *(i16 *)(p - 0x96) * 4) != 0 &&
                  (r < *(u8 *)(p - 0x22) || (flags & 0x100))) {
                mask |= (u64)1 << i;
                count++;
              }
            }
          }
          i++;
          p += 0x9c;
        } while (i < SpecialMoveCount);
        if (count > 0) {
          i = qrand() % count;
          r = 0;
          do {
            if (mask & ((u64)1 << r)) {
              if (i == 0)
                return r;
              i--;
            }
            r++;
          } while (r < 0x40);
        }
      }
    }
  }
  return -1;
}

i32 g_unk0096561c = 10;
f32 g_unk00965620 = 2.0f;
extern i32 g_unk00ac745c;

// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x009363bc
extern i16 g_unk009363bc;
// GLOBAL: LEGOBATMAN 0x009363c0
extern i16 g_unk009363c0;
// GLOBAL: LEGOBATMAN 0x00960ea4
extern i32 g_unk00960ea4;
// GLOBAL: LEGOBATMAN 0x00960ea8
extern i32 g_unk00960ea8;
// GLOBAL: LEGOBATMAN 0x00964fb4
f32 g_unk00964fb4 = 8.0f;
void SetWeaponIn(GameObject_s *object);
void Hint_SetComplete(i32 id);

struct SMBit0View {
  u32 bit0 : 1;
};

// FUNCTION: LEGOBATMAN 0x0062f750
void SpecialMove_Start(char *a, char *b, i32 idx, i32 flag) {
  i32 i;
  char *o;
  char *move;
  i32 phase;
  i32 has2;
  f32 dur;
  i32 ph;

  if (a == 0 || b == 0 || idx < 0 || idx >= SpecialMoveCount)
    return;
  for (i = 0; i < HIGHGAMEOBJECT; i++) {
    o = ((char *)Obj) + i * 0x1648;
    if ((*(u32 *)(o + 0x1fc) & 0x1000) && *(u8 *)(o + 0x257) == 0 &&
        *(i8 *)(o + 0x9db) == LEGOCONTEXT_SPECIALMOVE2 && o != b &&
        *(char **)(o + 0x9a8) == a)
      return;
  }
  move = (char *)SpecialMoves + idx * 0x9c;
  phase = idx != -1 ? *(i16 *)move : -1;
  has2 =
      *(u32 *)((*(char ***)&((GameObject_s *)a)->model->anims)[phase] + 4) & 2;
  if (has2) {
    if (((GameObject_s *)a)->b1fc & 0x80)
      dur = g_unk00964fb4;
    else
      dur = *(f32 *)(move + 0x94);
  } else {
    if (flag)
      dur = AnimDuration(((GameObject_s *)a)->type15b0, phase, 0.0f, 0.0f, 0);
    else
      dur = AnimDuration(((GameObject_s *)a)->type15b0, phase, 0.0f, 0.0f, 1);
  }
  if (dur == 0.0f)
    return;
  {
    u8 c = ((GameObject_s *)a)->b9da;
    if (c < 0xff && ((GameObject_s *)a)->b9df == 1 &&
        (((GameObject_s *)a)->b1fc & 0x80))
      ph = c + 1;
    else
      ph = 1;
  }
  ((GameObject_s *)a)->character_context = (u8)LEGOCONTEXT_SPECIALMOVE;
  *(u8 *)&((GameObject_s *)a)->special_move = (u8)idx;
  *(char **)&((GameObject_s *)a)->force_target = b;
  ((GameObject_s *)a)->s9d0 = phase;
  *(nuvec_s *)&((GameObject_s *)a)->pos_80_[2300] = ((GameObject_s *)a)->v80;
  ((GameObject_s *)a)->b9d8 = *(u8 *)(move + 0x98);
  ((GameObject_s *)a)->f_9d6 = 0;
  ((GameObject_s *)a)->b9da = (u8)ph;
  ((GameObject_s *)a)->f_994 = 0.0f;
  ((GameObject_s *)a)->flags9e4 &= 0xbfbff93f;
  ((GameObject_s *)a)->f998 = 0.0f;
  ((GameObject_s *)a)->f98c = (f64)dur / FUN_0062f230(a);
  ((SMBit0View *)&((GameObject_s *)a)->loc[29].m32)->bit0 =
      (((GameObject_s *)a)->flags130c & 0x80000) ||
              ((GameObject_s *)a)->weapon_scale_state == 1
          ? 1
          : 0;
  SetWeaponIn((GameObject_s *)a);
  if (flag)
    ResetAnimPacket(&((GameObject_s *)a)->anim_packet, -1);
  if (((GameObject_s *)a)->p54->p24->flags13c & 0x800000) {
    Hint_SetComplete(g_unk00960ea4);
  } else {
    i16 id = ((GameObject_s *)a)->type15b0;
    if (id == g_unk009363bc || id == g_unk009363c0)
      Hint_SetComplete(g_unk00960ea8);
  }
  phase = -1;
  if (idx != -1)
    phase = *(i16 *)((char *)SpecialMoves + idx * 0x9c + 2);
  if (has2) {
    if (((GameObject_s *)a)->b1fc & 0x80)
      dur = g_unk00964fb4;
    else
      dur = *(f32 *)(move + 0x94);
  } else {
    u8 c = *(u8 *)(move + 0x9a);
    if (c != 0xff)
      dur = AnimDuration(((GameObject_s *)b)->type15b0, phase, 0.0f, (f32)c, 0);
    else if (flag)
      dur = AnimDuration(((GameObject_s *)b)->type15b0, phase, 0.0f, 0.0f, 0);
    else
      dur = AnimDuration(((GameObject_s *)b)->type15b0, phase, 0.0f, 0.0f, 1);
  }
  Player_ClearContext((GameObject_s *)b, 0);
  ((GameObject_s *)b)->character_context = (u8)LEGOCONTEXT_SPECIALMOVE2;
  *(u8 *)&((GameObject_s *)b)->special_move = (u8)idx;
  *(char **)&((GameObject_s *)b)->force_target = a;
  ((GameObject_s *)b)->s9d0 = phase;
  ((GameObject_s *)b)->b9da = (u8)ph;
  ((GameObject_s *)b)->flags9e4 &= 0xffbffdff;
  ((GameObject_s *)b)->f98c = (f64)dur / FUN_0062f230(b);
  if (flag) {
    i32 ang;
    ResetAnimPacket(&((GameObject_s *)b)->anim_packet, -1);
    ang = NuAtan2D(((GameObject_s *)b)->pos[0] - ((GameObject_s *)a)->pos[0],
                   ((GameObject_s *)b)->position.min[2] -
                       ((GameObject_s *)a)->position.min[2]);
    ((GameObject_s *)a)->facing_angle = ang;
    ((GameObject_s *)b)->move_angle = (u16)ang + 0x8000;
  }
  FUN_0062f420(((GameObject_s *)b)->b9de, a,
               (f32 *)&((GameObject_s *)b)->pos_80_[2300]);
}

static __forceinline u32 SpecialMoveFlag(char *obj, u32 bit) {
  i32 m = ((GameObject_s *)obj)->special_move;
  if (m != -1)
    return *(u8 *)((char *)SpecialMoves + m * 0x9c + 0x74) & bit;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062fb60
static void FUN_0062fb60(char *obj) {
  if (SpecialMoveFlag(obj, 0x10)) {
    g_unk00ac745c = 1;
  }
  char *p = *(char **)&((GameObject_s *)obj)->force_target;
  u8 t = *(u8 *)((char *)SpecialMoves +
                 ((GameObject_s *)obj)->special_move * 0x9c + 0x98);
  i32 score = (t != 0xff ? 0x5a : 0) + 10;
  if (p != 0 && ((GameObject_s *)p)->coin_packet->active > 1) {
    ScoreMultiplier_IncrementMultiplier((GameObject_s *)p, 1, g_unk0096561c,
                                        g_unk00965620);
    ScoreMultiplier_DrawGameMessage((GameObject_s *)p, (GameObject_s *)obj);
  }
  i32 dmg;
  if ((((GameObject_s *)obj)->force_target->b1fc & 0x80) &&
      Player_HasInvincibility(
          (GameObject_s *)*(char **)&((GameObject_s *)obj)->force_target)) {
    dmg = 1;
  } else {
    dmg = -1;
  }
  ObjHitObj((GameObject_s *)*(char **)&((GameObject_s *)obj)->force_target,
            (GameObject_s *)obj, dmg, 0x1000, 0, 1);
  if (score > 0) {
    AddMiscPickups(&((GameObject_s *)obj)->v80, -1, score, 0, 1);
  }
}

static inline i32 InContext0062fc50(char *obj, i32 context) {
  return context != -1 && *(char *)(obj + 0x9db) == context;
}

// FUNCTION: LEGOBATMAN 0x0062fc50
i32 FUN_0062fc50(char *obj) {
  if (LEGOCONTEXT_SPECIALMOVE != -1 &&
      ((GameObject_s *)obj)->b9db == LEGOCONTEXT_SPECIALMOVE &&
      ((GameObject_s *)obj)->special_move != -1 &&
      *(char **)&((GameObject_s *)obj)->force_target != 0 &&
      InContext0062fc50(*(char **)&((GameObject_s *)obj)->force_target,
                        LEGOCONTEXT_SPECIALMOVE2)) {
    if (SpecialMoveFlag(obj, 4)) {
      FUN_0062fb60(*(char **)&((GameObject_s *)obj)->force_target);
    }
    char *other = *(char **)&((GameObject_s *)obj)->force_target;
    if (other != 0) {
      *(char *)(other + 0x9db) = -1;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062fce0
void FUN_0062fce0(char *obj) {
  char *other;
  if ((LEGOCONTEXT_SPECIALMOVE != -1 &&
       ((GameObject_s *)obj)->b9db == LEGOCONTEXT_SPECIALMOVE &&
       ((GameObject_s *)obj)->special_move != -1) ||
      (LEGOCONTEXT_SPECIALMOVE2 != -1 &&
       ((GameObject_s *)obj)->b9db == LEGOCONTEXT_SPECIALMOVE2)) {
    ((GameObject_s *)obj)->b9db = -1;
    other = *(char **)&((GameObject_s *)obj)->force_target;
    if (other != 0) {
      if ((LEGOCONTEXT_SPECIALMOVE != -1 &&
           *(char *)(other + 0x9db) == LEGOCONTEXT_SPECIALMOVE &&
           *(char *)(other + 0x9de) != -1) ||
          (LEGOCONTEXT_SPECIALMOVE2 != -1 &&
           *(char *)(other + 0x9db) == LEGOCONTEXT_SPECIALMOVE2)) {
        *(char *)(other + 0x9db) = -1;
      }
    }
  }
}

static __forceinline u32 SpecialMoveObjFlag(char *obj, u32 mask) {
  i32 idx = ((GameObject_s *)obj)->special_move;
  if (idx != -1)
    return *(u8 *)((char *)SpecialMoves + idx * 0x9c + 0x74) & mask;
  return 0;
}

extern f32 FRAMETIME;
i32 PlayDoomedSfx(GameObject_s *object);

static __forceinline void SpecialMoveHitAround(char *obj, char *victim) {
  if (victim != 0) {
    f32 *pos = &((GameObject_s *)obj)->pos_80[0];
    f32 s = ((GameObject_s *)obj)->radius * 1.5;
    f32 mn[3];
    f32 mx[3];
    mn[0] = pos[0] - s;
    mn[2] = ((GameObject_s *)obj)->pos_80[2] - s;
    mx[0] = pos[0] + s;
    mx[2] = ((GameObject_s *)obj)->pos_80[2] + s;
    mn[1] = ((GameObject_s *)obj)->pos_80[1] - s;
    mx[1] = ((GameObject_s *)obj)->pos_80[1] + s;
    GizmoBlowUp_Hit((BoltObj_s *)victim, (nuvec_s *)pos, 1, s, (nuvec_s *)mn,
                    (nuvec_s *)mx, 0, 6, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0062fd70
void FUN_0062fd70(char *obj) {
  if (LEGOCONTEXT_SPECIALMOVE2 != -1 &&
      ((GameObject_s *)obj)->b9db == LEGOCONTEXT_SPECIALMOVE2) {
    if (*(char **)&((GameObject_s *)obj)->force_target == 0) {
      ((GameObject_s *)obj)->b9db = -1;
      return;
    }
    char *other = *(char **)&((GameObject_s *)obj)->force_target;
    char *move =
        (char *)SpecialMoves + ((GameObject_s *)obj)->special_move * 0x9c;
    f32 *anim = FUN_0062ef90((SMObj0062ef90 *)obj);
    if (anim != 0) {
      ((GameObject_s *)obj)->f98c = ((GameObject_s *)obj)->f98c - FRAMETIME;
      i32 t = *(u8 *)(move + 0x9b);
      if (t != -1 && !(((GameObject_s *)obj)->flags9e4 & 0x400000) &&
          *anim > (f32)t) {
        if (PlayDoomedSfx((GameObject_s *)obj) == 0)
          FUN_005a0200(obj);
        ((GameObject_s *)obj)->flags9e4 |= 0x400000;
      }
      AnimListFrame(((GameObject_s *)obj)->model, ((GameObject_s *)obj)->s9d0,
                    0);
      if (((GameObject_s *)obj)->f98c <= 0.0f) {
        if (*(char *)&((GameObject_s *)obj)->b9e1 == 0) {
          FUN_005f4550(
              (GameObject_s *)*(char **)&((GameObject_s *)obj)->force_target,
              (u8 *)obj, -1);
          *(char *)&((GameObject_s *)obj)->b9e1 = 1;
        }
        if (((GameObject_s *)obj)->f98c <= 0.0f) {
          if (*(char *)(move + 0x9a) != -1)
            ((GameObject_s *)obj)->force_target->flags9e4 |= 0x200;
          if (SpecialMoveObjFlag(obj, 2)) {
            SpecialMoveHitAround(obj, other);
            FUN_0062fb60(obj);
          } else if (SpecialMoveObjFlag(obj, 0x80)) {
            ((GameObject_s *)obj)->b9db = -1;
            StunGameObject((GameObject_s *)obj,
                           ((GameObject_s *)obj)->force_target, 3.0f, 0x80200);
            return;
          }
          ((GameObject_s *)obj)->b9db = -1;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062ffc0
void FUN_0062ffc0(char *obj) {
  nuvec_s v = ((GameObject_s *)obj)->v80;
  SPECIALMOVE_s *move = &SpecialMoves[((GameObject_s *)obj)->b9de];
  f32 *anim = FUN_0062ef90((SMObj0062ef90 *)obj);
  f32 a;
  f32 b;
  i32 c1 = 0;
  i32 c2 = 0;
  if (anim != 0) {
    f32 t = *anim;
    if ((i16)move->sfx != -1) {
      if ((i16)move->sfx_delay < FRAMETIME + t && (i16)move->sfx_delay > t &&
          move->next_phase == -1)
        FUN_005a0200(obj);
    }
    i32 m = ((GameObject_s *)obj)->special_move;
    if (m >= 0 && m < SpecialMoveCount) {
      a = SpecialMoves[m].attacker_speed_x;
      b = SpecialMoves[m].attacker_speed_z;
    }
    c1 = a != 0.0f && t > (f32)move->start_attacker_trans_x &&
         t < (f32)move->end_attacker_trans_x;
    c2 = b != 0.0f && t > (f32)move->start_attacker_trans_z &&
         t < (f32)move->end_attacker_trans_z;
  }
  if (c1 || c2) {
    if (c1)
      v.x = a * ((GameObject_s *)obj)->anim_speed_mul;
    else
      v.x = 0.0f;
    v.y = ((GameObject_s *)obj)->p1440.min[1];
    if (c2)
      v.z = b * ((GameObject_s *)obj)->anim_speed_mul;
    else
      v.z = 0.0f;
    NuVecRotateY(&((GameObject_s *)obj)->p1440, &v,
                 ((GameObject_s *)obj)->move_angle);
    if (*(f32 *)(*(char **)&((GameObject_s *)obj)->aux + 0x28) > 0.0f &&
        FUN_0062eed0((SMObjView2_s *)obj) != 0) {
      f32 speed = AnimSpeedZ(
          ((GameObject_s *)obj)->model,
          SpecialMoves[((GameObject_s *)obj)->b9de].attacker_move_action);
      if (speed <= 0.0f)
        speed = ((GameObject_s *)obj)->p54->p24->walk_speed;
      ((GameObject_s *)obj)->target_velocity_x =
          NuSinApprox(((GameObject_s *)obj)->u246) * speed;
      ((GameObject_s *)obj)->target_velocity_z =
          NuSinApprox(((GameObject_s *)obj)->u246 + 0x4000) * speed;
    }
    return;
  }
  if (*(f32 *)(*(char **)&((GameObject_s *)obj)->aux + 0x28) > 0.0f &&
      FUN_0062eed0((SMObjView2_s *)obj) != 0) {
    f32 speed = AnimSpeedZ(
        ((GameObject_s *)obj)->model,
        SpecialMoves[((GameObject_s *)obj)->b9de].attacker_move_action);
    if (speed <= 0.0f)
      speed = ((GameObject_s *)obj)->p54->p24->walk_speed;
    ((GameObject_s *)obj)->target_velocity_x =
        NuSinApprox(((GameObject_s *)obj)->u246) * speed;
    ((GameObject_s *)obj)->target_velocity_z =
        NuSinApprox(((GameObject_s *)obj)->u246 + 0x4000) * speed;
  } else {
    ((GameObject_s *)obj)->target_velocity_x = 0.0f;
    ((GameObject_s *)obj)->vel[0] = 0.0f;
    ((GameObject_s *)obj)->target_velocity_z = 0.0f;
    ((GameObject_s *)obj)->vel[2] = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x006302c0
void FUN_006302c0(char *obj, f32 *out) {
  char *other = *(char **)&((GameObject_s *)obj)->force_target;
  if (other != 0) {
    nuvec_s v;
    NuVecSub(&v, (nuvec_s *)(other + 0x5c), &((GameObject_s *)obj)->position);
    if (*(char *)(other + 0x9db) == LEGOCONTEXT_SPECIALMOVE &&
        *(char **)(other + 0x9a8) == obj) {
      out[1] = v.y;
    } else {
      out[1] = 0.0f;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00630320
void FUN_00630320(char *obj) {
  f32 P, Q;
  f32 Za = 0.0f, Zb = 0.0f;
  i32 fA = 0, fB = 0, fC = 0, fD = 0;
  char *other = *(char **)&((GameObject_s *)obj)->force_target;
  i32 idx;
  char *move;
  f32 Yv, dur, q;
  nuvec_s R;
  nuvec_s W;
  nuvec_s A = *(nuvec_s *)&((SMObjView2_s *)other)->f_97c;
  f32 *fp;
  idx = ((GameObject_s *)obj)->b9de;
  if (idx >= 0 && idx < SpecialMoveCount) {
    P = *(f32 *)((char *)SpecialMoves + idx * 0x9c + 0x60);
    Q = *(f32 *)((char *)SpecialMoves + idx * 0x9c + 0x64);
  }
  move = (char *)SpecialMoves + idx * 0x9c;
  if (FUN_0062eed0((SMObjView2_s *)other))
    FUN_0062f420(idx, other, (f32 *)&((GameObject_s *)obj)->pos_80_[2300]);
  if (P != 0.0f || Q != 0.0f) {
    fp = FUN_0062ef90((SMObj0062ef90 *)obj);
    if (fp) {
      Yv = *fp;
      if (P != 0.0f && (f32) * (u8 *)(move + 0x78) <= Yv) {
        Za = NuFmin(Yv, (f32) * (u8 *)(move + 0x79));
        fA = 1;
      }
      if (Q != 0.0f && (f32) * (u8 *)(move + 0x7a) <= Yv) {
        Zb = NuFmin(Yv, (f32) * (u8 *)(move + 0x7b));
        fB = 1;
      }
      if (fA || fB) {
        if (fA) {
          dur = AnimDuration(((GameObject_s *)obj)->type15b0,
                             ((GameObject_s *)obj)->anim_packet.animation_index,
                             (f32) * (u8 *)(move + 0x78), Za, 0);
          q = (f64)dur / FUN_0062f230(obj);
          W.x = q * P;
        } else {
          W.x = 0.0f;
        }
        if (fB) {
          dur = AnimDuration(((GameObject_s *)obj)->type15b0,
                             ((GameObject_s *)obj)->anim_packet.animation_index,
                             (f32) * (u8 *)(move + 0x7a), Zb, 0);
          q = (f64)dur / FUN_0062f230(obj);
          W.z = q * Q;
        } else {
          W.z = 0.0f;
        }
        W.y = 0.0f;
        NuVecRotateY(&W, &W, ((SMObjView2_s *)other)->f_9ce);
        A.x = ((SMObjView2_s *)other)->f_97c - W.x;
        A.z = ((SMObjView2_s *)other)->f_984 - W.z;
      }
    }
  }
  R.x = *(f32 *)&((GameObject_s *)obj)->pos_80_[2300] + A.x;
  R.z = *(f32 *)&((GameObject_s *)obj)->pos_80_[2308] + A.z;
  if (((SMObjView2_s *)other)->b9db == LEGOCONTEXT_SPECIALMOVE &&
      ((SMObjView2_s *)other)->f_9a8 == obj)
    R.y = ((SMObjView2_s *)other)->f_60;
  else
    R.y = ((GameObject_s *)obj)->position.min[1];
  if (R.y == 2000000.0)
    R.y = ((GameObject_s *)obj)->position.min[1];
  idx = ((GameObject_s *)obj)->b9de;
  if (idx >= 0 && idx < SpecialMoveCount) {
    P = *(f32 *)((char *)SpecialMoves + idx * 0x9c + 0x68);
    Q = *(f32 *)((char *)SpecialMoves + idx * 0x9c + 0x6c);
  }
  if (P != 0.0f || Q != 0.0f) {
    fp = FUN_0062ef90((SMObj0062ef90 *)obj);
    if (fp) {
      Yv = *fp;
      if (*(i16 *)(move + 0x8c) != -1) {
        if (*(i16 *)(move + 0x8e) < FRAMETIME + Yv &&
            *(i16 *)(move + 0x8e) > Yv)
          PlayHurtSfx((GameObject_s *)obj);
      }
      if (P != 0.0f && (f32) * (u8 *)(move + 0x7c) < Yv) {
        Za = NuFmin(Yv, (f32) * (u8 *)(move + 0x7d));
        fC = 1;
      }
      if (Q != 0.0f && (f32) * (u8 *)(move + 0x7e) < Yv) {
        Zb = NuFmin(Yv, (f32) * (u8 *)(move + 0x7f));
        fD = 1;
      }
      if (fC || fD) {
        if (fC) {
          dur = AnimDuration(((GameObject_s *)obj)->type15b0,
                             ((GameObject_s *)obj)->anim_packet.animation_index,
                             (f32) * (u8 *)(move + 0x7c), Za, 0);
          q = (f64)dur / FUN_0062f230(obj);
          W.x = q * P;
        } else {
          W.x = 0.0f;
        }
        if (fD) {
          dur = AnimDuration(((GameObject_s *)obj)->type15b0,
                             ((GameObject_s *)obj)->anim_packet.animation_index,
                             (f32) * (u8 *)(move + 0x7e), Zb, 0);
          q = (f64)dur / FUN_0062f230(obj);
          W.z = q * Q;
        } else {
          W.z = 0.0f;
        }
        W.y = 0.0f;
        NuVecRotateY(&W, &W, ((SMObjView2_s *)other)->f_9ce);
        R.x += W.x;
        R.z += W.z;
      }
    }
  }
  {
    f32 v = (R.x - ((GameObject_s *)obj)->pos[0]) * 10.0;
    ((GameObject_s *)obj)->target_velocity_x = v;
    ((GameObject_s *)obj)->vel[0] = v;
    v = (R.y - ((GameObject_s *)obj)->position.min[1]) * 10.0;
    ((GameObject_s *)obj)->p1440.min[1] = v;
    ((GameObject_s *)obj)->vel[1] = v;
    v = (R.z - ((GameObject_s *)obj)->position.min[2]) * 10.0;
    ((GameObject_s *)obj)->target_velocity_z = v;
    ((GameObject_s *)obj)->vel[2] = v;
  }
  if (((SMObjView2_s *)other)->b9db == LEGOCONTEXT_SPECIALMOVE)
    ((GameObject_s *)obj)->move_angle = ((SMObjView2_s *)other)->f_5a + 0x8000;
}

struct BlowupTarget_s;

void TakeHitRumble(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x0095f728
extern i32 GAMEPAD_JUMP;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern i32 GAMEPAD_ACTION;
// GLOBAL: LEGOBATMAN 0x0095f730
extern i32 GAMEPAD_SPECIAL;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x00965608
f32 g_unk00965608 = 0.3f;
// GLOBAL: LEGOBATMAN 0x00965614
f32 g_unk00965614 = 1.25f;
// GLOBAL: LEGOBATMAN 0x00850fb4
extern f32 g_unk00850fb4;
extern i32 LEGOCONTEXT_SPECIALMOVE2;
// GLOBAL: LEGOBATMAN 0x00965604
f32 PUNCHGAP = 0.3f;

// FUNCTION: LEGOBATMAN 0x006308f0
// Exact, but this spelling is a guess: `flag` and the two equal arms make `a`
// and `b` count twice when registers are given out; the branch folds away.
static __declspec(noinline) void FUN_006308f0(f32 *gap, f32 *a, f32 *b,
                                              i32 flag) {
  *gap = PUNCHGAP;
  if (flag) {
    *a = g_unk00965608;
    *b = g_unk00965614;
  } else {
    *a = g_unk00965608;
    *b = g_unk00965614;
  }
}

// Keeps FUN_006308f0 alive and static until its caller is in this file.
void Unk_InlineUser_006308f0(f32 *v) { FUN_006308f0(&v[0], &v[1], &v[2], 0); }

// FUNCTION: LEGOBATMAN 0x00630910
void FUN_00630910(char *obj, u32 mask, i32 a3, i32 a4, f32 dt) {
  i32 has_flag = 0;
  f32 *fp;
  f32 step;
  char *move;
  u32 m1, m2, m3;
  WorldInfo_CurrentlyActive();
  CONTEXTOPPONENT ctx = {0};
  m1 = mask & ((u32)GAMEPAD_ACTION);
  m3 = mask & ((u32)GAMEPAD_SPECIAL);
  m2 = mask & ((u32)GAMEPAD_JUMP);
  if (obj == 0)
    return;
  if (LEGOCONTEXT_SPECIALMOVE != -1 &&
      ((GameObject_s *)obj)->context_id == LEGOCONTEXT_SPECIALMOVE &&
      ((GameObject_s *)obj)->b9de != -1) {
    move = (char *)SpecialMoves + ((GameObject_s *)obj)->b9de * 0x9c;
    if (!(((GameObject_s *)obj)->flags9e4 & 0x200) &&
        *(iptr *)&((GameObject_s *)obj)->force_target == 0) {
      if (((GameObject_s *)obj)->flags1310_1310 & 1)
        FastWeaponOut((GameObject_s *)obj, 1);
      ((GameObject_s *)obj)->context_id = -1;
      if (dt != 0.0f)
        ((GameObject_s *)obj)->loc[25].m23 = dt;
      return;
    }
    fp = FUN_0062ef90((SMObj0062ef90 *)obj);
    if (fp == 0)
      return;
    if (SpecialMove_AnimFlag2((SMObjView_s *)obj))
      has_flag = 1;
    {
      f32 d = FUN_0062f230(obj);
      step = FRAMETIME * 30.0 * *fp * d;
    }
    if (((GameObject_s *)obj)->f_9d6 == 0 && step >= *(f32 *)(move + 0x90)) {
      if (m1)
        ((GameObject_s *)obj)->f_9d6 = 1;
      else if (m3)
        ((GameObject_s *)obj)->f_9d6 = 2;
      else if (m2)
        ((GameObject_s *)obj)->f_9d6 = 3;
    }
    if (!(((GameObject_s *)obj)->flags9e4 & 0x40000000)) {
      f32 frame = AnimListFrame(((GameObject_s *)obj)->model,
                                ((GameObject_s *)obj)->s9d0, 3);
      if (frame >= 1.0f && frame <= *fp)
        ((GameObject_s *)obj)->flags9e4 |= 0x40000000;
    }
    if (!(((GameObject_s *)obj)->b9e4 & 0x40)) {
      f32 frame = AnimListFrame(((GameObject_s *)obj)->model,
                                ((GameObject_s *)obj)->s9d0, 0);
      if (frame > 0.0f && frame <= step) {
        void *anim = ((void **)*(char **)&((GameObject_s *)obj)
                          ->model->anims)[((GameObject_s *)obj)->s9d0];
        if (anim != 0) {
          ((GameObject_s *)obj)->flags9e4 |= 0x40;
          ((GameObject_s *)obj)->attack_locator =
              *((u8 *)(((void **)*(char **)&((GameObject_s *)obj)
                            ->model->anims)[((GameObject_s *)obj)->s9d0]) +
                0xa);
          ((GameObject_s *)obj)->flags1310 |= 0x800;
        }
      }
    }
    ((GameObject_s *)obj)->f98c -= FRAMETIME;
    {
      i32 span = *(i32 *)(move + 0x88);
      u16 angle;
      if (span != 0) {
        i32 lo = *(u8 *)(move + 0x82);
        if (*fp >= (f64)lo) {
          f32 slope = (f32)(span / (*(u8 *)(move + 0x83) - lo));
          f32 x = (f32) * (u8 *)(move + 0x83) < *fp
                      ? (f32) * (u8 *)(move + 0x83)
                      : *fp;
          f32 t = (f64)lo - x;
          u16 old = ((GameObject_s *)obj)->f_9ce;
          ((GameObject_s *)obj)->move_angle = (u16)(t * slope + (f32)old);
          angle = old;
        }
      } else {
        angle = ((GameObject_s *)obj)->move_angle;
      }
      *(nuvec_s *)&((GameObject_s *)obj)->pos_80_[2300] =
          ((GameObject_s *)obj)->v80;
      ((GameObject_s *)obj)->f_9ce = (u16)angle;
    }
    if (FUN_0062eed0((SMObjView2_s *)obj) &&
        *(f32 *)(*(char **)&((GameObject_s *)obj)->aux + 0x28) > 0.0f)
      ((GameObject_s *)obj)->flags9e4 |= 0x400;
    else
      ((GameObject_s *)obj)->flags9e4 &= ~0x400u;
    if (!(((GameObject_s *)obj)->f98c <= 0.0f) &&
        (has_flag == 0 || ((GameObject_s *)obj)->f_9d6 == 0))
      return;
    if (*(i8 *)(move + 0x98) != -1 &&
        *(iptr *)&((GameObject_s *)obj)->force_target != 0) {
      u8 phase = ((GameObject_s *)obj)->f_9d6;
      i32 type = phase == 1 ? 0 : ((phase != 2 ? 0x200 : 0) + 0x200);
      i32 next =
          SpecialMove_Check(obj, *(char **)&((GameObject_s *)obj)->force_target,
                            type, *(i8 *)(move + 0x98) + 1);
      if (next != -1 &&
          ((void **)*(char **)&((GameObject_s *)obj)
               ->model->tab)[*(i16 *)((char *)SpecialMoves + next * 0x9c)] !=
              0) {
        SpecialMove_Start(obj, *(char **)&((GameObject_s *)obj)->force_target,
                          next, 0);
      } else {
        if (has_flag)
          FUN_0062fc50(obj);
        ((GameObject_s *)obj)->context_id = -1;
        if (SpecialMoveObjFlag(obj, 8)) {
          char *other = *(char **)&((GameObject_s *)obj)->force_target;
          if (other != 0 && (*(u8 *)(other + 0x1fc) & 0x80))
            TakeHitRumble((GameObject_s *)obj);
          HitRumble((GameObject_s *)obj);
        }
      }
    } else {
      ((GameObject_s *)obj)->context_id = -1;
      if (SpecialMoveObjFlag(obj, 8)) {
        char *other = *(char **)&((GameObject_s *)obj)->force_target;
        if (other != 0 && (*(u8 *)(other + 0x1fc) & 0x80))
          TakeHitRumble((GameObject_s *)obj);
        HitRumble((GameObject_s *)obj);
      }
    }
    if (((GameObject_s *)obj)->context_id == -1) {
      if (((GameObject_s *)obj)->flags1310_1310 & 1)
        FastWeaponOut((GameObject_s *)obj, 1);
      if (dt != 0.0f)
        ((GameObject_s *)obj)->loc[25].m23 = dt;
    }
    return;
  }
  if (!(((GameObject_s *)obj)->b1fc & 0x80))
    return;
  if (dt != 0.0f && ((GameObject_s *)obj)->loc[25].m23 > 0.0f) {
    ((GameObject_s *)obj)->loc[25].m23 -= FRAMETIME;
    return;
  }
  if (((GameObject_s *)obj)->ground_flags == 0 ||
      ((GameObject_s *)obj)->context_id != -1)
    return;
  {
    i32 idx;
    i32 anim;

    if (m3) {
      nuvec_s rot;
      NuVecRotateY(&rot, &v001, ((GameObject_s *)obj)->u246);
      SelectOpponent((GameObject_s *)obj, g_unk00965614, g_unk00965608, 1,
                     ((GameObject_s *)obj)->use_action == 5, &ctx, 3);
    } else {
      SelectOpponent((GameObject_s *)obj, g_unk00965614, g_unk00965608, 1,
                     ((GameObject_s *)obj)->use_action == 5, &ctx, 3);
    }
    if (ctx.object == 0)
      return;
    idx = -1;
    if (ctx.object->context_id == LEGOCONTEXT_SPECIALMOVE2)
      return;
    if (g_unk00960578 != -1) {
      if (ctx.object->context_id == g_unk00960578)
        return;
      if (ctx.object->flags1418 & 0x4000)
        return;
    }
    if (m1 && (idx = SpecialMove_Check(obj, (char *)ctx.object, 0, 0)) != -1) {
      anim = FUN_0062f130(idx);
    } else if (m3) {
      idx = SpecialMove_Check(obj, (char *)ctx.object, 0x200, 0);
      if (idx == -1)
        return;
      anim = FUN_0062f130(idx);
    }
    if (idx == -1)
      return;
    if (((void **)*(char **)&((GameObject_s *)obj)->model->tab)[anim] == 0)
      return;
    {
      f32 dur =
          AnimDuration(((GameObject_s *)obj)->type15b0, anim, 0.0f, 0.0f, 0);
      f32 r = (f64)dur / FUN_0062f230(obj);
      if (!(r > 0.0f))
        return;
    }
    if (!(*(u8 *)&((GameObject_s *)obj)->p54->p24->flags14c & 0x80))
      ResetAnimPacket(&((GameObject_s *)obj)->anim_packet, -1);
    if (!(((GameObject_s *)obj)->p54->p24->flags148 & 0x20000))
      FUN_005a0200(obj);
    SpecialMove_Start(obj, (char *)ctx.object, idx, 1);
  }
}
