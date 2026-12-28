// batman/unk_0042f290.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_0042f290_api.h"

#include "../gameapi/gameobject_unk.h"
#include "../gameapi/headtarget.h"
#include "../gameapi/utilities_unk_vars.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"

#include "../gameapi/apiobject_unk_api.h"
#include "../gameapi/cheats_unk_api.h"
#include "../gameapi/gamepads_unk_api.h"
#include "../gameapi/gizmoblowups_unk_api.h"
#include "../gameapi/playeritems_unk_api.h"
#include "../gameapi/gameliball_api.h"
#include "../gameapi/terrain_unk_api.h"
#include "../gameapi/unk_005cf5c0_api.h"
#include "../gameapi/utilities_unk_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "creaturecrate_unk_api.h"
#include "players_unk_api.h"
#include "unk_004395a0_api.h"
#include "unk_004b5e80_api.h"
#include "../gameapi/anim_unk.h"

// FUNCTION: LEGOBATMAN 0x0042f290
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0042f350
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0042f370
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0042f290(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk42f3a0Cfg {
  char pad0[0x1ec];
  signed char idxB;
  char pad1ed[3];
  signed char idxA;
};
struct Unk42f3a0Ref {
  char pad0[0x24];
  Unk42f3a0Cfg *cfg;
};
struct Unk42f3a0Tab {
  char pad0[0x14];
  i32 v[1];
};
struct Unk42f3a0 {
  char pad0[0x50];
  Unk42f3a0Tab *tab;
  Unk42f3a0Ref *ref;
  char pad58[0x80 - 0x58];
  char base[0x258 - 0x80];
  char enabled;
};

// FUNCTION: LEGOBATMAN 0x0042f3a0
char *FUN_0042f3a0(Unk42f3a0 *o) {
  if (o->enabled != 0) {
    Unk42f3a0Cfg *c = o->ref->cfg;
    int a = c->idxA;
    if (a == -1 || o->tab->v[a] == 0) {
      a = c->idxB;
      if (a == -1 || o->tab->v[a] == 0) {
        return o->base;
      }
    }
    return (char *)o + 0xbc8 + a * 64;
  }
  return o->base;
}

struct Unk42fe30Cfg {
  char pad0[0x1ec];
  signed char idxC;
  char pad1ed[0x208 - 0x1ed];
  signed char idxA;
  signed char idxB;
};
struct Unk42fe30Ref {
  char pad0[0x24];
  Unk42fe30Cfg *cfg;
};
struct Unk42fe30 {
  char pad0[0x50];
  Unk42f3a0Tab *tab;
  Unk42fe30Ref *ref;
  char pad58[0x80 - 0x58];
  char base[0x258 - 0x80];
  char enabled;
};

struct Unk0042f410Ext {
  char pad0[0x104];
  i32 f104;
  i32 f108;
  i32 f10c;
  i32 f110;
};
struct Unk0042f410Inner {
  char pad0[0xc];
  Unk0042f410Ext *ext;
};
struct Unk0042f410Ref {
  char pad0[4];
  u32 flags4;
};
struct Unk0042f410Obj {
  char pad0[0x50];
  Unk0042f410Inner *inner;
  Unk0042f410Ref *ref;
  char pad58[0x1fc - 0x58];
  u32 flags1fc;
  char pad200[0x257 - 0x200];
  char f257;
  char pad258[0x9db - 0x258];
  signed char f9db;
};
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;

// FUNCTION: LEGOBATMAN 0x0042f410
i32 FUN_0042f410(Unk0042f410Obj *o) {
  if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) && o->f257 == 0) {
    Unk0042f410Ext *e = o->inner->ext;
    if (e->f104 != 0) {
      signed char c = o->f9db;
      if ((((CHARCONTEXTINFO_s *)CInfo)[c].flags & 0x8000) == 0) {
        if (o->ref->flags4 & 0x20) {
          if (e->f108 == 0 || e->f10c == 0 || e->f110 == 0)
            return 0;
        }
        if (c != 0x15 && c != 0x41 && c != 0x33 && c != 0x3b && c != 0x39)
          return 1;
      }
    }
  }
  return 0;
}

