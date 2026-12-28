// batman/unk_004b5e80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_004b5e80_api.h"

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

#include "../gameapi/apiobject_unk_api.h"
#include "../gameapi/gamelib/terrain_api.h"
#include "../gameapi/gamepads_unk_api.h"
#include "../gameapi/gameliball_api.h"
#include "../gameapi/terrain_unk_api.h"
#include "../gameapi/unk_005cf5c0_api.h"
#include "../gameapi/unk_0062bf50_api.h"
#include "../gameapi/utilities_unk_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "gameobjects_unk_api.h"
#include "unk_005b9e30_api.h"
#include "unk_005e4dd0_api.h"

// FUNCTION: LEGOBATMAN 0x004b5e80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004b5e80(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk4b5eb0View {
  char pad0[0x148];
  u32 flags;
};

struct GAMECHARACTERDATA_s;
// FUNCTION: LEGOBATMAN 0x004b5eb0
i32 GetUnk4b5eb0Flag(Unk4b5eb0View *p) {
  if (p != 0)
    return (p->flags >> 26) & 1;
  return 0;
}

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
struct Unk4b5ed0Slot {
  nuvec_s pos;
  char pad[0x40 - 12];
};
struct Unk4b5ed0Data {
  char pad0[0x214];
  i8 slot214;
};
struct Unk4b5ed0Mid {
  char pad0[0x24];
  Unk4b5ed0Data *data;
};
struct Unk4b5ed0Obj {
  char pad0[0x54];
  Unk4b5ed0Mid *mid;
  char pad58[0x190 - 0x58];
  nuvec_s pos190;
  char pad19c[0xbc8 - 0x19c];
  Unk4b5ed0Slot slots[1];
};

// FUNCTION: LEGOBATMAN 0x004b5ed0
void GetUnk4b5ed0Pos(Unk4b5ed0Obj *obj, nuvec_s *out) {
  i8 s = obj->mid->data->slot214;
  if (s != -1) {
    *out = obj->slots[s].pos;
  } else {
    *out = obj->pos190;
  }
}

struct GameObject_s;
#include "../nu2api/numath/nuvec.h"
#include "../gameapi/gameobject_unk.h"
#include "worldinfo_unk.h"
struct Unk4b5f50Inner {
  char pad0[0x8fc];
  i32 effect;
};
struct Unk4b5f50Mid {
  char pad0[8];
  Unk4b5f50Inner *inner;
};
struct Unk4b5f50Obj {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x1298 - 0x8c];
  i32 light;
};
extern "C++" i32 rtlDynamicEnable(i32 id, i32 enabled);
extern "C++" i32 rtlDynamicSetRadii(i32 id, f32 inner, f32 outer);
extern "C++" i32 rtlDynamicSetColours(i32 id, nuvec_s *colour,
                                      nuvec_s *secondary);
extern "C++" i32 rtlDynamicSetPos(i32 id, nuvec_s *position);
// GLOBAL: LEGOBATMAN 0x009caf2c
i32 g_unk009caf2c; // another lightning_type
// GLOBAL: LEGOBATMAN 0x00941534
f32 Unk941534 = 0.03f;
// GLOBAL: LEGOBATMAN 0x00941538
f32 Unk941538 = 0.2f;
// GLOBAL: LEGOBATMAN 0x0094153c
f32 Unk94153c = 0.01f;
// GLOBAL: LEGOBATMAN 0x00941540
f32 Unk941540 = 0.1f;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

struct WORLDINFO_s;
// FUNCTION: LEGOBATMAN 0x004b5f50
// Force-lightning bolt between two points: dynamic light, laser, debris at
// each end.
void FUN_004b5f50(WORLDINFO_s *world, Unk4b5f50Obj *obj, nuvec_s *a, nuvec_s *b,
                  f32 prob) {
  nuvec_s delta;
  nuvec_s colour;
  nuvec_s position;
  nuvec_s ray;
  nuvec_s hit;
  f32 radius;
  rtlDynamicEnable(obj->light, 1);
  radius = NuVecDist(b, a, &delta) * 0.5;
  rtlDynamicSetRadii(obj->light, radius, radius + 0.5);
  colour.y = qrand() < 0x8000 ? 2.0f : 0.25f;
  colour.z = colour.x = 0.0f;
  rtlDynamicSetColours(obj->light, &colour, 0);
  position.x = delta.x * 0.5 + obj->pos.x;
  position.y = delta.y * 0.5 + obj->pos.y;
  position.z = 0.5 * delta.z + obj->pos.z;
  rtlDynamicSetPos(obj->light, &position);
  if (prob == 0.0f || prob < 2.5f) {
    NuLgtLaser(g_unk009caf2c, Unk941534, Unk941538, Unk94153c, a, &delta,
               0xff00f000, Unk941540, radius);
  } else if ((f64)qrand() > (prob - 2.5) / 2.5 * 52428.8f) {
    NuLgtLaser(g_unk009caf2c, Unk941534, Unk941538, Unk94153c, a, &delta,
               0xff00f000, Unk941540, radius);
  }
  ray = delta;
  if (NewRayCastScaleYMask(a, &ray, 0.0f, 1.0f, 0, 0)) {
    NuVecAdd(&hit, a, &ray);
    AddVariableShotDebrisEffectTimed1(
        ((WORLDINFO_s *)world)->mid->inner->effect, &hit, 60, FRAMETIME, 0,
        0, 0);
  }
  NuVecNeg(&ray, &delta);
  if (NewRayCastScaleYMask(b, &ray, 0.0f, 1.0f, 0, 0)) {
    NuVecAdd(&hit, b, &ray);
    AddVariableShotDebrisEffectTimed1(
        ((WORLDINFO_s *)world)->mid->inner->effect, &hit, 60, FRAMETIME, 0,
        0, 0);
  }
}



