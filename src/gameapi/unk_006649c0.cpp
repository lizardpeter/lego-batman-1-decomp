// gameapi/unk_006649c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_006649c0_api.h"

#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/numath_includes_vars.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/nusound/nusound_api.h"
#include "anim_unk.h"
#include <math.h>

#include "../batman/move_unk_api.h"
#include "../batman/players_unk_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nucore/numem_unk_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "apiobject_unk_api.h"
#include "gamepads_unk_api.h"
#include "gizmoblowups_unk_api.h"
#include "terrain_unk_api.h"
#include "unk_00584780_api.h"
#include "unk_00584780_vars.h"
#include "unk_0062bf50_api.h"
#include "utilities_unk_vars.h"
#include "addpart_unk.h"
#include "../batman/worldinfo_unk.h"
#include "gameobject_unk.h"
#include "gizmoblowup_unk.h"

struct WORLDINFO_s;

struct WORLDINFO_s;

struct WORLDINFO_s;

struct WORLDINFO_s;

struct WORLDINFO_s;

// FUNCTION: LEGOBATMAN 0x006649c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006649e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00664a80
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00664a90
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006649c0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

extern i32 g_unk009605a4;
extern i16 g_unk00961b0c;
extern i32 g_unk00960eb4;
struct GameObject_s;
void SuperCarry_PickUpBlowUp(GameObject_s *obj);
void Hint_SetComplete(i32 id);

// GLOBAL: LEGOBATMAN 0x00ab0648
extern u8 g_unk00ab0648;
struct nuvec_s;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;

// Nearest valid target in the world's 0x12c-byte entry array, in front of the
// player (a pickup/grab candidate).

