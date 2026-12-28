// gameapi/unk_0065c4a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_0065c4a0_api.h"

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "anim_unk.h"
#include "gameapi_types.h"
#include "terrsurface.h"
#include "timer_unk.h"

#include "../batman/move_unk_api.h"
#include "../batman/players_unk_api.h"
#include "../batman/unk_004395a0_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "apiobject_unk_api.h"
#include "gamepads_unk_api.h"
#include "playeritems_unk_api.h"
#include "unk_005cf5c0_api.h"
#include "unk_005cf5c0_vars.h"
#include "unk_00639330_api.h"
#include "utilities_unk_vars.h"
#include "gameobject_unk.h"

// FUNCTION: LEGOBATMAN 0x0065c4a0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0065c4a0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

extern i32 g_unk00960574;

// FUNCTION: LEGOBATMAN 0x0065c4c0
i32 Unk_0065c4c0(char *obj) {
  char *p = *(char **)(obj + 0x1144);
  if (p != 0 && (*(u8 *)(p + 0x14) & 0x10) != 0) {
    return 1;
  }
  char *a = *(char **)(*(char **)(obj + 0x54) + 0x24);
  if ((*(u32 *)(a + 0x148) & 0x40000000) != 0) {
    return 1;
  }
  return (*(u8 *)(a + 0x144) >> 4) & 1;
}

// FUNCTION: LEGOBATMAN 0x0065c500
i32 Unk_0065c500(char *obj) {
  if (g_unk00960574 != -1 && *(signed char *)(obj + 0x9db) == g_unk00960574 &&
      *(char *)(obj + 0x9d9) == 0) {
    return 1;
  }
  return 0;
}

f32 g_unk009677fc = 0.625f;
f32 g_unk00967800 = 0.2f;

struct nuvec_s;
struct GameObject_s;

// FUNCTION: LEGOBATMAN 0x0065c530
void FUN_0065c530(GameObject_s *obj) {
  obj->f988 = 1.0f;
  obj->b9d9_9d9 = 2;
  GameAudio_PlaySfx(0xbb, (nuvec_s *)obj->pos_80_, 0, 0);
  HitRumble((GameObject_s *)obj);
}

extern f32 FRAMETIME;
struct Obj631c70;
void FUN_00631c70(Obj631c70 *obj);
struct Obj0065c570 {
  char pad0[0x988];
  f32 f988;
  char pad98c[0x4d];
  char b9d9;
  void Tick();
};

// FUNCTION: LEGOBATMAN 0x0065c570
void Obj0065c570::Tick() {
  f32 t = f988 - FRAMETIME;
  f988 = t;
  if (t <= 0.0f) {
    b9d9 = 0;
    FUN_00631c70((Obj631c70 *)this);
  }
}

// FUNCTION: LEGOBATMAN 0x0065c5b0
f32 Unk_0065c5b0(char *obj) {
  char *a = *(char **)(obj + 0x54);
  if ((*(u32 *)(a + 4) & 0x2000) == 0 &&
      (*(u32 *)(*(char **)(a + 0x24) + 0x148) & 0x10000000) == 0)
    return g_unk009677fc;
  return g_unk00967800;
}

struct Obj0065c5e0 {
  u8 pad0[0x60];
  f32 f60;
  u8 pad64[0xa8 - 0x64];
  f32 fa8;
  u8 padac[0x220 - 0xac];
  f32 f220;
  u8 pad224[0x1524 - 0x224];
  f32 f1524;
  f32 f1528;
  i32 Check();
};

// FUNCTION: LEGOBATMAN 0x0065c5e0
i32 Obj0065c5e0::Check() {
  f32 x = f1524 * fa8 + f60;
  f32 y = f1528 * fa8 + f60;
  f32 d = f220 - x;
  if (d > 0.0f) {
    f32 s = Unk_0065c5b0((char *)this);
    y = (y - x) * s;
    y = y + (f64)0.0125f;
    return y < d;
  }
  return 0;
}