struct Unk4b62e0Mid {
  char pad0[0x564];
  i32 f564;
};
struct Unk4b62e0P50 {
  char pad0[0xc];
  Unk4b62e0Mid *mid;
};
// FUNCTION: LEGOBATMAN 0x004b62e0
void FUN_004b62e0(GameObject_s *obj) {
  char *o = (char *)obj;
  u32 flags = *(u32 *)(o + 0x1418);
  u32 t = (*(u32 *)(o + 0x1fc) ^ (flags >> 11)) & 2;
  *(u32 *)(o + 0x1fc) ^= t;
  *(i32 *)(o + 0x115c) = 0;
  if ((flags >> 11) & 1) {
    *(u32 *)(o + 0x1418) = flags & ~0x800;
    Lever_Release(obj);
    if ((*(Unk4b62e0Mid **)(*(char **)(o + 0x50) + 0xc))->f564 != 0) {
      *(char *)(o + 0x9db) = 0x77;
      *(u16 *)(o + 0x9d0) = 0x159;
      *(f32 *)(o + 0x98c) =
          AnimDuration(*(i16 *)(o + 0x15b0), 0x159, 0.0f, 0.0f, 1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004b63a0
void ReleaseTakeOverIfFlagged(GameObject_s *obj) {
  u32 flags = *(u32 *)((char *)obj + 0x1418);
  if ((flags & 0x800) || ((GameObject_s *)obj)->b9db == 'j' ||
      ((GameObject_s *)obj)->b9db == 'w') {
    ReleaseTakeOver(obj, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x004b63e0
void FUN_004b63e0(GameObject_s *p) {
  char c = p->b9db;
  if (c == 'j' || c == 'w') {
    ReleaseTakeOver((GameObject_s *)p, 1);
  }
}

void TakeOverGameObject(GameObject_s *obj, GameObject_s *target, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x004b6410
i32 FUN_004b6410(GameObject_s *a, GameObject_s *b, i32, i32) {
  char *pa = (char *)a;
  char *pb = (char *)b;
  char c;
  TakeOverGameObject(a, b, 1, 1);
  u32 f = *(u32 *)(pa + 0x1fc);
  u32 t = (f << 11) ^ *(u32 *)(pa + 0x1418);
  *(u8 *)(pa + 0x9db) = 0x6a;
  *(u16 *)(pa + 0x9d0) = 0x118;
  *(u32 *)(pa + 0x1418) ^= t & 0x1000;
  *(u32 *)(pa + 0x1fc) = f | 2;
  *(u32 *)(pb + 0x1418) |= 0x800;
  if (*(i32 *)(*(char **)(*(char **)(pb + 0x50) + 0xc) + 0x568) != 0) {
    *(char *)(pb + 0x9db) = 0x77;
    *(u16 *)(pb + 0x9d0) = 0x15a;
    *(f32 *)(pb + 0x98c) =
        AnimDuration(*(i16 *)(pb + 0x15b0), 0x15a, 0.0f, 0.0f, 1);
  }
  c = *(char *)(pa + 0x1f8) & 5;
  *(char *)(pa + 0x15ae) = c;
  *(u32 *)(pa + 0x1f8) = (~(i32)c & *(u32 *)(pa + 0x1f8)) | 4;
  c = *(char *)(pb + 0x1f8) & 5;
  *(char *)(pb + 0x15ae) = c;
  *(u32 *)(pb + 0x1f8) = (~(i32)c & *(u32 *)(pb + 0x1f8)) | 4;
  *(char *)(pb + 0x15c7) = 3;
  return 1;
}

struct Unk4b6540Data {
  char pad0[0x148];
  u32 flags148;
  char pad14c[0x1f0 - 0x14c];
  i8 slot1f0;
};
struct Unk4b6540Mid {
  char pad0[0x24];
  Unk4b6540Data *data;
};

struct Unk5e6150Obj;
void Hint_SetComplete(i32 id);
struct WORLDINFO_s;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;
// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x00960e8c
extern i32 g_unk00960e8c;
// GLOBAL: LEGOBATMAN 0x009c61d4
extern u32 g_unk009c61d4;

// FUNCTION: LEGOBATMAN 0x004b6540
void FUN_004b6540(GameObject_s *obj_, i32 flag) {
  GameObject_s *obj = (GameObject_s *)obj_;
  WORLDINFO_s *world;
  GameObject_s *best_target = 0;
  GameObject_s *target;
  GameObject_s *candidate;
  f32 best = 3.0f;
  f32 dist;
  f32 timer;
  nuvec_s own;
  nuvec_s other;
  i32 index;
  world = WorldInfo_CurrentlyActive();
  if (obj == 0)
    return;
  if (obj->b9db == 0x77) {
    timer = obj->f98c - FRAMETIME;
    obj->f98c = timer;
    if (timer <= 0.0f)
      obj->b9db = 0xff;
    return;
  }
  if (obj->flags1418 & 0x800) {
    target = obj->p1158;
    if (target == 0 || target->b9db != 0x6a ||
        (target->flags1fc & 0x1000) == 0 || target->dead != 0) {
      ReleaseTakeOver((GameObject_s *)obj, 1);
      obj->flags1418 &= ~0x800;
      return;
    }
    return;
  }
  if (obj->b9db == 0x6a) {
    target = obj->p1158;
    if (target != 0 && (target->flags1418 & 0x800) &&
        (target->flags1fc & 0x1000) && target->dead == 0) {
      dist = NuVecDist(&obj->v80, &target->v80, 0);
      if (dist > 5.0f) {
        ReleaseTakeOver((GameObject_s *)obj, 1);
        target->flags1418 &= ~0x800;
      }
      GameAudio_PlaySfx(0xba, &obj->v80, 0, 0);
      if (obj->dynamic_light_id != -1) {
        i8 slot = obj->mid_54->data->slot1f0;
        if (slot != -1) {
          Unk4b6540Slot *s = &obj->slots[slot];
          ((i32 *)&own)[0] = ((i32 *)&obj->slots[slot])[0];
          ((i32 *)&own)[1] = ((i32 *)s)[1];
          ((i32 *)&own)[2] = ((i32 *)s)[2];
        } else {
          ((i32 *)&own)[0] = ((i32 *)&obj->upper_position)[0];
          ((i32 *)&own)[1] = ((i32 *)&obj->upper_position)[1];
          ((i32 *)&own)[2] = ((i32 *)&obj->upper_position)[2];
        }
        GetUnk4b5ed0Pos((Unk4b5ed0Obj *)target, (nuvec_s *)&other);
        FUN_004b5f50(world, (Unk4b5f50Obj *)obj, &own, &other, dist);
      }
      return;
    }
    obj->b9db = 0xff;
    return;
  }
  if ((obj->mid_54->data->flags148 & 0x4000000) == 0)
    return;
  if ((obj->flags1fc & 0x80) == 0)
    return;
  if (ObjLandReady((GameObject_s *)obj) == 0)
    return;
  candidate = (GameObject_s *)Obj;
  for (index = 0; index < HIGHGAMEOBJECT; index++, candidate++) {
    if ((candidate->flags1fc & 0x1000) && candidate->dead == 0 &&
        candidate->b254 != 0 && (candidate->flags1418 & 0x2000) &&
        candidate->b24c_24c == 0xff && (candidate->flags1418 & 0x800) == 0 &&
        candidate->b9db != 0x6a &&
        (g_unk00960578 == -1 || (candidate->b9db != g_unk00960578 &&
                                 (candidate->flags1418 & 0x4000) == 0))) {
      f32 d = NuVecDist(&obj->v80, &candidate->v80, 0);
      if (d < best) {
        g_unk009c61d4 |= 1;
        best = d;
        best_target = candidate;
      }
    }
  }
  if (best_target == 0)
    return;
  FUN_0062c880((char *)obj, (i32)best_target, 2);
  SetHeadTarget((HeadObj *)obj, &best_target->v80, 2, 2.0f, 5.0f, 10.0f);
  if (flag == 0)
    return;
  if (obj->b68 != obj->b64)
    return;
  Hint_SetComplete(g_unk00960e8c);
  if (FUN_004b6410((GameObject_s *)obj, (GameObject_s *)best_target, 1, 1) ==
      2) {
    obj->b9ed |= 0xc;
    obj->f9e8 = 1.0f;
    obj->p9f0 = best_target;
  }
}