// FUNCTION: LEGOBATMAN 0x00664ab0
void *FUN_00664ab0(void *world, char *player) {
  i32 i;
  f32 best = 100000.0f;
  char *entry = ((WORLDINFO_s *)world)->ents_5230;
  void *result = 0;
  if (entry != 0) {
    for (i = 0; i < ((WORLDINFO_s *)world)->gizmo_blowup_count;
         i++, entry += 0x12c) {
      u32 flags = *(u32 *)(entry + 0xa0);
      if (flags & 1)
        continue;
      if ((flags & 0x800000) && (flags & 0x4000) && (flags & 0x8000) &&
          (*(u8 *)(entry + 0xa8) & 8)) {
        u16 id = *(u16 *)(entry + 0x10e);
        if (id == 0xffff || ((GameObject_s *)player)->id_15b8 != id) {
          nuvec_s diff;
          nuvec_s dir;
          f32 radius;
          f32 d = NuVecDistSqr((nuvec_s *)(entry + 0x40),
                               &((GameObject_s *)player)->v80, &diff);
          g_unk00ab0648 = d < 4.0f;
          if (best > d) {
            radius = ((GameObject_s *)player)->radius + (f64)0.35f;
            if (d < radius * radius) {
              NuVecRotateY(&dir, (nuvec_s *)((f32 *)&v001),
                           ((GameObject_s *)player)->yaw58);
              if (diff.x * dir.x + diff.z * dir.z > 0.0f) {
                best = d;
                result = entry;
              }
            }
          }
        }
      }
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x00664c20
void Unk_00664c20(char *o, iptr a, i32 *p) {
  f32 dur;
  f32 zero = 0.0f;
  ((GameObject_s *)o)->character_context = (*(u8 *)&g_unk009605a4);
  ((GameObject_s *)o)->f9bc_9bc = a;
  ((GameObject_s *)o)->b9d9 = 1;
  ((GameObject_s *)o)->b9df = 0;
  ((GameObject_s *)o)->s9d0 = g_unk00961b0c;
  dur = AnimDuration(((GameObject_s *)o)->type15b0, ((GameObject_s *)o)->s9d0,
                     zero, zero, 1);
  ((GameObject_s *)o)->f98c = dur;
  if (p) {
    ((GameObject_s *)o)->f988 = 1.0f;
    ((GameObject_s *)o)->rows[0].x_0_ = p[0];
    ((GameObject_s *)o)->rows[0].y_4_ = p[1];
    ((GameObject_s *)o)->rows[0].z_8_ = p[2];
  } else {
    ((GameObject_s *)o)->f988 = zero;
  }
  if (dur <= zero) {
    ((GameObject_s *)o)->f98c = 0.5f;
  }
  ((GameObject_s *)o)->f998 = ((GameObject_s *)o)->f98c;
  ((GameObject_s *)o)->rows[3].min[0] = zero;
  SuperCarry_PickUpBlowUp((GameObject_s *)o);
  Hint_SetComplete(g_unk00960eb4);
}

// FUNCTION: LEGOBATMAN 0x00664d00
i32 FUN_00664d00(char *o) {
  char *p = *(char **)(o + 0x228);
  char *sp = *(char **)(p + 0xb0) + 0x30;
  nuvec_s mn, mx;
  f32 m[16];
  NuSpecialGetBounds((nuhspecial_s *)sp, &mn, &mx);
  NuMemCpy(m, o, 0x40);
  f32 s = (f32)(*(f32 *)(o + 0xfc) / 10.0 * 360.0);
  NuMtxPreRotateX((numtx_s *)m,
                  (i32)(((i32) * (i8 *)(p + 0x11e) * s * 65536.0) / 360.0));
  NuMtxPreRotateY((numtx_s *)m,
                  (i32)(((i32) * (i8 *)(p + 0x11f) * s * 65536.0) / 360.0));
  NuMtxPreRotateZ((numtx_s *)m,
                  (i32)(((i32) * (i8 *)(p + 0x120) * s * 65536.0) / 360.0));
  NuSpecialDrawAt((nuhspecial_s *)sp, (numtx_s *)m);
  return 0;
}

struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
void GameCam_HitJudder(void);

// FUNCTION: LEGOBATMAN 0x00664e00
void FUN_00664e00(char *o) {
  char *blowup = *(char **)(o + 0x228);
  char *pl = *(char **)(o + 0xd4);
  f32 d[3];
  f32 dist;
  char *pos;
  if (((GameObject_s *)pl)->b1fc & 0x80) {
    NuSoundAddRumble(*((GameObject_s *)pl)->f_112c__, 0.2f, 0, 0.0f, 0.4f);
  }
  GameCam_NewShake(0, 1.0f, 0.75f, 1.0f);
  GameCam_HitJudder();
  ((GIZMOBLOWUP_s *)blowup)->flags |= 0x800000;
  GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 0, -1, 0, 0, 0);
  pos = o + 0x30;
  GizmoBlowUp_AddEffects((nuvec_s *)pos, (GIZMOBLOWUP_s *)blowup, 1, 3, 0);
  if (*(u8 *)(o + 0x10c) & 8) {
    GameObject_s **p = Player;
    do {
      char *t = (char *)*p;
      if (t && (((GameObject_s *)t)->b1fc & 0x80) &&
          ((GameObject_s *)t)->dead == 0) {
        dist = NuFabs(
            NuVecDist(&((GameObject_s *)t)->v80, (nuvec_s *)pos, (nuvec_s *)d));
        if (dist < (*p)->radius + *(f32 *)(o + 0xe0) + (f64)0.1f) {
          ObjHitObj((GameObject_s *)pl, *p, 2, 0, 0, 1);
          NewRumble((nupad_s *)*((GameObject_s *)pl)->f_112c__________, 0.5f,
                    0);
          NewBuzz((nupad_s *)*((GameObject_s *)pl)->f_112c__________, 0.1f, 0);
        }
      }
      p++;
    } while ((iptr)p < (iptr)&Player[2]);
  }
  GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)pos);
}

void FUN_00643d10(char *obj, f32 *out, f32 offset);