extern f32 FRAMETIME;
extern i16 ClimbDefault;
i16 g_unk00961a94 = -1;
i16 g_anim0065cc10 = -1;
i16 g_unk00961aa0 = -1;
i16 (*g_unk00ad1dc4)(void *);
struct Obj65c720Tab {
  char pad0[0xc];
  i32 *tbl;
};
struct Obj65c720Aux {
  char pad0[0x28];
  f32 f28;
};
struct Obj65c720 {
  char pad0[8];
  char pkt[0x48];
  Obj65c720Tab *p50;
  char pad54[0x964 - 0x54];
  f32 f964;
  char pad968[0x998 - 0x968];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  i16 f9d0;
  char pad9d2[0x112c - 0x9d2];
  Obj65c720Aux *p112c;
};

// FUNCTION: LEGOBATMAN 0x0065c6a0
static f32 Unk_0065c6a0(char *obj) {
  f32 s;
  f32 t;
  char *a = *(char **)(obj + 0x54);
  if ((*(u32 *)(a + 4) & 0x2000) == 0 &&
      (*(u32 *)(*(char **)(a + 0x24) + 0x148) & 0x10000000) == 0)
    s = g_unk009677fc;
  else
    s = g_unk00967800;
  t = *(f32 *)(obj + 0x220) -
      (*(f32 *)(obj + 0x188) - *(f32 *)(obj + 0x17c)) * s;
  t = t - (*(f32 *)(obj + 0x21c) + (f64)0.05f);
  if (t > 1.0f)
    t = 1.0f;
  return t;
}