struct CHEAT_s;
struct Unk4b5ed0Obj;
struct Unk4b5ed0Vec;
struct nupad_s;
struct GameObject_s;
struct NURAND_s;
struct Zap4e0Game {
  char pad0[0x13c];
  u32 f13c;
  char pad140[0x148 - 0x140];
  u32 f148;
  char pad14c[0x1f0 - 0x14c];
  signed char locator;
  char pad1f1[0x22b - 0x1f1];
  u8 f22b;
};
struct Zap4e0Char {
  char pad0[4];
  u32 flags4;
  char pad8[0x24 - 8];
  Zap4e0Game *game;
};
struct Zap4e0Pad {
  nupad_s *pad;
};
// GLOBAL: LEGOBATMAN 0x00ac7454
extern i32 g_unk00ac7454;
// GLOBAL: LEGOBATMAN 0x009612e4
extern f32 Unk009612e4;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
extern "C" float NuAnimEndFrame(void *animation_data);
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
void GameCam_HitJudder(void);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);

// FUNCTION: LEGOBATMAN 0x0042f4e0
void FUN_0042f4e0(GameObject_s *obj, i32 unused, i32 pressed) {
  f32 temp;
  i32 event = 0;
  nuvec_s end;
  nuvec_s offset;
  nuvec_s candpos;
  f32 nearest;
  f32 animation_end;
  f32 lightning_start;
  f32 lightning_end;
  f32 *frame;
  GameObject_s *target;
  if (obj->character_context == 0x16) {
    nuvec_s origin;
    frame = AnimPlaying((ANIMPACKET_s *)obj->packet_8, obj->s9d0, 1, 0);
    if (frame == 0) {
      return;
    }
    target = obj->force_target;
    nuvec_s *zap_origin = (nuvec_s *)FUN_0042f3a0((Unk42f3a0 *)obj);
    if ((obj->flags9e4 & 0x40) == 0) {
      f32 start = AnimListFrame((CHARACTERMODEL_s *)obj->model, obj->s9d0, 0);
      if (start >= 1.0f && *frame >= start) {
        event = 1;
      }
      if (!(start >= 1.0f) || event != 0) {
        obj->flags9e4 |= 0x40;
      }
      if ((obj->flags9e4 & 0x40) != 0) {
        NewBuzz(obj->f_112c_____->pad, 0.1f, 0);
        if (target != 0) {
          NuAtan2D(obj->v80.x - target->v80.x,
                   obj->v80.z - target->v80.z);
          i32 deactivated;
          if ((obj->flags1fc & 0x80) != 0 && Cheat_IsOn(&Cheat[40]) != 0 &&
              (target->ch_54->flags4 & 0x10) != 0) {
            g_unk00ac7454 = 1;
            if (ObjHitObj((GameObject_s *)obj, (GameObject_s *)target, -1,
                          0x401, 0, 1) == 2) {
              goto after_event;
            }
            deactivated =
                DeactivatePlayer((GameObject_s *)target, Unk009612e4, 0);
          } else {
            deactivated = DeactivatePlayer((GameObject_s *)obj->force_target,
                                           Unk009612e4, (GameObject_s *)obj);
          }
          if (deactivated != 0 && (obj->flags1fc & 0x80) != 0) {
            GameCam_HitJudder();
            if (Cheat_IsOn(&Cheat[23]) != 0 &&
                (target->ch_54->flags4 & 0x10) != 0 &&
                (target->ch_54->game->f13c & 0x40) == 0) {
              target->b9df = 2;
              target->f988 =
                  (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * (f64)0.3f +
                        (f64)0.2f);
            }
          }
        } else {
          AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x34, zap_origin);
        }
      }
    }
  after_event:
    animation_end = NuAnimEndFrame(obj->model->model_data_b[obj->s9d0]);
    lightning_start =
        AnimListFrame((CHARACTERMODEL_s *)obj->model, obj->s9d0, 1);
    if (lightning_start >= 1.0f && lightning_start < animation_end) {
      lightning_end =
          AnimListFrame((CHARACTERMODEL_s *)obj->model, obj->s9d0, 2);
      if (lightning_end > lightning_start) {
        if (animation_end < lightning_end) {
          lightning_end = animation_end;
        }
        if (*frame >= lightning_start && *frame <= lightning_end &&
            obj->dynamic_light_id != -1) {
          signed char loc = obj->ch_54->game->locator;
          if (loc != -1) {
            nuvec_s *s = (nuvec_s *)(obj->locators + loc * 64);
            ((i32 *)&origin)[0] = ((i32 *)&obj->locators[loc * 64])[0];
            ((i32 *)&origin)[1] = ((i32 *)s)[1];
            ((i32 *)&origin)[2] = ((i32 *)s)[2];
          } else {
            ((i32 *)&origin)[0] = ((i32 *)&obj->upper_position)[0];
            ((i32 *)&origin)[1] = ((i32 *)&obj->upper_position)[1];
            ((i32 *)&origin)[2] = ((i32 *)&obj->upper_position)[2];
          }
          if (target != 0) {
            GetUnk4b5ed0Pos((Unk4b5ed0Obj *)target, (nuvec_s *)&end);
          } else {
            end.x = end.y = 0.0f;
            end.z = 0.36f * 0.8f;
            offset.x = (f32)((f64)0.1f - (f64)NuFloatRand((nurand_s *)&(
                                             *(NURAND_s *)&g_unk0095fd58)) *
                                             (f64)0.2f);
            offset.y = (f32)((f64)0.1f - (f64)NuFloatRand((nurand_s *)&(
                                             *(NURAND_s *)&g_unk0095fd58)) *
                                             (f64)0.2f);
            offset.z = (f32)((f64)0.1f - (f64)NuFloatRand((nurand_s *)&(
                                             *(NURAND_s *)&g_unk0095fd58)) *
                                             (f64)0.2f);
            NuVecRotateY(&end, &end, obj->u246);
            NuVecAdd(&end, &end, &origin);
            NuVecAdd(&end, &end, &offset);
          }
          temp = NuVecDist(&origin, &end, 0);
          FUN_004b5f50(WORLD, (GameObject_s *)obj, &origin, &end, temp);
          if (event != 0) {
            if (target != 0) {
              AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x88, &end);
            }
            GameAudio_PlaySfxById(GetSfxId("Riddler_MindControl_Zap"),
                                  &obj->v80, GameAudio_GetPlrSfxBits(obj), 1);
          }
        }
      }
    }
    SetObjAsHeadTarget((GameObject_s *)obj, (GameObject_s *)target, 3, 1.0f,
                       0.0f, 0.0f);
    temp = obj->f98c - FRAMETIME;
    obj->f98c = temp;
    if (temp <= 0.0f) {
      obj->character_context = 0xff;
    }
    return;
  }
  if (pressed == 0) {
    return;
  }
  if ((obj->ch_54->game->f148 & 0x2000) == 0) {
    return;
  }
  i32 anim;
  if (obj->b131c == 1) {
    if (obj->character_context != 0xff) {
      return;
    }
    if (obj->model->model_data_b[0x3c] == 0) {
      return;
    }
    anim = 0x3c;
  } else {
    void **table;
    if (obj->ground_flags == 0 || ObjLandReady((GameObject_s *)obj) == 0) {
      return;
    }
    table = obj->model->model_data_b;
    if (table[0x1a2] != 0) {
      anim = 0x1a2;
    } else {
      anim = obj->shoot_anim;
      if (table[obj->shoot_anim] == 0) {
        return;
      }
      anim = obj->shoot_anim;
      if (anim == -1) {
        return;
      }
    }
  }
  nearest = 0.36f;
  obj->force_target = 0;
  NuVecRotateY(&offset, &v001, obj->move_angle);
  {
    nuvec_s origin;
    GameObject_s *cand = (GameObject_s *)Obj;
    i32 index;
    for (index = 0; index < HIGHGAMEOBJECT; index++, cand++) {
      if (cand == obj) {
        continue;
      }
      if (FUN_0042f410((Unk0042f410Obj *)cand) == 0) {
        if ((obj->flags1fc & 0x80) == 0 || (cand->flags1fc & 1) == 0 ||
            (cand->flags1fc & 0x1000) == 0 || cand->b257 != 0 ||
            cand->character_context == 0x17) {
          continue;
        }
        if ((obj->ch_54->flags4 & 0x40) == 0 || cand->ch_54->game->f22b != 1) {
          if (Cheat_IsOn(&Cheat[40]) == 0 || cand->model->model_data_b[0x41] == 0) {
            continue;
          }
        }
      }
      {
        signed char loc = obj->ch_54->game->locator;
        if (loc != -1) {
          nuvec_s *s = (nuvec_s *)(obj->locators + loc * 64);
          ((i32 *)&origin)[0] = ((i32 *)&obj->locators[loc * 64])[0];
          ((i32 *)&origin)[1] = ((i32 *)s)[1];
          ((i32 *)&origin)[2] = ((i32 *)s)[2];
        } else {
          ((i32 *)&origin)[0] = ((i32 *)&obj->upper_position)[0];
          ((i32 *)&origin)[1] = ((i32 *)&obj->upper_position)[1];
          ((i32 *)&origin)[2] = ((i32 *)&obj->upper_position)[2];
        }
      }
      GetUnk4b5ed0Pos((Unk4b5ed0Obj *)cand, (nuvec_s *)&candpos);
      f32 dsq = NuVecDistSqr(&candpos, &origin, &end);
      if (dsq < nearest && offset.z * end.z + offset.x * end.x > 0.0) {
        nearest = dsq;
        obj->force_target = cand;
      }
    }
  }
  obj->character_context = 0x16;
  obj->s9d0 = anim;
  obj->f98c = AnimDuration(obj->type15b0, obj->s9d0, 0.0f, 0.0f, 1);
  obj->flags9e4 &= ~0x40;
  if (obj->force_target != 0) {
    FaceOpponent((GameObject_s *)obj, &obj->force_target->position);
  }
  SetWeaponOut((GameObject_s *)obj);
}

