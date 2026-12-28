// gameapi/unk_00642690.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_00642690_api.h"

#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include "terrsurface.h"
#include "timer_unk.h"
#include <stdlib.h>

#include "../batman/players_unk_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nucore/numem_unk_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "../nu2api/nusound/nusound3_include_unk_api.h"
#include "gamepads_unk_api.h"
#include "gizmoblowups_unk_api.h"
#include "gameliball_api.h"
#include "unk_00584780_api.h"
#include "unk_00584780_vars.h"
#include "unk_005cf5c0_api.h"
#include "unk_0066e490_api.h"
#include "utilities_unk_api.h"
#include "carrying_unk_vars.h"
#include "addpart_unk.h"
#include "gameobject_unk.h"
#include "gizmoblowup_unk.h"
#include "plugsys_s.h"

// GLOBAL: LEGOBATMAN 0x00966720
i32 g_unk00966720 = 1;

// FUNCTION: LEGOBATMAN 0x00642690
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006426b0
static f32 NuFsignInline(f32 f);
// FUNCTION: LEGOBATMAN 0x006426e0
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00642820
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006428c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006428d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00642690(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsignInline(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_006426e0(f32 a) { return NuASin(a); }

// GLOBAL: LEGOBATMAN 0x00966734
f32 g_unk00966734[4] = {1.0f, 1.0f, 1.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00966744
extern f32 g_unk00966744;
// GLOBAL: LEGOBATMAN 0x00966748
extern f32 g_unk00966748;

// FUNCTION: LEGOBATMAN 0x006428f0
void FUN_006428f0(i32 flag, f32 s) {
  f32 t;
  f32 *p;
  if (s > 1.0f) {
    s = 1.0f;
  } else if (s < 0.0f) {
    s = 0.0f;
  }
  if (flag != 0) {
    t = NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
    g_unk00966734[0] =
        NuSinApprox((i32)((t + t) * 65536.0)) * g_unk00966748 + g_unk00966744;
    g_unk00966734[1] = g_unk00966734[0];
    if (s < 1.0f) {
      g_unk00966734[0] = (g_unk00966734[0] - 1.0f) * s + 1.0f;
    }
    t = NuFmod(GameTimer.time_elapsed, 1.5f);
    g_unk00966734[2] =
        NuSinApprox((i32)(t / 1.5 * 65536.0)) * g_unk00966748 + g_unk00966744;
    g_unk00966734[3] = g_unk00966734[0];
    return;
  }
  t = NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
  p = g_unk00966734;
  do {
    *p = NuSinApprox((i32)((t + t) * 65536.0)) * g_unk00966748 + g_unk00966744;
    t = (f32)(t + 0.125);
    if (t >= 0.5f) {
      t = (f32)(t - 0.5);
    }
    if (s < 1.0f) {
      *p = (*p - 1.0f) * s + 1.0f;
    }
    p++;
  } while ((iptr)p < (iptr)&g_unk00966744);
}

// GLOBAL: LEGOBATMAN 0x00ad1080
SUPERCARRYSLOT g_unk00ad1080[1];

// FUNCTION: LEGOBATMAN 0x00642ac0
SUPERCARRYSLOT *Unk_00642ac0(void *p) {
  if (!p)
    return 0;
  for (i32 i = 0; i < 1; i++) {
    if (g_unk00ad1080[i].active && g_unk00ad1080[i].object == p)
      return &g_unk00ad1080[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00642b40
SUPERCARRYSLOT *Unk_00642b40() {
  for (i32 i = 0; i < 1; i++) {
    if (!g_unk00ad1080[i].active)
      return &g_unk00ad1080[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00642b00
SUPERCARRYSLOT *SuperCarry_FindCoopCarryByObj(GameObject_s *key) {
  if (!key)
    return 0;
  for (i32 i = 0; i < 1; i++) {
    if (g_unk00ad1080[i].active && (g_unk00ad1080[i].carriers[0] == key ||
                                    g_unk00ad1080[i].carriers[1] == key))
      return &g_unk00ad1080[i];
  }
  return 0;
}

i32 (*CanSuperCarryFn)(char *);

// FUNCTION: LEGOBATMAN 0x00642b70
static i32 FUN_00642b70(void *key) {
  i32 i;
  i32 which;
  for (i = 0; i < 1; i++) {
    if (g_unk00ad1080[i].active) {
      if (g_unk00ad1080[i].carriers[0] == key) {
        which = 0;
        goto found;
      }
      if (g_unk00ad1080[i].carriers[1] == key) {
        which = 1;
        goto found;
      }
    }
  }
  return 0;
found:
  g_unk00ad1080[i].carriers[which] = 0;
  g_unk00ad1080[i].f_1 = 0;
  if (g_unk00ad1080[i].carriers[which == 0] == 0) {
    g_unk00ad1080[i].active = 0;
    g_unk00ad1080[i].f_4 = 0.0f;
    g_unk00ad1080[i].object = 0;
  }
  return 1;
}
i32 RotDiff(u16 current, u16 target);

// FUNCTION: LEGOBATMAN 0x00642c00
u32 FUN_00642c00(char *obj, void *special, u16 target, f32 *out, f32 *out2,
                 i16 *rot, f32 *size) {
  nuvec_s mn;
  nuvec_s mx;
  nuvec_s d;
  if (out == 0 || out2 == 0 || rot == 0 || size == 0) {
    return 0;
  }
  NuSpecialGetBounds((nuhspecial_s *)special, &mn, &mx);
  i32 raw = RotDiff(((GameObject_s *)obj)->move_angle, target);
  i32 diff = abs(raw);
  if (diff < 0x2000) {
    *rot = 0;
  } else if (diff > 0x6000) {
    *rot = (i16)0x8000;
  } else {
    u16 r = raw < 0 ? 0xc000 : 0x4000;
    *rot = r;
  }
  NuVecSub(&d, &mx, &mn);
  i16 s = *(i16 *)&((GameObject_s *)obj)->start_angle;
  if (s == 0x4000 || s == -0x4000) {
    if (d.x * (f64)0.8f > d.z) {
      *(i16 *)&((GameObject_s *)obj)->start_angle = s + 0x4000;
    }
  } else if (d.z * (f64)0.8f > d.x) {
    *(i16 *)&((GameObject_s *)obj)->start_angle = s + 0x4000;
  }
  if (*rot == 0) {
    out[0] = 0.0f;
    out[1] = -mn.y;
    out[2] = -mn.z;
    *size = NuFabs(mn.z) + NuFabs(mx.z);
  } else if (*rot == -0x8000) {
    out[0] = 0.0f;
    out[1] = -mn.y;
    out[2] = mx.z;
    *size = NuFabs(mn.z) + NuFabs(mx.z);
  } else if (*rot == -0x4000) {
    out[0] = 0.0f;
    out[1] = -mn.y;
    out[2] = mx.x;
    *size = NuFabs(mn.x) + NuFabs(mx.x);
  } else {
    *rot = 0x4000;
    out[0] = 0.0f;
    out[1] = -mn.y;
    out[2] = -mn.x;
    *size = NuFabs(mn.x) + NuFabs(mx.x);
  }
  out2[0] = out[0];
  out2[1] = (mx.y - mn.y) * 0.5 + out[1];
  out2[2] = out[2];
  return target;
}

extern f32 g_unk009ca98c;
i32 g_unk00ad10a4;
extern "C" void NewTerrPlatformsOff(void);
extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00960a28
extern i32 g_unk00960a28;
// GLOBAL: LEGOBATMAN 0x00960a2c
extern i16 g_unk00960a2c[];
// GLOBAL: LEGOBATMAN 0x00960e14
extern i32 g_unk00960e14;
void Hint_SetComplete(i32 id);

// FUNCTION: LEGOBATMAN 0x00642e40
static i32 FUN_00642e40(f32 *from, char *inner, char *pos, u16 rot, char flag) {
  f32 dist;
  f32 a[3];
  f32 c[3];
  char *hit = (char *)Plug_FindNearest(
      (Unk66e8b0List *)*(void **)(((char *)WORLD) + 0x52f8), (nuvec_s *)pos,
      &dist, 1, ((GIZMOBLOWUP_s *)inner)->saa, 0);
  if (hit != 0 && dist < ((PLUG_s *)hit)->f40 * ((PLUG_s *)hit)->f40) {
    if (from != 0) {
      i32 i;
      a[0] = from[0];
      a[1] = from[1] + (f64)0.1f;
      a[2] = from[2];
      i = 0;
      if (g_unk00960a28 > 0) {
        do {
          f32 t = (f32)i / (g_unk00960a28 - 1);
          c[0] = t * (((PLUG_s *)hit)->position.min[0] - a[0]) + a[0];
          c[1] = a[1] + t * (((PLUG_s *)hit)->position.min[1] - a[1]);
          c[2] = a[2] + (((PLUG_s *)hit)->position.min[2] - a[2]) * t;
          AddVariableShotDebrisEffect(
              *(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) +
                       g_unk00960a2c[i] * 0x14),
              (nuvec_s *)c, 1, 0, 0);
          AddVariableShotDebrisEffect(
              *(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) +
                       g_unk00960a2c[i] * 0x14),
              (nuvec_s *)a, 1, 0, 0);
          i++;
        } while (i < g_unk00960a28);
      }
    }
    Plug_MakeDrawMtx((PLUG_s *)hit, (numtx_s *)inner);
    Plug_Plug((Unk66ebf0 *)hit, 0, ((GIZMOBLOWUP_s *)inner)->saa);
    ((PLUG_s *)hit)->i28 =
        (i32)(inner - *(char **)(((char *)WORLD) + 0x5230)) / 300;
    Hint_SetComplete(g_unk00960e14);
    GizmoBlowUp_AddEffects(&((PLUG_s *)hit)->position, (GIZMOBLOWUP_s *)inner,
                           0, 3, 0);
    GameAudio_PlaySfx(0x51, &((PLUG_s *)hit)->position, 0, 0);
    if (*(u8 *)(hit + 0x26) & 8) {
      GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 1);
    } else {
      GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 0);
    }
    ((GIZMOBLOWUP_s *)inner)->flags =
        (((GIZMOBLOWUP_s *)inner)->flags & 0x9fffffff) | 0x10010000;
    return 1;
  }
  if (flag == 0) {
    if (g_unk00966720 != 0) {
      NuMtxSetRotationY((numtx_s *)inner, rot);
      ((GIZMOBLOWUP_s *)inner)->rot_y = rot;
    } else {
      *(numtx_s *)inner = (*(numtx_s *)&numtx_identity);
    }
    NuMtxTranslate((numtx_s *)inner, (nuvec_s *)pos);
    ((GIZMOBLOWUP_s *)inner)->flags =
        (((GIZMOBLOWUP_s *)inner)->flags & 0x9fffffff) | 0x800000;
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 1);
    ((GIZMOBLOWUP_s *)inner)->flags |= 0x10000;
  }
  return 0;
}
struct nuhspecial_s;
struct numtx_s;

struct GAMECAMERA_s;
struct GIZMOBLOWUP_s;
struct GameObject_s;

// Per-frame hit handling of a thrown part: bounces it, or breaks it (and its
// blowup), then shakes the camera by the impact speed.
// FUNCTION: LEGOBATMAN 0x006430b0
void FUN_006430b0(char *obj) {
  f32 speed = NuVecMag(&((PART_s *)obj)->v80);
  char *inner = *(char **)&((PART_s *)obj)->force_flags;
  GameAudio_PlaySfx(0x97, &((PART_s *)obj)->pos, 0, 0);
  if (((PART_s *)obj)->flags148 & 0x8000) {
    KillPart((PART_s *)obj, 0);
    if (inner != 0) {
      GizmoBlowupBlowup((GIZMOBLOWUP_s *)inner, 0, -1, 0, 0, 0);
    }
  } else if (((PART_s *)obj)->scale_time >= 3.0f &&
             ((PART_s *)obj)->impact_normal.min[1] > 0.5f) {
    KillPart((PART_s *)obj, 0);
  } else if (inner != 0 && (*(u8 *)&((GIZMOBLOWUP_s *)inner)->sa8 & 1)) {
    i32 info = -1;
    NewTerrPlatformsOff();
    if (GameShadow(0, &((PART_s *)obj)->pos, g_unk009ca98c, -1) != 2000000.0) {
      info = ShadowInfo();
      EShadowInfo();
    }
    if (((((PART_s *)obj)->flags148 & 0x10) ||
         ((u32)info <= 0x1f && (TerSurface[info].flags & 0x40450)) ||
         (*(i8 *)&((PART_s *)obj)->surface219 >= 0 &&
          *(i8 *)&((PART_s *)obj)->surface219 < 0x20 &&
          (TerSurface[*(i8 *)&((PART_s *)obj)->surface219].flags & 0x40450))) &&
        ((PART_s *)obj)->reflection_height < 5.0f) {
      nuvec_s v;
      NuMemCpy(&v, obj + 0x80, 0xc);
      v.y = 0.0f;
      NuVecNorm(&v, &v);
      NuVecScale(&v, &v, (5.0 - ((PART_s *)obj)->reflection_height) * 0.1f);
      NuVecAdd(&((PART_s *)obj)->v80, &v, &((PART_s *)obj)->v80);
      ((PART_s *)obj)->v80.min[1] += 0.6f;
      ((PART_s *)obj)->reflection_height += 1.0f;
      return;
    }
    if (((PART_s *)obj)->reflection_height == 5.0f) {
      ((PART_s *)obj)->reflection_height += 1.0f;
    }
    f32 m[16];
    nuvec_s mn;
    nuvec_s mx;
    NuSpecialGetBounds((nuhspecial_s *)(((GIZMOBLOWUP_s *)inner)->pb0 + 0x30),
                       &mn, &mx);
    NuMemCpy(m, obj, 0x40);
    f32 y = ((PART_s *)obj)->radius + mn.y;
    m[13] -= y;
    NuMemCpy(inner, m, 0x40);
    NuMemCpy(obj, m, 0x40);
    KillPart((PART_s *)obj, 0);
    if (g_unk00ad10a4 != 0 || ((PART_s *)obj)->reflection_height > 5.0f) {
      GizmoBlowupBlowup((GIZMOBLOWUP_s *)inner, 0, -1, 0, 0, 0);
      GizmoBlowupAddDefaultExplosionDebris(&((PART_s *)obj)->pos);
      GizmoBlowUp_AddEffects(&((PART_s *)obj)->pos, (GIZMOBLOWUP_s *)inner, 1,
                             3, 0);
    }
  }
  if (speed >= 4.0f) {
    speed = 1.0f;
  } else {
    speed *= 0.25;
  }
  if (speed > 0.0f) {
    GameCam_Judder(0, speed * 0.3f, qrand() < 0x8000 ? 0 : 2,
                   &((PART_s *)obj)->pos);
  }
}

// Draws the object's special on the object's matrix, its bottom lifted to the
// matrix origin.
// FUNCTION: LEGOBATMAN 0x006433f0
i32 FUN_006433f0(char *obj) {
  f32 m[16];
  nuvec_s mn;
  nuvec_s mx;
  char *special = *(char **)(*(char **)(obj + 0x228) + 0xb0) + 0x30;
  NuSpecialGetBounds((nuhspecial_s *)special, &mn, &mx);
  NuMemCpy(m, obj, 0x40);
  f32 y = *(f32 *)(obj + 0xe0) + mn.y;
  m[13] -= y;
  NuSpecialDrawAt((nuhspecial_s *)special, (numtx_s *)m);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00643460
void FUN_00643460(char *obj) {
  char *inner = *(char **)(obj + 0x228);
  i32 layer = -1;
  i32 info = 0;
  char *pos;
  NewTerrPlatformsOff();
  if (GameShadow(0, (nuvec_s *)(pos = obj + 0x30), g_unk009ca98c, -1) !=
      2000000.0) {
    info = ShadowInfo();
    layer = EShadowInfo();
  }
  if ((*(u32 *)(obj + 0x148) & 0x10) ||
      ((u32)info <= 0x1f && (TerSurface[info].flags & 0x1001)) || layer == 3 ||
      layer == 6) {
    ((GIZMOBLOWUP_s *)inner)->fdc = 5.0f;
    ((GIZMOBLOWUP_s *)inner)->flags |= 0x800000;
    FUN_00642e40(0, inner, inner + 0x40, *(u16 *)(obj + 0x13e), 0);
    GizmoBlowupBlowup((GIZMOBLOWUP_s *)inner, 0, -1, 0, 0, 0);
    GizmoBlowUp_AddEffects((nuvec_s *)pos, (GIZMOBLOWUP_s *)inner, 1, 3, 0);
    GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)pos);
    return;
  }
  if (g_unk00ad10a4 == 0 && !(*(u8 *)&((GIZMOBLOWUP_s *)inner)->sa8 & 4) &&
      !(((GIZMOBLOWUP_s *)inner)->flags & 0x40000000)) {
    FUN_00642e40((f32 *)pos, inner, pos, *(u16 *)(obj + 0x13e), 0);
    return;
  }
  FUN_00642e40((f32 *)pos, inner, pos, *(u16 *)(obj + 0x13e), 0);
  if ((*(u32 *)(obj + 0x148) & 0x8000) || g_unk00ad10a4 != 0) {
    GizmoBlowUp_AddEffects((nuvec_s *)pos, (GIZMOBLOWUP_s *)inner, 0, 0xf, 0);
  }
}

extern "C" f32 EShadY;

// FUNCTION: LEGOBATMAN 0x006435c0
void FUN_006435c0(char *obj) {
  f32 shady = 2000000.0f;
  NewTerrPlatformsOff();
  nuvec_s *pos = &((PART_s *)obj)->pos;
  f32 ground = GameShadow(0, pos, g_unk009ca98c, -1);
  if (ground != 2000000.0) {
    shady = EShadY;
    if (shady != 2000000.0) {
      i32 layer = EShadowInfo();
      u32 flags;
      if ((u32)layer <= 0x10 &&
          !((flags = ((PART_s *)obj)->flags148) & 0x8000) &&
          ((PART_s *)obj)->pos.min[1] < shady) {
        u32 ct = *(volatile u32 *)&TerLayer[layer].flags;
        if ((ct & 9) != 0 || layer == 9) {
          ((PART_s *)obj)->flags148 = flags | 0x8000;
        }
      }
    }
  }
  PushAway(pos, ((PART_s *)obj)->radius * (f64)0.8f, 0, 0, 0, 0, 0, 3.0f, 5);
  if (((PART_s *)obj)->scale_time >= 6.0f) {
    char *inner = *(char **)&((PART_s *)obj)->force_flags;
    if (ground != 2000000.0 && shady == 2000000.0) {
      ((PART_s *)obj)->pos.min[1] = ground + ((PART_s *)obj)->radius;
    }
    KillPart((PART_s *)obj, 0);
    if (inner) {
      GizmoBlowupBlowup((GIZMOBLOWUP_s *)inner, 0, -1, 0, 0, 0);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00966754
extern u16 g_unk00966754;
// GLOBAL: LEGOBATMAN 0x00966758
extern u16 g_unk00966758;

// GLOBAL: LEGOBATMAN 0x009604fc
extern i32 LEGOCONTEXT_SUPERCARRY;
// GLOBAL: LEGOBATMAN 0x0096671c
i32 g_unk0096671c = 1;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;

// FUNCTION: LEGOBATMAN 0x00643720
i32 SuperCarry_BlowUp(iptr key, i32 arg) {
  u32 sv[3];
  numtx_s A;
  numtx_s B;
  numtx_s C;
  char *p;
  char *b;
  i32 i;
  i32 idx;
  f32 *fa = (f32 *)A.v;
  f32 *fb = (f32 *)B.v;
  f32 *fc = (f32 *)C.v;
  if (key == 0) {
    return 0;
  }
  for (i = 0; i < HIGHGAMEOBJECT; i++) {
    b = ((char *)Obj) + i * 0x1648;
    p = b + 0x9bc;
    if (!(*(i8 *)(p + 0x1f) == LEGOCONTEXT_SUPERCARRY && *(i32 *)p == key)) {
      continue;
    }
    idx = *(i8 *)(*(char **)(*(char **)(b + 0x54) + 0x24) + 0x208);
    if (idx != -1 && *(i32 *)(*(char **)(b + 0x50) + idx * 4 + 0x14) != 0) {
      if (g_unk0096671c != 0) {
        if (g_unk00966720 != 0) {
          NuMtxSetRotationY((numtx_s *)&A, *(u16 *)(b + 0x9ca));
        } else {
          A = (*(numtx_s *)&numtx_identity);
          A.v[0] = *(u32 *)(b + 0x94c);
          A.v[1] = *(u32 *)(b + 0x950);
          A.v[2] = *(u32 *)(b + 0x954);
          A.v[4] = *(u32 *)(b + 0x958);
          A.v[5] = *(u32 *)(b + 0x95c);
          A.v[6] = *(u32 *)(b + 0x960);
          A.v[8] = *(u32 *)(b + 0x964);
          A.v[9] = *(u32 *)(b + 0x968);
          A.v[10] = *(u32 *)(b + 0x96c);
        }
        NuMtxRotateY((numtx_s *)&A, *(u16 *)(b + 0x246));
        NuMtxTranslate((numtx_s *)&A, (nuvec_s *)(b + idx * 0x40 + 0xbc8));
      } else {
        A = *(numtx_s *)(b + idx * 0x40 + 0xb98);
      }
      idx = *(i8 *)(*(char **)(*(char **)(b + 0x54) + 0x24) + 0x209);
      if (idx != -1 && *(i32 *)(*(char **)(b + 0x50) + idx * 4 + 0x14) != 0) {
        sv[0] = A.v[12];
        sv[1] = A.v[13];
        sv[2] = A.v[14];
        if (g_unk0096671c == 0) {
          C = A;
          fc[12] = fc[13] = fc[14] = 0.0f;
          B = *(numtx_s *)(b + idx * 0x40 + 0xb98);
          fb[12] = fb[13] = fb[14] = 0.0f;
          QuatInterpolateRotationMatrix((numtx_s *)&A, (numtx_s *)&C,
                                        (numtx_s *)&B, 0.5f);
        }
        fa[12] = (*(f32 *)(b + idx * 0x40 + 0xbc8) + *(f32 *)&sv[0]) * 0.5;
        fa[13] = (*(f32 *)(b + idx * 0x40 + 0xbcc) + *(f32 *)&sv[1]) * 0.5;
        fa[14] = (*(f32 *)(b + idx * 0x40 + 0xbd0) + *(f32 *)&sv[2]) * 0.5;
      }
    } else {
      if (g_unk00966720 != 0) {
        NuMtxSetRotationY((numtx_s *)&A, *(u16 *)(b + 0x9ca));
      } else {
        A = (*(numtx_s *)&numtx_identity);
        A.v[0] = *(u32 *)(b + 0x94c);
        A.v[1] = *(u32 *)(b + 0x950);
        A.v[2] = *(u32 *)(b + 0x954);
        A.v[4] = *(u32 *)(b + 0x958);
        A.v[5] = *(u32 *)(b + 0x95c);
        A.v[6] = *(u32 *)(b + 0x960);
        A.v[8] = *(u32 *)(b + 0x964);
        A.v[9] = *(u32 *)(b + 0x968);
        A.v[10] = *(u32 *)(b + 0x96c);
      }
      NuMtxRotateY((numtx_s *)&A, *(u16 *)(b + 0x246));
      NuMtxTranslate((numtx_s *)&A, (nuvec_s *)(b + 0x80));
    }
    FUN_00642b70(b);
    *(u32 *)(b + 0x130c) |= 0x2000000;
    *(u8 *)(b + 0x9db) = 0xff;
    NewRumble((nupad_s *)**(void ***)(b + 0x112c), 0.6f, 0);
    GizmoBlowUp_AddEffects((nuvec_s *)&A.v[12],
                           (GIZMOBLOWUP_s *)*(char **)(b + 0x9bc), 0, arg, 0);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00643aa0
void FUN_00643aa0(char *obj, void *m, nuvec_s *out) {
  nuvec_s v;
  nuvec_s mn;
  nuvec_s mx;
  nuvec_s d;
  NuVecRotateY(out, &((GameObject_s *)obj)->rows[0],
               ((GameObject_s *)obj)->u246);
  NuSpecialGetBounds(
      (nuhspecial_s *)((char *)*(
                           char **)(*(char **)&((GameObject_s *)obj)->det +
                                    0xb0) +
                       0x30),
      &mn, &mx);
  NuVecSub(&d, &mx, &mn);
  i32 deg;
  if ((d.x + d.z) * (f64)0.1f > d.y) {
    deg = g_unk00966754;
  } else {
    deg = g_unk00966758;
  }
  NuVecScale(&d, &d, 0.5f);
  u16 s9ca = ((GameObject_s *)obj)->start_angle;
  mn.x = -d.x;
  mn.y = -d.y;
  mn.z = -d.z;
  mx.x = d.x;
  mx.y = d.y;
  mx.z = d.z;
  if (s9ca == 0) {
    NuMtxSetRotationX((numtx_s *)m, ((i16)deg * -0x10000) / 0x168);
    NuVecMtxTransform(&v, &mx, (numtx_s *)m);
    NuVecSub(&v, &v, &mx);
    NuVecRotateY(&v, &v, ((GameObject_s *)obj)->u246);
    NuVecAdd(out, out, &v);
  } else if (s9ca == 0x4000) {
    NuMtxSetRotationZ((numtx_s *)m, ((i16)deg * -0x10000) / 0x168);
    mn.y = mx.y;
    NuVecMtxTransform(&v, &mn, (numtx_s *)m);
    NuVecSub(&v, &v, &mn);
    NuVecRotateY(&v, &v, ((GameObject_s *)obj)->u246 - 0xc000);
    NuVecAdd(out, out, &v);
  } else if (s9ca == 0x8000) {
    NuMtxSetRotationX((numtx_s *)m, ((i16)deg * 0x10000) / 0x168);
    mn.y = mx.y;
    NuVecMtxTransform(&v, &mn, (numtx_s *)m);
    NuVecSub(&v, &v, &mn);
    NuVecRotateY(&v, &v, ((GameObject_s *)obj)->u246 - 0x8000);
    NuVecAdd(out, out, &v);
  } else {
    NuMtxSetRotationZ((numtx_s *)m, ((i16)deg * 0x10000) / 0x168);
    NuVecMtxTransform(&v, &mx, (numtx_s *)m);
    NuVecSub(&v, &v, &mx);
    NuVecRotateY(&v, &v, ((GameObject_s *)obj)->u246 - 0x4000);
    NuVecAdd(out, out, &v);
  }
  NuMtxRotateY((numtx_s *)m, s9ca);
}

// FUNCTION: LEGOBATMAN 0x00643d10
void FUN_00643d10(char *obj, f32 *out, f32 offset) {
  char *p = *(char **)(*(char **)(obj + 0x54) + 0x24);
  i32 a = *(signed char *)(p + 0x208);
  if (a != -1 && *(i32 *)(*(char **)(obj + 0x50) + a * 4 + 0x14) != 0) {
    u32 *s = (u32 *)(obj + 0xbc8 + (a << 6));
    ((u32 *)out)[0] = s[0];
    ((u32 *)out)[1] = s[1];
    ((u32 *)out)[2] = s[2];
    i32 b = *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x209);
    if (b != -1 && *(i32 *)(*(char **)(obj + 0x50) + b * 4 + 0x14) != 0) {
      char *t = obj + (b << 6);
      out[0] = (*(f32 *)(t + 0xbc8) - out[0]) * 0.5 + out[0];
      out[1] = (*(f32 *)(t + 0xbcc) - out[1]) * 0.5 + out[1];
      out[2] = (*(f32 *)(t + 0xbd0) - out[2]) * 0.5 + out[2];
    }
  } else {
    ((u32 *)out)[0] = *(u32 *)(obj + 0x80);
    ((u32 *)out)[1] = *(u32 *)(obj + 0x84);
    ((u32 *)out)[2] = *(u32 *)(obj + 0x88);
  }
  if (offset != 0.0f) {
    out[0] = NuSinApprox(*(u16 *)(obj + 0x246)) * offset + out[0];
    out[2] = NuSinApprox(*(u16 *)(obj + 0x246) + 0x4000) * offset + out[2];
  }
}

struct nuvec_s;

// FUNCTION: LEGOBATMAN 0x00643e20
void FUN_00643e20(char *obj, f32 *out, f32 *add) {
  f32 v[3];
  ((u32 *)out)[0] = ((GameObject_s *)obj)->v80.x_0;
  ((u32 *)out)[1] = ((GameObject_s *)obj)->v80.y_4;
  ((u32 *)out)[2] = ((GameObject_s *)obj)->v80.z_8;
  FUN_00643d10(obj, out, 0.0f);
  if (g_unk00966720 != 0) {
    if (add != 0) {
      NuVecRotateY((nuvec_s *)v, &((GameObject_s *)obj)->rows[1],
                   ((GameObject_s *)obj)->u246);
      NuVecAdd((nuvec_s *)add, (nuvec_s *)out, (nuvec_s *)v);
    }
    NuVecRotateY((nuvec_s *)v, &((GameObject_s *)obj)->rows[0],
                 ((GameObject_s *)obj)->u246);
    NuVecAdd((nuvec_s *)out, (nuvec_s *)out, (nuvec_s *)v);
  }
}

struct GameObject_s;
struct PART_s;
// GLOBAL: LEGOBATMAN 0x00960e10
extern i32 g_unk00960e10;
// GLOBAL: LEGOBATMAN 0x00966704
f32 g_unk00966704 = 3.0f;
// GLOBAL: LEGOBATMAN 0x00966708
f32 g_unk00966708 = 3.0f;
// GLOBAL: LEGOBATMAN 0x0096670c
f32 g_unk0096670c = 2.0f;
// GLOBAL: LEGOBATMAN 0x00966710
f32 g_unk00966710 = 0.1f;
// GLOBAL: LEGOBATMAN 0x00966714
f32 g_unk00966714 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00966718
f32 g_unk00966718 = -6.0f;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
i32 FUN_006433f0(char *obj);

// Throws a part (hat/shield style) from the object, placing it on the matrix
// of the object's first or second attach node and aiming it by mode.
// FUNCTION: LEGOBATMAN 0x00643ec0
void FUN_00643ec0(char *obj, i32 mode) {
  numtx_s A;
  numtx_s B;
  numtx_s C;
  f32 *fa = (f32 *)A.v;
  f32 *fb = (f32 *)B.v;
  f32 *fc = (f32 *)C.v;
  nuvec_s offset;
  nuvec_s pos;
  nuvec_s vel;
  f32 h;
  f32 speed;
  i32 idx[2];
  SUPERCARRYSLOT *e = SuperCarry_FindCoopCarryByObj((GameObject_s *)obj);
  if (e != 0 && *((u8 *)e + 1) != 0) {
    return;
  }
  if ((((GameObject_s *)obj)->b1fc & 0x80) && mode == 0) {
    Hint_SetComplete(g_unk00960e10);
  }
  ((GameObject_s *)obj)->flags9e4 |= 0x20000000;
  idx[0] = ((GameObject_s *)obj)->p54->p24->f_208;
  if (mode == 2) {
    numtx_s R;
    nuvec_s v;
    nuvec_s w;
    FUN_00643aa0(obj, &A, &v);
    FUN_00643d10(obj, (f32 *)&w, 0.0f);
    NuVecAdd(&w, &w, &v);
    NuMtxSetRotationY((numtx_s *)&R, ((GameObject_s *)obj)->start_angle +
                                         ((GameObject_s *)obj)->u246);
    A = R;
    fa[12] = w.x;
    fa[13] = w.y;
    fa[14] = w.z;
  } else {
    if (idx[0] != -1 &&
        *(i32 *)(((GameObject_s *)obj)->f50 + idx[0] * 4 + 0x14) != 0) {
      if (g_unk0096671c != 0) {
        if (g_unk00966720 != 0) {
          NuMtxSetRotationY((numtx_s *)&A, ((GameObject_s *)obj)->start_angle);
        } else {
          A = (*(numtx_s *)&numtx_identity);
          *(nuvec_s *)&A.v[0] = ((GameObject_s *)obj)->rows[0];
          *(nuvec_s *)&A.v[4] = ((GameObject_s *)obj)->rows[1];
          *(nuvec_s *)&A.v[8] = ((GameObject_s *)obj)->rows[2];
        }
        NuMtxRotateY((numtx_s *)&A, ((GameObject_s *)obj)->u246);
        NuMtxTranslate((numtx_s *)&A, (nuvec_s *)(obj + idx[0] * 0x40 + 0xbc8));
      } else {
        A = *(numtx_s *)(obj + idx[0] * 0x40 + 0xb98);
      }
      idx[1] = ((GameObject_s *)obj)->p54->p24->f_209;
      if (idx[1] != -1 &&
          *(i32 *)(((GameObject_s *)obj)->f50 + idx[1] * 4 + 0x14) != 0) {
        pos = *(nuvec_s *)&fa[12];
        if (g_unk0096671c == 0) {
          C = A;
          fc[12] = fc[13] = fc[14] = 0.0f;
          B = *(numtx_s *)(obj + idx[1] * 0x40 + 0xb98);
          fb[12] = fb[13] = fb[14] = 0.0f;
          QuatInterpolateRotationMatrix((numtx_s *)&A, (numtx_s *)&C,
                                        (numtx_s *)&B, 0.5f);
        }
        fa[12] = (*(f32 *)(obj + idx[1] * 0x40 + 0xbc8) + pos.x) * 0.5;
        fa[13] = (*(f32 *)(obj + idx[1] * 0x40 + 0xbcc) + pos.y) * 0.5;
        fa[14] = (*(f32 *)(obj + idx[1] * 0x40 + 0xbd0) + pos.z) * 0.5;
      }
    } else {
      if (g_unk00966720 != 0) {
        NuMtxSetRotationY((numtx_s *)&A, ((GameObject_s *)obj)->start_angle);
      } else {
        A = (*(numtx_s *)&numtx_identity);
        *(nuvec_s *)&A.v[0] = ((GameObject_s *)obj)->rows[0];
        *(nuvec_s *)&A.v[4] = ((GameObject_s *)obj)->rows[1];
        *(nuvec_s *)&A.v[8] = ((GameObject_s *)obj)->rows[2];
      }
      NuMtxRotateY((numtx_s *)&A, ((GameObject_s *)obj)->u246);
      NuMtxTranslate((numtx_s *)&A, &((GameObject_s *)obj)->v80);
    }
    if (g_unk0096671c != 0) {
      if (g_unk00966720 != 0) {
        NuVecRotateY(&offset, &((GameObject_s *)obj)->rows[0],
                     ((GameObject_s *)obj)->u246);
        NuMtxTranslate((numtx_s *)&A, &offset);
      }
    } else {
      *(nuvec_s *)&B.v[0] = ((GameObject_s *)obj)->rows[0];
      *(nuvec_s *)&B.v[4] = ((GameObject_s *)obj)->rows[1];
      *(nuvec_s *)&B.v[8] = ((GameObject_s *)obj)->rows[2];
      pos = *(nuvec_s *)&A.v[12];
      NuMtxMulR((numtx_s *)&A, (numtx_s *)&B, (numtx_s *)&A);
      *(nuvec_s *)&A.v[12] = pos;
    }
  }
  h = GameShadow(0, (nuvec_s *)&fa[12], 1.0f, -1);
  if (h != 2000000.0) {
    if (fa[13] < h) {
      fa[13] = h + (f64)0.1f;
    }
  }
  AddPartParams part = (*(AddPartParams *)&g_unk0095e070);
  part.w[0] = (uptr)&A;
  if (mode == 0) {
    *(u32 *)(*(char **)&((GameObject_s *)obj)->det + 0xa0) |= 0x40000000;
    speed = g_unk00966704;
  } else if (mode == 1) {
    speed = g_unk0096670c;
  } else {
    speed = g_unk00966710;
  }
  vel.x = NuSinApprox(((GameObject_s *)obj)->yaw58) * speed;
  vel.z = NuSinApprox(((GameObject_s *)obj)->yaw58 + 0x4000) * speed;
  if (mode == 3) {
    vel.y = g_unk00966714;
  } else {
    vel.y = g_unk00966708;
  }
  part.w[2] = (uptr)&vel;
  {
    char *g = *(char **)&((GameObject_s *)obj)->det;
    part.w[0x24 / 4] = *(i32 *)(g + 0xb0) + 0x30;
    *(f32 *)&part.w[0x18 / 4] = *(f32 *)(g + 0xb4);
    part.w[0x2c / 4] = 0x8011;
    *(f32 *)&part.w[0x14 / 4] = *(f32 *)&part.w[0x18 / 4];
    if (g_unk00ad10a4 != 0 || (*(u8 *)(g + 0xa8) & 4)) {
      part.w[0x2c / 4] = 0x8111;
    }
  }
  *(f32 *)&part.w[0x9c / 4] = FRAMETIME;
  *(f32 *)&part.w[0x1c / 4] = g_unk00966718;
  part.w[0xc / 4] = (uptr)obj;
  *(f32 *)&part.w[0x20 / 4] = 0.5f;
  part.w[0x4c / 4] = (uptr)&FUN_006435c0;
  part.w[0x3c / 4] = (uptr)&FUN_006430b0;
  part.w[0x44 / 4] = (uptr)&FUN_00643460;
  part.w[0xa4 / 4] = (uptr)(obj + 0x530);
  part.w[0x58 / 4] = (uptr)&FUN_006433f0;
  PART_s *ps = AddPart((AddPartParams *)&part);
  if (ps != 0) {
    ps->force_flags = ObjHitObj_Flags((GameObject_s *)obj);
    ps->f228 = *(uptr *)&((GameObject_s *)obj)->det;
    ps->rotation_y =
        ((GameObject_s *)obj)->start_angle + ((GameObject_s *)obj)->move_angle;
  }
  GameAudio_PlaySfx(0x91, &((GameObject_s *)obj)->v80, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x00644560
i32 FUN_00644560(char *obj, i32 flag) {
  if (CanSuperCarryFn != 0 && CanSuperCarryFn(obj) != 0 &&
      (*(u8 *)(obj + 0x1fc + 0) & 0x80)) {
    if (flag == 0 || (((GameObject_s *)obj)->ground_flags != 0 &&
                      ObjLandReady((GameObject_s *)obj) != 0)) {
      return 1;
    }
  }
  return 0;
}