// FUNCTION: LEGOBATMAN 0x00664f90
void FUN_00664f90(char *o, f32 *m) {
  f32 off[3];
  u32 posb[3];
  f32 *pos = (f32 *)posb;
  u32 vec[3];
  f32 lm[16];
  f32 t;
  u32 *src;
  f32 w;
  vec[0] = g_unk00ab056c.f_0;
  vec[1] = g_unk00ab056c.f_4;
  vec[2] = g_unk00ab056c.f_8;
  u32 *q = (u32 *)(*(char **)(o + 0x9bc) + 0x30);
  posb[0] = q[0];
  posb[1] = q[1];
  posb[2] = q[2];
  NuMtxSetIdentity((numtx_s *)lm);
  NuMtxSetIdentity((numtx_s *)m);
  src = *(u32 **)(o + 0x9bc);
  ((u32 *)lm)[0] = src[0];
  ((u32 *)lm)[1] = src[1];
  ((u32 *)lm)[2] = src[2];
  ((u32 *)lm)[4] = src[4];
  ((u32 *)lm)[5] = src[5];
  ((u32 *)lm)[6] = src[6];
  ((u32 *)lm)[8] = src[8];
  ((u32 *)lm)[9] = src[9];
  ((u32 *)lm)[10] = src[10];
  FUN_00643d10(o, off, 0.0f);
  NuVecAdd((nuvec_s *)off, (nuvec_s *)off, (nuvec_s *)vec);
  if (*(f32 *)(o + 0x98c) >= 0.0f) {
    t = *(f32 *)(o + 0x98c) / *(f32 *)(o + 0x970);
  } else {
    t = 1.0f;
  }
  *(numtx_s *)m = *(numtx_s *)lm;
  NuMtxPreRotateX((numtx_s *)m, (i32)((1.0f - t) * -30.0 * 65536.0 / 360.0));
  m[12] = t * (off[0] - pos[0]) + pos[0];
  m[13] = t * (off[1] - pos[1]) + pos[1] +
          NuSinApprox((i32)(t * 32768.0)) * (f64)0.1f;
  m[14] = pos[2] + (off[2] - pos[2]) * t;
}

struct Unk_0095e070_s;
// GLOBAL: LEGOBATMAN 0x00967cf4
f32 g_unk00967cf4 = 5.5f;
// GLOBAL: LEGOBATMAN 0x00967cf8
f32 g_unk00967cf8 = 4.0f;
// GLOBAL: LEGOBATMAN 0x00967cfc
f32 g_unk00967cfc = -9.5f;
// GLOBAL: LEGOBATMAN 0x00967d00
f32 g_unk00967d00 = 6.0f;
// GLOBAL: LEGOBATMAN 0x00967d04
f32 g_unk00967d04 = 3.0f;
// GLOBAL: LEGOBATMAN 0x00967d08
f32 g_unk00967d08 = -5.0f;
// GLOBAL: LEGOBATMAN 0x00ad10a4
extern i32 g_unk00ad10a4;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
f32 NuRandFloat(void);