// FUNCTION: LEGOBATMAN 0x0042fe30
char *FUN_0042fe30(Unk42fe30 *o) {
  if (o->enabled != 0) {
    Unk42fe30Cfg *c = o->ref->cfg;
    int a = c->idxA;
    if (a == -1 || o->tab->v[a] == 0) {
      a = c->idxB;
      if (a == -1 || o->tab->v[a] == 0) {
        a = c->idxC;
        if (a == -1 || o->tab->v[a] == 0) {
          goto fail;
        }
      }
    }
    return (char *)o + 0xbc8 + a * 64;
  }
fail:
  return o->base;
}

struct nuvec_s;

struct Unk42fec0Target {
  char pad0[0x5a];
  u16 f5a;
  char pad5c[0x246 - 0x5c];
  u16 f246;
};

struct Unk42fec0Obj {
  char pad0[0x5a];
  u16 f5a;
  f32 f5c;
  char pad60[4];
  f32 f64;
  f32 f68;
  f32 f6c;
  f32 f70;
  char pad74[0x9a8 - 0x74];
  Unk42fec0Target *f9a8;
  char pad9ac[0x1440 - 0x9ac];
  f32 f1440;
  f32 f1444;
  f32 f1448;
};

i32 g_unk00936c74 = 1033476506;
i32 g_unk00936c78 = 0;
i32 g_unk00936c7c = 1053609165;