// FUNCTION: LEGOBATMAN 0x0065c720
void FUN_0065c720(Obj65c720 *p) {
  if (p->f964 > 0.0f) {
    p->f998 = 0.0f;
    if (g_unk00961aa0 != -1 && p->p50->tbl[g_unk00961aa0] != 0)
      p->f9d0 = g_unk00961aa0;
    else if (g_anim0065cc10 != -1 && p->p50->tbl[g_anim0065cc10] != 0)
      p->f9d0 = g_anim0065cc10;
    else
      p->f9d0 = g_unk00961a94;
  } else {
    if (p->f998 > 0.0f) {
      if (AnimPlaying((ANIMPACKET_s *)p->pkt, p->f9d0, 0, 0))
        p->f998 = p->f998 - FRAMETIME;
    } else {
      if (p->p112c->f28 > 0.0f && g_anim0065cc10 != -1 &&
          p->p50->tbl[g_anim0065cc10] != 0) {
        p->f9d0 = g_anim0065cc10;
        p->f998 = 0.3f;
      } else {
        p->f9d0 = g_unk00961a94;
        p->f998 = 0.2f;
      }
    }
    if (p->p50->tbl[p->f9d0] == 0) {
      if (g_unk00ad1dc4)
        p->f9d0 = g_unk00ad1dc4(p);
      if ((u16)p->f9d0 == 0xffff || p->p50->tbl[p->f9d0] == 0) {
        p->f9d0 = LEGOACT_FALL;
        if (p->f9d0 == -1 || p->p50->tbl[p->f9d0] == 0)
          p->f9d0 = ClimbDefault;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0065c880
i32 FUN_0065c880(char *obj) {
  if ((*(u32 *)(*(char **)(obj + 0x54) + 4) & 0x2000) == 0 &&
      *(u8 *)(obj + 0x24d) != 0 && *(u8 *)(obj + 0x9db) == 0xff &&
      (*(u8 *)(obj + 0x253) != 0 ||
       (*(u8 *)(obj + 0x24f) == 4 &&
        *(f32 *)(obj + 0x17c) < *(f32 *)(obj + 0x220)))) {
    if (*(f32 *)(obj + 0x220) - (*(f32 *)(obj + 0x1524) * *(f32 *)(obj + 0xa8) +
                                 *(f32 *)(obj + 0x60)) >
        *(f32 *)(obj + 0x1e0) * 0.5) {
      return 1;
    }
  }
  return 0;
}

struct Stats0065c900 {
  char pad0[0xb0];
  f32 fb0;
};
struct Info0065c900 {
  char pad0[0x24];
  Stats0065c900 *p24;
};
struct Obj0065c900 {
  char pad0[0x54];
  Info0065c900 *p54;
  char pad1[0x6c - 0x58];
  f32 f6c;
  char pad2[0x1fc - 0x70];
  u32 flags;
  char pad3[0x112c - 0x200];
  nupad_s **pads;
};

// FUNCTION: LEGOBATMAN 0x0065c900
void FUN_0065c900(Obj0065c900 *o) {
  if (o != 0 && (o->flags & 0x80) != 0) {
    f32 t = o->f6c;
    f32 a;
    *(u32 *)&a = *(u32 *)&t & 0x7fffffff;
    f32 v = (f32)(a / o->p54->p24->fb0 * 0.15f + 0.25);
    if (v > 1.0f) {
      v = 1.0f;
    }
    NewRumble((nupad_s *)(*o->pads), v, 0);
    NewBuzzFrames((nupad_s *)(*o->pads), 1, 0);
  }
}

struct Obj0065c990 {
  char pad0[8];
  char packet[0x50 - 8];    // 0x08
  CHARACTERMODEL_s *model;  // 0x50
  char pad54[0x9d0 - 0x54]; //
  i16 anim;                 // 0x9d0
};

// GLOBAL: LEGOBATMAN 0x00961ac4
extern i16 g_unk00961ac4;

// FUNCTION: LEGOBATMAN 0x0065c990
i32 Unk_0065c990(Obj0065c990 *o) {
  if (g_unk00961ac4 != -1 &&
      ((CHARACTERMODEL_s *)o->model)->model_data_b[g_unk00961ac4] != 0) {
    f32 *time = AnimPlaying((ANIMPACKET_s *)o->packet, g_unk00961ac4, 1, 1);
    if (time != 0) {
      f32 start = AnimListFrame(o->model, o->anim, 0);
      f32 end = AnimListFrame(o->model, o->anim, 1);
      if (!(start >= 1.0f && end >= 1.0f && start < end))
        return 1;
      if (*time >= start && *time <= end)
        return 1;
    }
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0065ca80
i32 Unk0065ca80(char *obj, f32 *out) {
  f32 z;
  out[0] = *(f32 *)(obj + 0x1458);
  z = *(f32 *)(obj + 0x1460);
  out[2] = z;
  if (out[0] == 0.0f && z == 0.0f) {
    return 0;
  }
  return 1;
}

struct AnimInfo0065cc10 {
  char pad0[0xb0];
  f32 speed;
};

struct AnimSet0065cc10 {
  char pad0[0x24];
  AnimInfo0065cc10 *info;
};

struct Obj0065cc10 {
  char pad0[0x50];
  void *model;
  AnimSet0065cc10 *anims;
};

#include "../nu2api/numath/nuvec.h"
#include "contextopponent_unk.h"
extern i32 (*g_unk00967808)(char *obj, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x0065cad0
i32 FUN_0065cad0(char *obj) {
  nuvec_s v;
  if ((*(u8 *)(obj + 0x1fc) & 0x80) != 0 && g_unk00960574 != -1 &&
      *(signed char *)(obj + 0x9db) == g_unk00960574) {
    if (*(signed char *)(obj + 0x24f) >= 0) {
      if (*(signed char *)(obj + 0x24f) < 0x11 &&
          (TerLayer[*(signed char *)(obj + 0x24f)].flags & 8) != 0) {
        v = g_unk00ab056c.v000_2;
        if (g_unk00967808 != 0 && g_unk00967808(obj, &v) != 0) {
          u16 a = (u16)NuAtan2D(v.x, v.z);
          f32 d = NuFsqrt(v.x * v.x + v.z * v.z);
          *(f32 *)(obj + 0x1440) +=
              NuSinApprox(a) * d *
              *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0);
          *(f32 *)(obj + 0x1448) +=
              NuSinApprox(a + 0x4000) * d *
              *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0);
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0065cc10
f32 Obj_GetAnimSpeed(Obj0065cc10 *obj) {
  f32 speed = AnimSpeedZ((CHARACTERMODEL_s *)obj->model, g_anim0065cc10);
  if (!(speed <= 0.0f)) {
    return speed;
  }
  return (f32)(obj->anims->info->speed * 0.6666666865348816);
}

// GLOBAL: LEGOBATMAN 0x00ad1db4
i32 g_unk00ad1db4;
// GLOBAL: LEGOBATMAN 0x00ad1db8
i32 g_unk00ad1db8;
// GLOBAL: LEGOBATMAN 0x00ad1dbc
f32 g_unk00ad1dbc;
// GLOBAL: LEGOBATMAN 0x00ad1dc0
i32 (*g_unk00ad1dc0)(char *obj);
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;
// GLOBAL: LEGOBATMAN 0x00960494
extern i32 g_unk00960494;
// GLOBAL: LEGOBATMAN 0x0096049c
extern i32 g_unk0096049c;
// GLOBAL: LEGOBATMAN 0x009604a0
extern i32 g_unk009604a0;
// GLOBAL: LEGOBATMAN 0x009604c4
extern i32 g_unk009604c4;
// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x0095f728
extern i32 GAMEPAD_JUMP;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern i32 GAMEPAD_ACTION;
// GLOBAL: LEGOBATMAN 0x0095f730
extern i32 GAMEPAD_SPECIAL;
// GLOBAL: LEGOBATMAN 0x009665f0
i32 g_unk009665f0 = -1;
// GLOBAL: LEGOBATMAN 0x009665f4
i32 g_unk009665f4 = -1;
// GLOBAL: LEGOBATMAN 0x009665f8
i32 g_unk009665f8 = -1;
struct WORLDINFO_s;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00961a9c
i16 g_unk00961a9c = -1;

struct APIDEBRISSYS_s;
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
f32 SeekLinearF(f32 current, f32 target, f32 step);
void FastWeaponIn(GameObject_s *object, i32 force_sound);

#define O65_DEBRIS(type)                                                       \
  AddGameDebrisXYZ(*(APIDEBRISSYS_s **)(((char *)WORLD) + 0x138), type,        \
                   *(f32 *)(o + 0x80), *(f32 *)(o + 0x220),                    \
                   *(f32 *)(o + 0x88))

// FUNCTION: LEGOBATMAN 0x0065cc60
// Per w climb/ledge-grab update for a character (the ledge-hang state is
// context g_unk00960574).
void FUN_0065cc60(char *o) {
  f32 hi, span, k8, kc, k18;
  i32 hang, step;
  i32 who;
  if (g_unk00ad1db4 != 0 || g_unk00960574 == -1)
    return;
  hi = (((GameObject_s *)o)->bottom1524 * ((GameObject_s *)o)->scale) + ((GameObject_s *)o)->position.min[1];
  {
    f32 lo = ((GameObject_s *)o)->top1528 * ((GameObject_s *)o)->scale + ((GameObject_s *)o)->position.min[1];
    span = lo - hi;
  }
  if ((*(u32 *)(((GameObject_s *)o)->character_data_54_ + 4) & 0x2000) == 0 &&
      (*(u32 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x148) &
       0x10000000) == 0) {
    k8 = 0.25f;
    k18 = 0.875f;
    kc = 0.625f;
  } else {
    k8 = 0.15f;
    k18 = 0.9f;
    kc = 0.5f;
  }
  step = ((*(u32 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x13c) &
           0x4000000) != 0 ||
          (*(u32 *)(((GameObject_s *)o)->character_data_54_ + 4) & 0x2000) != 0)
             ? 1
             : 0;
  hang = (((GameObject_s *)o)->b24f >= 0 && ((GameObject_s *)o)->b24f < 0x11 &&
          (TerLayer[((GameObject_s *)o)->b24f].flags & 8) != 0)
             ? 1
             : 0;
  if ((hang || ((GameObject_s *)o)->b24f == 6) && ((GameObject_s *)o)->f220 > hi &&
      hi - (((GameObject_s *)o)->position.min[1] - ((GameObject_s *)o)->v8c.min[1]) >= ((GameObject_s *)o)->f220) {
    if (((GameObject_s *)o)->vel[1] < -1.0f) {
      O65_DEBRIS(hang ? g_unk009665f0 : g_unk009665f8);
    }
    FUN_0065c900((Obj0065c900 *)o);
  }
  who = ((GameObject_s *)o)->context_id;
  if (who == g_unk00960574) {
    f32 t;
    ((GameObject_s *)o)->loc[27].m21 = 0.0f;
    t = ((GameObject_s *)o)->f98c + FRAMETIME;
    ((GameObject_s *)o)->f98c = t;
    if (((GameObject_s *)o)->b24f == 6 && !step) {
      ((GameObject_s *)o)->character_context = 0xff;
    } else if (!hang && ((GameObject_s *)o)->b24f != 6) {
      ((GameObject_s *)o)->character_context = 0xff;
    } else {
      char *def = ((GameObject_s *)o)->character_data_54_;
      if ((*(u32 *)(def + 4) & 0x2000) == 0 && t >= 0.6f &&
          (*(u32 *)(*(char **)(def + 0x24) + 0x144) & 0x2000) == 0 &&
          (*(u32 *)(*(char **)&((GameObject_s *)o)->aux + 8) & ((u32)GAMEPAD_JUMP)) != 0 &&
          hi + k18 * span > ((GameObject_s *)o)->f220) {
        FUN_005cf760(o, 0, 0x62);
        if (g_unk00ad1dbc > 0.0f)
          ((GameObject_s *)o)->vel[1] = g_unk00ad1dbc;
        ((GameObject_s *)o)->flags1310 |= 0x8000;
        O65_DEBRIS(hang ? g_unk009665f0 : g_unk009665f8);
        FUN_00439bf0((GameObject_s *)o, &((GameObject_s *)o)->v80, 1);
        if (g_unk00ad1dc0 != 0 && g_unk00ad1dc0(o) != 0)
          ((GameObject_s *)o)->flags9e4 |= 0x40000;
      } else {
        if (((GameObject_s *)o)->ground_flags != 0 && hi + kc * span > ((GameObject_s *)o)->f220) {
          if (((Obj0065c5e0 *)o)->Check() == 0) {
            char *c2 = *(char **)(def + 0x24);
            if ((*(u32 *)(c2 + 0x148) & 0x2000000) == 0 &&
                (*(u32 *)(c2 + 0x14c) & 0x2000) == 0) {
              ((GameObject_s *)o)->character_context = 0xff;
            } else {
              ((GameObject_s *)o)->ground_flags = 0;
              ((GameObject_s *)o)->vel[1] = -1.0f;
            }
          }
        } else if (hi + k8 * span > ((GameObject_s *)o)->f220) {
          char *c2 = *(char **)(def + 0x24);
          if ((*(u32 *)(c2 + 0x148) & 0x2000000) == 0 &&
              (*(u32 *)(c2 + 0x14c) & 0x2000) == 0) {
            ((GameObject_s *)o)->character_context = 0xff;
            O65_DEBRIS(hang ? g_unk009665f0 : g_unk009665f8);
          }
        }
      }
    }
    if (((GameObject_s *)o)->character_context == 0xff) {
      FUN_0065c900((Obj0065c900 *)o);
      return;
    }
    if (((GameObject_s *)o)->context_id != g_unk00960574)
      return;
    {
      f32 w;
      u8 st = ((GameObject_s *)o)->b9d9;
      if (st == 2) {
        ((Obj0065c570 *)o)->Tick();
      } else if (st == 1) {
        f32 *p;
        ((GameObject_s *)o)->rows[2].min[0] = 0.0f;
        p = AnimPlaying(&((GameObject_s *)o)->anim_packet, ((GameObject_s *)o)->s9d0, 1, 0);
        if (p != 0) {
          i32 done = 0;
          w = AnimListFrame(((GameObject_s *)o)->model,
                            ((GameObject_s *)o)->s9d0, 0);
          u32 flags = ((GameObject_s *)o)->flags9e4;
          u32 bit6 = (flags >> 6) & 1;
          f32 t2;
          if (bit6 == 0 && w >= 1.0f && *p >= w)
            done = 1;
          t2 = ((GameObject_s *)o)->rows[3].min[2] - FRAMETIME;
          ((GameObject_s *)o)->rows[3].min[2] = t2;
          if (t2 <= 0.0f) {
            ((GameObject_s *)o)->b9d9 = 0;
            if (bit6 == 0)
              done = 1;
          }
          if (done) {
            ((GameObject_s *)o)->flags9e4 = flags | 0x40;
            FUN_0063a750((GameObject_s *)o,
                         (GameObject_s *)((GameObject_s *)o)->p9a8, 0.5f, 0.5f);
          }
        }
      } else {
        if ((*(u32 *)(*(char **)&((GameObject_s *)o)->aux + 8) & ((u32)GAMEPAD_ACTION)) !=
                0 &&
            ((GameObject_s *)o)->rows[2].min[1] == 0.0f && st == 0 && g_unk00961a9c != -1 &&
            (*(i32 **)(((GameObject_s *)o)->f50 + 0xc))[g_unk00961a9c] != 0 &&
            AnimPlaying(&((GameObject_s *)o)->anim_packet, g_unk00961a9c, 1, 1) == 0) {
          CONTEXTOPPONENT_s opp;
          ((GameObject_s *)o)->rows[2].min[0] = 0.0f;
          ((GameObject_s *)o)->b9d9 = 1;
          ((GameObject_s *)o)->s9d0 = g_unk00961a9c;
          ((GameObject_s *)o)->flags9e4 &= 0xffffffbf;
          ((GameObject_s *)o)->rows[3].min[2] = AnimDuration(
              ((GameObject_s *)o)->type15b0, ((GameObject_s *)o)->s9d0, 0.0f, 0.0f, 1);
          SelectOpponent((GameObject_s *)o, 2.0f, 0.75f, 1, 0,
                         (CONTEXTOPPONENT_s *)&opp, 3);
          *(u32 *)&((GameObject_s *)o)->force_target = opp.a;
          ((GameObject_s *)o)->blowup_target_9ac = opp.b;
          ((GameObject_s *)o)->b9b0 = opp.c;
        } else if (((GameObject_s *)o)->rows[2].min[0] > 0.0f) {
          f32 v;
          u32 b26;
          if ((*(u32 *)(*(char **)&((GameObject_s *)o)->aux + 8) & ((u32)GAMEPAD_JUMP)) != 0)
            ((GameObject_s *)o)->flags1418 |= 0x4000000;
          v = Unk_0065c6a0(o);
          if (v < ((GameObject_s *)o)->height * 0.75) {
            ((GameObject_s *)o)->rows[2].min[0] = 0.0f;
          } else {
            if (((GameObject_s *)o)->rows[2].min[0] > 2.5f)
              w = 1.0f - (((GameObject_s *)o)->rows[2].min[0] - 2.5) * 2.0;
            else if (((GameObject_s *)o)->rows[2].min[0] > 0.5f)
              w = 1.0f;
            else
              w = ((GameObject_s *)o)->rows[2].min[0] * 2.0;
            b26 = (((GameObject_s *)o)->flags1418 >> 26) & 1;
            ((GameObject_s *)o)->rows[2].min[1] = v * w;
            if (b26 && ((GameObject_s *)o)->rows[2].min[0] * 2.0 > w)
              ((GameObject_s *)o)->rows[2].min[0] = 0.5f;
            if ((*(u32 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x144) &
                 0x10) == 0 ||
                ((GameObject_s *)o)->rows[2].min[0] * 2.0 > w || b26)
              ((GameObject_s *)o)->rows[2].min[0] = ((GameObject_s *)o)->rows[2].min[0] - FRAMETIME;
          }
        } else {
          if ((((GameObject_s *)o)->b9d9 == 0 &&
               (*(u32 *)(*(char **)&((GameObject_s *)o)->aux + 8) &
                ((u32)GAMEPAD_SPECIAL)) != 0 &&
               (*(u32 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x148) &
                0x40000000) != 0 &&
               Unk_0065c4c0(o) == 0 && g_unk00ad1db8 != 0) ||
              ((*(u32 *)(*(char **)&((GameObject_s *)o)->aux + 8) & ((u32)GAMEPAD_JUMP)) !=
                   0 &&
               (*(u8 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x144) &
                0x10) != 0)) {
            if (((*(u32 *)(((GameObject_s *)o)->character_data_54_ + 4) & 0x40002010) == 0 &&
                 (*(u32 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x13c) &
                  0x800) == 0) ||
                (*(u8 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x144) &
                 0x10) != 0) {
              f32 v = Unk_0065c6a0(o);
              ((GameObject_s *)o)->rows[2].min[1] = v;
              if ((*(u32 *)(*(char **)&((GameObject_s *)o)->aux + 8) &
                   ((u32)GAMEPAD_JUMP)) != 0)
                ((GameObject_s *)o)->flags1418 &= 0xfbffffff;
              if (v > ((GameObject_s *)o)->height) {
                ((GameObject_s *)o)->rows[2].min[0] = 3.0f;
                if ((*(u8 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x144) &
                     0x10) != 0)
                  GameAudio_PlaySfx(0xbd, &((GameObject_s *)o)->v80, 0, 0);
              }
            }
          }
        }
      }
    }
    if (((GameObject_s *)o)->b9d9 != 1)
      FUN_0065c720((Obj65c720 *)o);
    if (((GameObject_s *)o)->rows[2].min[0] <= 0.0f)
      ((GameObject_s *)o)->rows[2].min[1] = 0.0f;
    return;
  }
  if (((GameObject_s *)o)->dead == 0 &&
      (g_unk00960488 == -1 || who != g_unk00960488) &&
      (hang || (((GameObject_s *)o)->b24f == 6 && step)) &&
      hi + k8 * span < ((GameObject_s *)o)->f220 &&
      ((Obj0065c5e0 *)o)->Check() != 0 &&
      !(((GameObject_s *)o)->ground_flags != 0 && hi + kc * span > ((GameObject_s *)o)->f220) &&
      !(g_unk0096049c != -1 && who == g_unk0096049c &&
        ((GameObject_s *)o)->vel[1] > 0.0f) &&
      !(g_unk0096048c != -1 && who == g_unk0096048c) &&
      !(g_unk009604a0 != -1 && who == g_unk009604a0) &&
      !(g_unk00960494 != -1 && who == g_unk00960494 &&
        ((GameObject_s *)o)->collision_max.min[1] - 0.025 >= ((GameObject_s *)o)->f220) &&
      !(g_unk009604c4 != -1 && who == g_unk009604c4)) {
    ((GameObject_s *)o)->loc[27].m21 += FRAMETIME;
    if (Unk_0065c4c0(o) != 0 &&
        (g_unk00960578 == -1 ||
         (who != g_unk00960578 && (((GameObject_s *)o)->flags1418 & 0x4000) == 0)) &&
        (*(u8 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x144) & 0x10) ==
            0) {
      if ((((GameObject_s *)o)->flags1310 & 0x2000000) == 0)
        FUN_0065c900((Obj0065c900 *)o);
      if (g_unk0096049c != -1 && ((GameObject_s *)o)->context_id == g_unk0096049c)
        ((GameObject_s *)o)->character_context = 0xff;
      if (((GameObject_s *)o)->character_context == 0xff && ((GameObject_s *)o)->loc[27].m21 >= 0.3f &&
          (*(u32 *)(*(char **)&((GameObject_s *)o)->aux + 4) & ((u32)GAMEPAD_JUMP)) != 0 &&
          (*(u8 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x144) & 0x10) ==
              0) {
        ((GameObject_s *)o)->vel[1] =
            SeekLinearF(((GameObject_s *)o)->vel[1], 0.6f, (f32)(FRAMETIME * 3.0));
      }
      GameAudio_PlaySfx(0xb2, &((GameObject_s *)o)->v80, 0, 0);
      return;
    }
    Player_ClearContext((GameObject_s *)o, 0);
    ((GameObject_s *)o)->f_9dc = ((GameObject_s *)o)->character_context;
    ((GameObject_s *)o)->character_context = (u8)g_unk00960574;
    ((GameObject_s *)o)->f98c = 0.0f;
    ((GameObject_s *)o)->f998 = 0.0f;
    ((GameObject_s *)o)->rows[2].min[0] = 0.0f;
    ((GameObject_s *)o)->rows[2].min[1] = 0.0f;
    ((GameObject_s *)o)->b9d9 = 0;
    FUN_0065c720((Obj65c720 *)o);
    FastWeaponIn((GameObject_s *)o, 0);
    FUN_004c6fa0((Unk4c6980Obj *)o, 0);
    if (GameTimer.time_elapsed >= 0.1f) {
      FUN_0065c900((Obj0065c900 *)o);
      if (g_unk00aca588 != 0) {
        GameAudio_PlaySfx(0x61, &((GameObject_s *)o)->v80, 0, 0);
        O65_DEBRIS(g_unk009665f4);
      }
    }
    return;
  }
  ((GameObject_s *)o)->loc[27].m21 = 0.0f;
  if ((((GameObject_s *)o)->flags1310 & 0x2000000) != 0 && Unk_0065c4c0(o) != 0 &&
      (g_unk009604c4 == -1 || who != g_unk009604c4)) {
    FUN_005cf760(o, 0, 0x62);
    if (g_unk00ad1dbc > 0.0f)
      ((GameObject_s *)o)->vel[1] = g_unk00ad1dbc;
    ((GameObject_s *)o)->flags1310 |= 0x8000;
    if (hang || (((GameObject_s *)o)->b24f == 6 && step)) {
      O65_DEBRIS(hang ? g_unk009665f0 : g_unk009665f8);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00967808
i32 (*g_unk00967808)(char *obj,
                     nuvec_s *v) = (i32(*)(char *, nuvec_s *))Unk0065ca80;