// FUNCTION: LEGOBATMAN 0x00665120
void FUN_00665120(char *o) {
  f32 m[16];
  f32 vel[3];
  AddPartParams part;
  char *p;
  if (((GameObject_s *)o)->b1fc & 0x80) {
    NuSoundAddRumble(*((GameObject_s *)o)->f_112c__, 0.1f, 0, 0.0f, 0.2f);
  }
  GameCam_HitJudder();
  FUN_00664f90(o, m);
  part = (*(AddPartParams *)&(*(Unk_0095e070_s *)&g_unk0095e070));
  part.w[0] = (uptr)m;
  *(i8 *)(*(char **)&((GameObject_s *)o)->det + 0x11e) = (i8)g_unk00967d08;
  *(i8 *)(*(char **)&((GameObject_s *)o)->det + 0x11f) =
      (i8)(NuRandFloat() * g_unk00967d00);
  *(i8 *)(*(char **)&((GameObject_s *)o)->det + 0x120) =
      (i8)(NuRandFloat() * g_unk00967d04);
  *(u32 *)(*(char **)&((GameObject_s *)o)->det + 0xa0) |= 0x40000000;
  if (((GameObject_s *)o)->f988 == 0.0f) {
    vel[0] = -NuSinApprox(((GameObject_s *)o)->yaw58) * g_unk00967cf8;
    vel[2] = -NuSinApprox(((GameObject_s *)o)->yaw58 + 0x4000) * g_unk00967cf8;
    vel[1] = g_unk00967cf4;
  } else {
    MakeThrowVector(vel, &m[12], &((GameObject_s *)o)->rows[0].min[0],
                    (f32 *)&g_unk00ab056c.f_0, g_unk00967cf8, g_unk00967cfc);
  }
  part.w[2] = (uptr)vel;
  part.w[9] = *(u32 *)(*(char **)&((GameObject_s *)o)->det + 0xb0) + 0x30;
  *(f32 *)&part.w[6] = *(f32 *)(*(char **)&((GameObject_s *)o)->det + 0xb4);
  part.w[11] = 0x8011;
  *(f32 *)&part.w[5] = *(f32 *)&part.w[6];
  if (((GameObject_s *)o)->f988 != 0.0f) {
    part.w[11] = 0x8019;
  }
  if (g_unk00ad10a4 != 0 ||
      (*(u8 *)(*(char **)&((GameObject_s *)o)->det + 0xa8) & 4)) {
    part.w[11] |= 0x100;
  }
  *(f32 *)&part.w[39] = FRAMETIME;
  *(f32 *)&part.w[7] = g_unk00967cfc;
  part.w[3] = (uptr)o;
  part.w[17] = (uptr)FUN_00664e00;
  part.w[41] = (uptr)(o + 0x530);
  part.w[22] = (uptr)FUN_00664d00;
  p = (char *)AddPart((AddPartParams *)&part);
  if (p != 0) {
    ((PART_s *)p)->f228 = ObjHitObj_Flags((GameObject_s *)o);
    ((PART_s *)p)->f228 = *(uptr *)&((GameObject_s *)o)->det;
    *(i16 *)&((PART_s *)p)->rotation_y =
        *(i16 *)&((GameObject_s *)o)->start_angle +
        ((GameObject_s *)o)->facing_angle;
  }
  PlayGruntSfx((GameObject_s *)o);
  PlayJumpSfx((GameObject_s *)o, 0);
}

// GLOBAL: LEGOBATMAN 0x0095f730
extern i32 GAMEPAD_SPECIAL;
void *FUN_00664ab0(void *world, char *player);

struct Unk665380V3 {
  u32 a;
  u32 b;
  u32 c;
};