// FUNCTION: LEGOBATMAN 0x0042fec0
void FUN_0042fec0(Unk42fec0Obj *obj) {
  Unk42fec0Target *t = obj->f9a8;
  if (t != 0) {
    i32 iv[3];
    iv[0] = g_unk00936c74;
    iv[1] = g_unk00936c78;
    iv[2] = g_unk00936c7c;
    f32 *v = (f32 *)iv;
    NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, t->f246);
    NuVecAdd((nuvec_s *)v, (nuvec_s *)v, (nuvec_s *)((char *)t + 0x5c));
    obj->f68 = obj->f1440 = (v[0] - obj->f5c) * 10.0;
    obj->f6c = obj->f1444 = 0.0f;
    obj->f70 = obj->f1448 = (v[2] - obj->f64) * 10.0;
    obj->f5a = t->f5a + 0x8000;
  } else {
    obj->f68 = obj->f1440 = 0.0f;
    obj->f6c = obj->f1444 = 0.0f;
    obj->f70 = obj->f1448 = 0.0f;
  }
}

struct Unk430970Obj {
  char pad0[8];
  f32 frame; // 0x08
  char pad0c[0x80 - 0x0c];
  nuvec_s position; // 0x80
  char pad8c[0x246 - 0x8c];
  u16 facing; // 0x246
  char pad248[0x9db - 0x248];
  char kind; // 0x9db
  char pad9dc[0x9e4 - 0x9dc];
  u8 flags; // 0x9e4
};

extern WORLDINFO_s *WORLD;
extern i32 g_unk00936c74;
extern i32 g_unk00936c78;
extern i32 g_unk00936c7c;
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c; // GameShadow probe height

extern "C" i32 ShadowInfo(void);
void ResetShadowMapRendering(void);
i32 MatrixReflectionVU0_AXISY(numtx_s *matrix, f32 plane, f32 override_plane,
                              numtx_s *result);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

struct GAMECAMERA_s;
struct ShockGame {
  char pad0[0x150];
  u32 f150;
  char pad154[0x208 - 0x154];
  signed char locator;
};
struct ShockChar {
  char pad0[4];
  u32 flags4;
  char pad8[0x24 - 8];
  ShockGame *game;
};
struct ShockModel {
  char pad0[0xc];
  void **table;
};
struct ShockPadHolder {
  nupad_s *pad;
  char pad4[0x28 - 4];
  f32 f28;
};
// GLOBAL: LEGOBATMAN 0x00936d48
f32 g_unk00936d48 = 32768.0f;
// GLOBAL: LEGOBATMAN 0x00936e34
i32 g_unk00936e34 = 1;
// GLOBAL: LEGOBATMAN 0x00936e38
i32 g_unk00936e38 = 1;
// GLOBAL: LEGOBATMAN 0x00936e3c
f32 g_unk00936e3c = 0.01f;
// GLOBAL: LEGOBATMAN 0x00936e40
f32 g_unk00936e40 = -0.025f;
// GLOBAL: LEGOBATMAN 0x00936408
extern i16 g_unk00936408;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
void Hint_SetComplete(i32 id);
void SlowWeaponIn(GameObject_s *object);
void FastWeaponIn(GameObject_s *obj, i32 force_sound);