// FUNCTION: LEGOBATMAN 0x00665380
void FUN_00665380(GameObject_s *o_) {
  char *o = (char *)o_;
  f32 v[3];
  f32 c[3];
  i8 st = ((GameObject_s *)o)->context_id;
  if ((st == -1 || st == *(i32 *)(u8 *)&g_unk009605a4) &&
      (((GameObject_s *)o)->p54->p24->flags13c & 0x800000)) {
    if (st == -1) {
      void *p = FUN_00664ab0(((WORLDINFO_s *)WorldInfo_CurrentlyActive()), o);
      if (p != 0) {
        if (*(u32 *)(*(char **)&((GameObject_s *)o)->aux + 4) &
            ((u32)GAMEPAD_SPECIAL)) {
          Unk_00664c20(o, (iptr)p, 0);
        } else {
          FUN_0062c880(o, (iptr)p, 0x26);
        }
      }
    }
    if (((GameObject_s *)o)->context_id == *(i32 *)(u8 *)&g_unk009605a4) {
      if (((GameObject_s *)o)->f9bc_9bc != 0) {
        i32 ang;
        Hint_SetComplete(g_unk00960eb4);
        GameCam_NewShake(0, 0.75f, 0.5f, 2.0f);
        NuVecSub((nuvec_s *)v,
                 (nuvec_s *)(*(char **)&((GameObject_s *)o)->det + 0x58),
                 &((GameObject_s *)o)->v80);
        ang = NuAtan2D(v[0], v[2]);
        ((GameObject_s *)o)->move_angle = ang;
        c[1] = c[0] = 0.0f;
        c[2] = (f64)-0.1f - ((GameObject_s *)o)->collision_radius;
        NuVecRotateY((nuvec_s *)c, (nuvec_s *)c, (u16)ang);
        NuVecAdd((nuvec_s *)c,
                 (nuvec_s *)(*(char **)&((GameObject_s *)o)->det + 0x40),
                 (nuvec_s *)c);
        NuVecSub((nuvec_s *)v, (nuvec_s *)c, &((GameObject_s *)o)->v80);
        v[1] = 0.0f;
        NuVecScale((nuvec_s *)v, (nuvec_s *)v, 7.0f);
        *(Unk665380V3 *)&((GameObject_s *)o)->vel[0] = *(Unk665380V3 *)v;
      }
      if (((GameObject_s *)o)->b9d9 == 1) {
        f32 *p = AnimPlaying(&((GameObject_s *)o)->anim_packet,
                             ((GameObject_s *)o)->s9d0, 1, 0);
        f32 frame;
        if (p != 0 || *(i32 *)(*(char **)&((GameObject_s *)o)->model->tab +
                               ((GameObject_s *)o)->s9d0 * 4) == 0) {
          if (((GameObject_s *)o)->f98c == ((GameObject_s *)o)->f998) {
            GameAudio_PlaySfx(0xc4, &((GameObject_s *)o)->v80, 0, 0);
          }
          ((GameObject_s *)o)->f98c = ((GameObject_s *)o)->f98c - FRAMETIME;
        }
        frame = AnimListFrame(((GameObject_s *)o)->model,
                              ((GameObject_s *)o)->s9d0, 1);
        if (((frame > 1.0f && p != 0 && frame <= *p) ||
             ((GameObject_s *)o)->f98c <= 0.0f) &&
            ((GameObject_s *)o)->f9bc_9bc != 0) {
          FUN_00665120(o);
          ((GameObject_s *)o)->f9bc_9bc = 0;
          return;
        }
        if (((GameObject_s *)o)->f98c <= 0.0f) {
          ((GameObject_s *)o)->character_context = 0xff;
        }
      }
    }
  }
}

extern i32 HIGHGAMEOBJECT;
struct GameObject_s;
extern GameObject_s *Obj;
extern i32 dco_locatorposonly;
void FUN_00664f90(char *o, f32 *m);

// FUNCTION: LEGOBATMAN 0x00665610
void FUN_00665610(void) {
  i32 i;
  f32 m[16];
  f32 frame;
  f32 *p;
  for (i = 0; i < HIGHGAMEOBJECT; i++) {
    char *o = ((char *)Obj) + i * 0x1648;
    if (*(i8 *)(o + 0x9db) == *(i32 *)(u8 *)&g_unk009605a4 &&
        *(i32 *)(o + 0x9bc) != 0) {
      frame = AnimListFrame(*(CHARACTERMODEL_s **)(o + 0x50),
                            *(i16 *)(o + 0x9d0), 0);
      p = AnimPlaying((ANIMPACKET_s *)(o + 8), *(i16 *)(o + 0x9d0), 1, 0);
      if ((frame > 1.0f && p != 0 && frame <= *p) ||
          *(f32 *)(o + 0x98c) <= 0.0f) {
        if (*(f32 *)(o + 0x970) == 0.0f) {
          *(f32 *)(o + 0x970) = *(f32 *)(o + 0x98c);
        }
        FUN_00664f90(o, m);
        NuSpecialDrawAt(
            (nuhspecial_s *)(*(char **)(*(char **)(o + 0x9bc) + 0xb0) + 0x30),
            (numtx_s *)m);
        dco_locatorposonly = 0;
      } else {
        char *s = *(char **)(o + 0x9bc);
        NuSpecialDrawAt((nuhspecial_s *)(*(char **)(s + 0xb0) + 0x30),
                        (numtx_s *)s);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00665750
f32 FUN_00665750(f32 v) {
  v = sqrtf(v);
  return v;
}

// FUNCTION: LEGOBATMAN 0x00665770
void Unk_00665770(void) {}