// FUNCTION: LEGOBATMAN 0x0042ffd0
void ElectricShock_MoveCode(GameObject_s *go, int unused, int pressed) {
  GameObject_s *obj = (GameObject_s *)go;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  f32 *frame;
  f32 temp;
  f32 dist;
  GameObject_s *target;
  nuvec_s forward;
  nuvec_s delta;
  if (obj->b9db == 0x7b) {
    target = obj->force_target;
    if (target == 0 || target->b9db != 0x71) {
      obj->b9db = 0xff;
      return;
    }
    temp = obj->f98c - FRAMETIME;
    obj->f98c = temp;
    if (temp <= 0.0f) {
      obj->b9db = 0xff;
    }
    frame = AnimPlaying((ANIMPACKET_s *)obj->packet_8, obj->s9d0, 0, 0);
    if (frame == 0) {
      return;
    }
    target = obj->force_target;
    nuvec_s *hand = (nuvec_s *)FUN_0042fe30((Unk42fe30 *)obj);
    AddVariableShotDebrisEffectTimed1(
        *(i32 *)(*(i32 *)((char *)WORLD->p138 + 8) + 0x6f4),
        (nuvec_s *)(obj->locators + obj->ch->game->locator * 64), 0x1e,
        FRAMETIME, 0, 0, 0);
    if ((obj->flags9e4 & 0x40) == 0) {
      f32 mtx[16];
      i32 *iv = (i32 *)&forward;
      iv[0] = g_unk00936c74;
      iv[1] = g_unk00936c78;
      iv[2] = g_unk00936c7c;
      nuvec_s *v = &forward;
      NuVecRotateY(v, v, obj->u246);
      NuVecAdd(v, v, &obj->v80);
      NuMtxSetIdentity((numtx_s *)mtx);
      NuMtxTranslate((numtx_s *)mtx, v);
      obj->rows[0] = *(nuvec_s *)&mtx[0];
      obj->rows[1] = *(nuvec_s *)&mtx[4];
      obj->rows[2] = *(nuvec_s *)&mtx[8];
      obj->rows[3] = *(nuvec_s *)&mtx[12];
      obj->flags9e4 |= 0x40;
    } else {
      if (target != 0 &&
          *(u8 *)(*(i32 *)((char *)WORLD + 0x2b04) + 0xf3e) != 0) {
        temp = obj->f988 - FRAMETIME;
        obj->f988 = temp;
        if (temp < 0.0f) {
          obj->f988 = 0.1f;
          if ((f32)qrand() < g_unk00936d48) {
            target->flags9e4 |= 1;
            obj->flags9e4 |= 1;
            GameCam_NewShake(GameCam, 1.0f, 0.5f, 1.0f);
          } else {
            target->flags9e4 &= ~1;
            obj->flags9e4 &= ~1;
          }
        }
      }
      if (obj->f98c <= 0.0f) {
        obj->b9db = 0xff;
        AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 2, hand);
        NewBuzz(obj->f_112c____->pad, 0.1f, 0);
        GameAudio_PlaySfxById(GetSfxId("Joker_Elec_Hand_end"), &obj->v80,
                              GameAudio_GetPlrSfxBits(obj), 1);
        if (target != 0) {
          if (target->b24c_24c != 0xff) {
            ObjHitObj((GameObject_s *)obj, (GameObject_s *)target, 2, 0, 0, 1);
          } else {
            i32 points;
            target->flags9e4 &= ~1;
            KillParts((GameObject_s *)target, -1, -1, 0, 0.0f, 0, 0, 0.0f);
            KillGameObject((GameObject_s *)target, 2, 0);
            points = target->b9da * 100;
            if (points > 0) {
              AddMiscPickups(&target->v80, -1, points, 0, 1);
            }
          }
          if ((obj->flags1fc & 0x80) != 0) {
            GameCam_HitJudder();
          }
        } else {
          AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x34, hand);
        }
      } else {
        GameAudio_PlaySfxById(GetSfxId("Joker_Elec_Hand_Loop"), &obj->v80,
                              GameAudio_GetPlrSfxBits(obj), 1);
      }
    }
    SetObjAsHeadTarget((GameObject_s *)obj, (GameObject_s *)target, 3, 1.0f,
                       0.0f, 0.0f);
    return;
  }
  if (obj->b9db == 0x71) {
    target = obj->force_target;
    if (target != 0 && (target->flags1fc & 0x1000) != 0 && target->b257 == 0 &&
        target->b9db == 0x7b && target->force_target == obj) {
      return;
    }
    obj->b9db = 0xff;
    return;
  }
  if ((obj->flags1fc & 0x80) == 0) {
    return;
  }
  if (pressed == 0) {
    return;
  }
  if ((obj->ch->game->f150 & 1) == 0) {
    return;
  }
  if (ObjLandReady((GameObject_s *)obj) == 0) {
    return;
  }
  if (obj->model_50__->table[0x117] == 0) {
    return;
  }
  if (obj->ground_flags == 0) {
    return;
  }
  if (ObjLandReady((GameObject_s *)obj) == 0) {
    return;
  }
  temp = 0.36f;
  obj->force_target = 0;
  obj->p9b0 = 0;
  NuVecRotateY(&forward, &v001, obj->move_angle);
  obj->force_target = 0;
  {
    GameObject_s *cand = (GameObject_s *)Obj;
    i32 index;
    for (index = 0; index < HIGHGAMEOBJECT; index++, cand++) {
      if ((cand->flags1fc & 0x1000) == 0 || cand->b257 != 0 ||
          (cand->flags140c & 0x80000000) != 0 || (cand->ch->flags4 & 0x2000) != 0 ||
          cand->type15b0 == g_unk00936408) {
        continue;
      }
      if (cand->takeover != 0 && cand->b9db == 0x3b) {
        continue;
      }
      if (CannotKill((Obj005dfb50 *)cand) != 0) {
        continue;
      }
      if (cand->f1534 > 0.0f) {
        continue;
      }
      if ((cand->flags1410 & 0x4000000) != 0 || cand == obj) {
        continue;
      }
      i32 can = FUN_0042f410((Unk0042f410Obj *)cand);
      if (can == 0 &&
          ((obj->flags1fc & 0x80) == 0 || (cand->flags1fc & 1) == 0 ||
           (cand->flags1fc & 0x1000) == 0 || cand->b257 != can ||
           cand->b9db == 0x17)) {
        continue;
      }
      if (cand->lower_position.y > obj->v80.y) {
        continue;
      }
      dist = NuVecDistSqr(&cand->v80, &obj->v80, &delta);
      if (dist < temp && delta.x * forward.x + delta.z * forward.z > 0.0) {
        temp = dist;
        obj->force_target = cand;
      }
    }
  }
  target = obj->force_target;
  if (target == 0) {
    return;
  }
  {
    u32 level;
    if (obj->b9da < 0xff && obj->b9df == 1 && (obj->flags1fc & 0x80) != 0) {
      level = obj->b9da + 1;
    } else {
      level = 1;
    }
    obj->flags9e4 &= 0xffffffbe;
    obj->f98c = 1.5f;
    obj->f988 = 0.0f;
    obj->b9db = 0x7b;
    obj->s9d0 = 0x117;
    obj->b9da = (u8)level;
    Player_ClearContext((GameObject_s *)target, 1);
    target->b9db = 0x71;
    target->force_target = obj;
    target->s9d0 = target->model_50__->table[0x117] != 0 ? 0x117 : 5;
    target->flags9e4 &= ~1;
    target->b9da = (u8)level;
    Hint_SetComplete(0x1c0);
  }
  if ((obj->flags130c & 0x80000) != 0 && obj->weapon_scale_state == 0 && obj->b9db != 6 &&
      obj->b9db != 7) {
    if (obj->ground_flags != 0 && obj->f_112c____->f28 == 0.0f &&
        obj->model_50__->table[obj->weapon_anim] != 0) {
      if (obj->b9db == -1 ||
          (((CHARCONTEXTINFO_s *)CInfo)[obj->b9db].flags & 4) != 0) {
        SlowWeaponIn((GameObject_s *)obj);
        return;
      }
    }
    FastWeaponIn((GameObject_s *)obj, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00430970
void FUN_00430970(Unk430970Obj *obj) {
  if (obj != 0 && obj->kind == '{' && WORLD->lev_objs[0xf3].active != 0 &&
      (obj->flags & 1) != 0) {
    i32 iv[3];
    numtx_s mtx;
    numtx_s refl;
    nuvec_s pos;
    iv[0] = g_unk00936c74;
    iv[1] = g_unk00936c78;
    iv[2] = g_unk00936c7c;
    nuvec_s *v = (nuvec_s *)iv;
    EvalAnim(&WORLD->lev_objs[0xf3].special, obj->frame, &mtx, 0);
    NuMtxRotateY(&mtx, obj->facing + 0x8000);
    NuVecRotateY(v, v, obj->facing);
    NuVecAdd(v, v, &obj->position);
    NuMtxTranslate(&mtx, v);
    NuSpecialDrawAt(&WORLD->lev_objs[0xf3].special, &mtx);
    NuMtxGetTranslation(&mtx, &pos);
    f32 h = GameShadow(0, &pos, g_unk009ca98c, -1);
    if (h != 2000000.0 && ShadowInfo() == 2) {
      ResetShadowMapRendering();
      if (MatrixReflectionVU0_AXISY(&mtx, h, WORLD->current_level->reflect_y,
                                    &refl) != 0) {
        NuRndrStartReflectionRender(0);
        NuSpecialDrawAt(&WORLD->lev_objs[0xf3].special, &refl);
        NuRndrEndReflectionRender();
      }
    }
  }
}
