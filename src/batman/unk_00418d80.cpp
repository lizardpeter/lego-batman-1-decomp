// batman/unk_00418d80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/cutscene/gcutscn_vars.h"
#include "../gameapi/screen_unk_vars.h"
#include "../gameapi/timer_unk.h"
#include "../gameapi/utilities_unk_vars.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "interactivedisplaymanager.h"
#include "unk_00418d80_api.h"

#include "../gameapi/cheats_unk_api.h"
#include "../gameapi/gamelib/terrain_api.h"
#include "../gameapi/gamemessages_unk_api.h"
#include "../gameapi/grabber_unk_api.h"
#include "../gameapi/techno_unk_api.h"
#include "../gameapi/terrain_unk_api.h"
#include "../gameapi/unk_005a1700_api.h"
#include "../gameapi/unk_005b2ce0_api.h"
#include "../gameapi/unk_005d4570_api.h"
#include "../gameapi/unk_005f8a40_api.h"
#include "../gameapi/unk_00603a30_api.h"
#include "../gameapi/unk_00605640_api.h"
#include "../gameapi/utilities_unk_api.h"
#include "../nu2api/gamelib/unk_0067e270_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nu3d/nu3d_pc_includes_api.h"
#include "../nu2api/numath/nutrig_gen_api.h"
#include "../nu2api/numath/nuvec4_unk_api.h"
#include "../nu2api/numath/nuvec_unk_api.h"
#include "../nu2api/nusound/nusound3_include_unk_api.h"
#include "players_unk_vars.h"
#include "unk_00418d80_vars.h"
#include "unk_005bd720_vars.h"
#include "unk_00608b00_api.h"

// FUNCTION: LEGOBATMAN 0x00418d80
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00418da0
static i32 NuAngSubInline(i32 a, i32 b);
// FUNCTION: LEGOBATMAN 0x00418dc0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00418e80
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00418ea0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00418d80(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00418da0(f32 *v, i32 i) {
  v[1] = (f32)NuAngSubInline(i, (i32)v[0]);
}

#include "../nu2api/numath/nuvec.h"

struct Unk00419830Player {
  u8 pad0[0x80];
  nuvec_s pos;
};

struct GameObject_s;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00936168
Unk_00936168_s g_unk00936168 = {0, {1000000000.0f}, {0, 224, 196, 140, 113, 61, 42, 64, 0, 0, 0, 0, 0, 0, 240, 66, 0, 0, 72, 67}};

struct WORLDINFO_s;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00960f94
extern f32 g_unk00960f94;
// GLOBAL: LEGOBATMAN 0x009c5834
void *g_unk009c5834[15];

struct nuvec_s;
struct Unk418efVec {
  f32 x, y, z;
};
#define U418_RAW(T, p, off) (*(T *)((u8 *)(p) + (off)))

struct Unk_00418ed0_s {
  u8 unk_00[0x4];
  f32 value; // 0x4
  f32 Get();
};

// FUNCTION: LEGOBATMAN 0x00418ed0
f32 Unk_00418ed0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00418ee0
InteractiveDisplayManager *Unk_00418ee0() {
  return &InteractiveDisplayManager::m_oSingleton;
}

// FUNCTION: LEGOBATMAN 0x00418ef0
// Camera look-at point for one player object (custom convention: obj in eax).
static void Unk418ef0(u8 *obj, Unk418efVec *out, i32 arg) {
  Unk418efVec mid;
  Unk418efVec look;
  Unk418efVec *target;
  f32 k;
  f32 height;
  u8 *world;
  height = ((U418_RAW(f32, U418_RAW(u8 *, obj, 0x54), 0x38) +
             U418_RAW(f32, U418_RAW(u8 *, obj, 0x54), 0x34)) *
            U418_RAW(f32, U418_RAW(u8 *, obj, 0x54), 0x3c) * 0.5);
  k = 0.0f;
  world = (u8 *)WorldInfo_CurrentlyActive();
  if ((U418_RAW(u8, obj, 0x257) != 0 || U418_RAW(i8, obj, 0x9db) == 0x2b) &&
      !(U418_RAW(u32, U418_RAW(u8 *, (u8 *)WORLD, 0x12c), 0x64) & 0x40000)) {
    if (U418_RAW(u8, obj, 0x257) != 0) {
      *out = U418_RAW(Unk418efVec, obj, 0x5c);
    } else if ((U418_RAW(u32, U418_RAW(u8 *, U418_RAW(u8 *, obj, 0x54), 0x24),
                         0x148) &
                0x20000000) &&
               U418_RAW(f32, obj, 0x98c) < 0.5f) {
      *out = U418_RAW(Unk418efVec, obj, 0x5c);
    } else {
      *out = U418_RAW(Unk418efVec, obj, 0x1c0);
    }
    out->y += height;
    if (VehicleArea != 0 && (U418_RAW(u8, obj, 0x1fc) & 0x80) &&
        U418_RAW(f32, obj, 0x1544) > 0.0f) {
      k = 1.0 - U418_RAW(f32, obj, 0x1544) * 0.5;
      if (k < 0.5f) {
        k = NuSinApprox((i32)(k * 2.0 * 16384.0));
      } else {
        k = 1.0 -
            (1.0 -
             (NuSinApprox(0x4000 - (i32)(((k - 0.5) + (k - 0.5)) * -32768.0)) +
              1.0) *
                 0.5);
      }
      out->x += k * U418_RAW(f32, obj, 0x68);
      out->z += k * U418_RAW(f32, obj, 0x70);
    }
    return;
  }
  target = 0;
  if (U418_RAW(u8, obj, 0x9db) == 0xf && U418_RAW(u8 *, obj, 0x9bc) != 0 &&
      (U418_RAW(u8, U418_RAW(u8 *, obj, 0x9bc), 0xae) & 0x10)) {
    u8 *p = U418_RAW(u8 *, obj, 0x9bc);
    Unk418efVec *a = (Unk418efVec *)(p + 0x64);
    Unk418efVec *b = (Unk418efVec *)(p + 0x40);
    Unk418efVec d1, d2;
    f32 inv;
    NuVecSub((nuvec_s *)&d1, (nuvec_s *)b, (nuvec_s *)a);
    NuVecSub((nuvec_s *)&d2, (nuvec_s *)b, (nuvec_s *)(obj + 0x5c));
    inv = 1.0f / NuVecMagVU0((nuvec_s *)&d1);
    d1.x = NuFabs(a->x - b->x) * inv;
    d1.y = NuFabs(a->y - b->y) * inv;
    d1.z = NuFabs(a->z - b->z) * inv;
    out->x = b->x - d2.x * d1.x;
    out->y = b->y - d2.y * d1.y;
    out->z = b->z - d2.z * d1.z;
    return;
  }
  out->x = U418_RAW(f32, obj, 0x5c);
  out->y = U418_RAW(f32, obj, 0x60) + height;
  out->z = U418_RAW(f32, obj, 0x64);
  if ((U418_RAW(u32, obj, 0x1418) & 0x800) &&
      U418_RAW(u8 *, obj, 0x1158) != 0) {
    mid.x = (U418_RAW(f32, U418_RAW(u8 *, obj, 0x1158), 0x80) +
             U418_RAW(f32, obj, 0x80)) *
            0.5;
    mid.y = (U418_RAW(f32, U418_RAW(u8 *, obj, 0x1158), 0x84) +
             U418_RAW(f32, obj, 0x84)) *
            0.5;
    mid.z = (U418_RAW(f32, U418_RAW(u8 *, obj, 0x1158), 0x88) +
             U418_RAW(f32, obj, 0x88)) *
            0.5;
    target = &mid;
  }
  u8 *hook = U418_RAW(u8 *, obj, 0x157c);
  if (hook != 0 && (hook = U418_RAW(u8 *, hook, 4)) != 0 && VehicleArea != 0) {
    target = (Unk418efVec *)(hook + 0x80);
  } else if (Unk_00606ea0((Unk00606ea0Obj *)obj, (i32 *)out) != 0) {
    target = (Unk418efVec *)(U418_RAW(u8 *, obj, 0x9bc) + 0x10);
  } else {
    switch (U418_RAW(i8, obj, 0x9db)) {
    case 8:
      if (U418_RAW(u8 *, obj, 0x1618) != 0)
        target = (Unk418efVec *)(U418_RAW(u8 *, obj, 0x1618) + 0x1c);
      break;
    case 27:
      if (U418_RAW(u8 *, obj, 0x9a8) != 0)
        target = (Unk418efVec *)(U418_RAW(u8 *, obj, 0x9a8) + 0x80);
      break;
    case 29: {
      u8 *q = U418_RAW(u8 *, obj, 0x1140);
      if (q != 0 && (U418_RAW(u32, q, 0x148) & 1))
        target = (Unk418efVec *)(q + 0x30);
      break;
    }
    case 45:
      if (U418_RAW(f32, U418_RAW(u8 *, obj, 0x9bc), 0x54) > 0.0f) {
        target = (Unk418efVec *)(U418_RAW(u8 *, obj, 0x9bc) + 0x34);
        k = U418_RAW(f32, U418_RAW(u8 *, obj, 0x9bc), 0x54);
      }
      break;
    case 81:
      if (U418_RAW(u8, obj, 0x9d9) == 1 &&
          U418_RAW(f32, U418_RAW(u8 *, obj, 0x9bc), 0x6c) > 0.0f) {
        target =
            (Unk418efVec *)FUN_005a7dd0((char *)U418_RAW(u8 *, obj, 0x9bc));
        k = U418_RAW(f32, U418_RAW(u8 *, obj, 0x9bc), 0x6c);
      }
      break;
    case 89:
      if (U418_RAW(u8 *, obj, 0x9bc) != 0)
        target = (Unk418efVec *)(U418_RAW(u8 *, obj, 0x9bc) + 0x28);
      break;
    case 70:
    case 107:
    case 108:
      if (Unk_005ade70((Unk005ade70 *)obj, (f32 *)&look) != 0)
        target = &look;
      break;
    case 40:
      if (U418_RAW(f32, U418_RAW(u8 *, obj, 0x9bc), 0x300) > 0.0f &&
          GizSpinner_LookAtPos((GameObject_s *)obj, (nuvec_s *)&look) != 0) {
        k = U418_RAW(f32, U418_RAW(u8 *, obj, 0x9bc), 0x300);
        target = &look;
      }
      break;
    case 105:
      if (U418_RAW(u8 *, obj, 0x9bc) != 0)
        target = (Unk418efVec *)(U418_RAW(u8 *, obj, 0x9bc) + 0x10);
      break;
    case 100:
      if (U418_RAW(u8 *, obj, 0x9bc) != 0) {
        void *anim = U418_RAW(void *, U418_RAW(u8 *, obj, 0x9bc), 0x34);
        if (anim != 0) {
          GameAnimSet_GetCentreAndRadius((GAMEANIMSET_s *)anim,
                                         (nuvec_s *)&look, 0, 0, 2, 1, 0);
          target = &look;
        }
      }
      break;
    default:
      if (U418_RAW(u8, obj, 0x24c) != 0xff) {
        void *det = 0;
        if (U418_RAW(f32, obj, 0x126c) >= g_unk00960f94) {
          det = Detonator_FindOldest((GameObject_s *)obj, 25.0f);
          if (det != 0)
            target = (Unk418efVec *)((u8 *)det + 0xc);
        }
        if (det != g_unk009c5834[U418_RAW(i8, obj, 0x24c)])
          GameCam_Blend(0, 0.5f, 0.0f, 1);
        g_unk009c5834[U418_RAW(i8, obj, 0x24c)] = det;
      }
      break;
    }
  }
  if ((U418_RAW(u32, U418_RAW(u8 *, U418_RAW(u8 *, obj, 0x54), 0x24), 0x148) &
       0x8000000) &&
      U418_RAW(u8 *, world, 0x4800) != 0) {
    if (U418_RAW(u32, U418_RAW(u8 *, world, 0x4800), 0x694) & 0x200) {
      u8 *g = (u8 *)Grabber_FindControllerObj();
      if (g != 0) {
        mid.x = (U418_RAW(f32, g, 0xc08) + out->x) * 0.5;
        mid.y = out->y;
        mid.z = (U418_RAW(f32, g, 0xc10) + out->z) * 0.5;
      } else {
        mid.x = (U418_RAW(f32, U418_RAW(u8 *, world, 0x4800), 0x58c) + out->x) *
                0.5;
        mid.y = out->y;
        mid.z = (U418_RAW(f32, U418_RAW(u8 *, world, 0x4800), 0x594) + out->z) *
                0.5;
      }
    } else {
      mid.x =
          (U418_RAW(f32, U418_RAW(u8 *, world, 0x4800), 0x58c) + out->x) * 0.5;
      mid.y = out->y;
      mid.z =
          (U418_RAW(f32, U418_RAW(u8 *, world, 0x4800), 0x594) + out->z) * 0.5;
      target = &mid;
      k = 1.0f;
    }
  }
  if (target != 0) {
    if (k > 0.0f) {
      Unk418efVec delta;
      NuVecSub((nuvec_s *)&delta, (nuvec_s *)target, (nuvec_s *)out);
      NuVecScale((nuvec_s *)&delta, (nuvec_s *)&delta, k);
      NuVecAdd((nuvec_s *)&delta, (nuvec_s *)&delta, (nuvec_s *)out);
      *out = delta;
    } else {
      FUN_005a2500((nuvec_s *)out, (nuvec_s *)out, (nuvec_s *)target,
                   (nuvec_s *)arg);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00419830
void ViewCamSetActive(void *cam, i32 flag) {
  if (((Unk00419830Player *)player) == 0)
    return;
  g_unk00936168.f_0 = cam;
  if (cam != 0) {
    g_unk00936168.f_24 = flag;
    g_unk00936168.f_4 = ((Unk00419830Player *)player)->pos;
  } else {
    g_unk00936168.f_24 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x004198a0
void *GetUnk00936168() { return g_unk00936168.f_0; }

// FUNCTION: LEGOBATMAN 0x004198b0
i32 GetUnk0093618c() { return g_unk00936168.f_24; }

// FUNCTION: LEGOBATMAN 0x004198c0
nuvec_s *GetUnk0093616cPtr() { return &g_unk00936168.f_4; }

// FUNCTION: LEGOBATMAN 0x004198d0
void Unk004198d0(void) {}

#include <stdlib.h>
i32 RotDiff(u16 current, u16 target);

struct Unk00419f90Obj {
  char pad0[0x246];
  u16 f246;
  char pad248[0x896 - 0x248];
  u16 f896;
  char pad898[0x988 - 0x898];
  f32 f988;
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9d9 - 0x99c];
  u8 f9d9;
  char pad9da[0x9db - 0x9da];
  signed char f9db;
  char pad9dc[0x1325 - 0x9dc];
  u8 f1325;
};

struct Unk4198e0Vec {
  f32 x, y, z;
};
struct Unk4198e0Player {
  char pad0[0x1fc];
  u8 f1fc;
};
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
extern i32 LookAtBoth;
i32 g_unk009c5830;

// FUNCTION: LEGOBATMAN 0x004198e0
static void FUN_004198e0(i32 arg, Unk4198e0Vec *out) {
  Unk4198e0Vec tmp;
  i32 count;
  out->z = 0.0f;
  out->y = 0.0f;
  out->x = 0.0f;
  count = 0;
  for (Unk4198e0Player **pp = (Unk4198e0Player **)Player;
       (i32)pp < (i32)((Unk4198e0Player **)Player) + 8; pp++) {
    Unk4198e0Player *p = *pp;
    if (p != 0 &&
        ((p->f1fc & 0x80) != 0 || LookAtBoth != 0 || g_unk009c5830 != 0)) {
      Unk418ef0((u8 *)p, (Unk418efVec *)&tmp, arg);
      NuVecAdd((nuvec_s *)out, (nuvec_s *)out, (nuvec_s *)&tmp);
      count++;
    }
  }
  if (count > 0) {
    NuVecScale((nuvec_s *)out, (nuvec_s *)out, 1.0f / (f32)count);
  }
}

struct Unk4199a0Def {
  u8 pad0[4];
  u8 flags4; // 0x04
};
struct Unk4199a0Surf {
  u8 pad0[0x14];
  u8 flags14; // 0x14
};
struct Unk4199a0Piece {
  u8 pad0[0x34];
  i32 plat; // 0x34
};
struct Unk4199a0Ent {
  u8 pad0[8];
  u8 count; // 0x08
  u8 pad9[0x24 - 9];
  u8 *items; // 0x24, stride 0x28, handle at +4
};
struct Unk4199a0Link {
  u8 pad0[0x34];
  Unk4199a0Ent *ent; // 0x34
  u8 pad38[0xac - 0x38];
  i16 plat; // 0xac
};
struct Unk4199a0Flags {
  u32 low : 23;
  u32 grounded : 1;
  u32 settled : 1;
};
struct Unk4199a0Obj {
  u8 pad0[0x54];
  Unk4199a0Def *def; // 0x54
  u8 pad58[4];
  f32 x, y, z; // 0x5c
  u8 pad68[0xa8 - 0x68];
  f32 fa8; // 0xa8
  u8 pada8[0x1dc - 0xac];
  f32 f1dc; // 0x1dc
  f32 f1e0; // 0x1e0
  u8 pad1e4[0x1fc - 0x1e4];
  u8 f1fc; // 0x1fc
  u8 pad1fd[0x257 - 0x1fd];
  u8 f257;
  u8 pad258[0x9bc - 0x258];
  Unk4199a0Link *link; // 0x9bc
  u8 pad9c0[0x9db - 0x9c0];
  u8 f9db;
  u8 pad9dc[0x1144 - 0x9dc];
  Unk4199a0Surf *surf; // 0x1144
  u8 pad1148[0x1158 - 0x1148];
  i32 f1158;
  u8 pad115c[0x11d4 - 0x115c];
  f32 f11d4;
  u8 pad11d8[0x120c - 0x11d8];
  f32 f120c;
  u8 pad1210[0x1310 - 0x1210];
  u8 f1310;
  u8 pad1311[0x13fc - 0x1311];
  f32 f13fc;
  f32 f1400;
  u8 pad1404[0x1410 - 0x1404];
  Unk4199a0Flags fl; // 0x1410
  u8 pad1414[0x1524 - 0x1414];
  f32 f1524;
};
struct Unk4199a0Cam {
  u8 pad0[0x11c];
  Unk4198e0Vec pos;
};
struct Unk4199a0Level {
  u8 pad0[0x64];
  u32 flags64; // 0x64
};
struct Unk4199a0World {
  u8 pad0[0x12c];
  Unk4199a0Level *level; // 0x12c
};

struct WORLDINFO_s;
struct Unk608fc0Obj;
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00ab0938
extern i32 g_unk00ab0938;
// GLOBAL: LEGOBATMAN 0x00ab3998
i32 (*g_unk00ab3998)(void *obj);
// GLOBAL: LEGOBATMAN 0x00a9602c
extern u32 PickupFlickerFrame;
struct GAMECAMERA_s;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
i32 GetMenuID();
extern "C" i32 TerrainPlatId(void);
f32 SeekLinearF(f32 current, f32 target, f32 step);
i32 FUN_0073c990(f32 v);

// FUNCTION: LEGOBATMAN 0x004199a0
void FUN_004199a0(void) {
  if (VehicleArea != 0 && g_unk00ab0938 != 0) {
    return;
  }
  for (i32 i = 0; i < 2; i++) {
    Unk4199a0Obj *p = (Unk4199a0Obj *)Player[i];
    if (p == 0 || (p->f1fc & 0x80) == 0) {
      continue;
    }
    if (g_unk00a97d6c.FadeSysFade != 0.0f || p->f257 != 0 || p->f9db == 0x2b ||
        p->f120c > 0.0f || GetMenuID() != -1 || p->f9db == 0xf ||
        p->f1158 != 0 || (p->f1310 & 0x20) == 0 ||
        ((p->def->flags4 & 0x40) != 0 && p->f11d4 > 0.0f)) {
      p->fl.grounded = 0;
      p->fl.settled = 0;
      p->f13fc = 0.0f;
      p->f1400 = 0.0f;
    } else {
      i32 prev = p->fl.grounded;
      if (g_unk00ab3998 != 0 && g_unk00ab3998(p) != 0) {
        p->fl.grounded = 0;
      } else if ((PickupFlickerFrame & 1) == i) {
        Unk4198e0Vec a;
        Unk4198e0Vec e;
        Unk4198e0Vec c;
        a.x = a.y = 0.0f;
        a.z = qrand() * (f64)(1.0f / 65535.0f) * p->f1dc;
        NuVecRotateX((nuvec_s *)&a, (nuvec_s *)&a,
                     (i32)(qrand() * (f64)(1.0f / 65535.0f) * -16384.0));
        a.y = p->f1e0 / p->f1dc * a.y;
        NuVecRotateY((nuvec_s *)&a, (nuvec_s *)&a, qrand());
        a.x = p->x + a.x;
        a.y = p->f1524 * p->fa8 + p->y + p->f1e0 + a.y;
        a.z = p->z + a.z;
        NuVecSub((nuvec_s *)&c, (nuvec_s *)&a,
                 (nuvec_s *)&((Unk4199a0Cam *)GameCam)->pos);
        NuVecSub((nuvec_s *)&e, (nuvec_s *)&((Unk4199a0Cam *)GameCam)->pos,
                 (nuvec_s *)&a);
        p->fl.grounded = 0;
        i32 plat = -1;
        if (p->f9db == 0x59 || p->f9db == 0x28 || p->f9db == 0x27) {
          if (NewRayCastScaleYMask((nuvec_s *)&a, (nuvec_s *)&e, 0.0f, 1.0f, 0,
                                   0)) {
            plat = TerrainPlatId();
            if (p->f9db == 0x59) {
              Unk4199a0Link *l = p->link;
              if (l != 0 && l->ent != 0) {
                for (i32 k = 0; k < l->ent->count; k++) {
                  if (plat ==
                      FindPlatInst(NuSpecialGetInstanceix(
                          (nuhspecial_s *)(l->ent->items + k * 0x28 + 4)))) {
                    p->fl.grounded = 0;
                    break;
                  }
                }
              }
            } else if (p->f9db == 0x28) {
              if (p->link != 0 && plat == p->link->plat) {
                p->fl.grounded = 0;
              } else {
                plat = -1;
              }
            } else if (p->f9db == 0x27) {
              Unk4199a0Link *o = (Unk4199a0Link *)FUN_00608fc0(
                  (WORLDINFO_s *)WORLD, (Unk608fc0Obj *)p, 2.0f);
              if (o != 0 && plat == ((Unk4199a0Piece *)o)->plat) {
                p->fl.grounded = 0;
              } else {
                plat = -1;
              }
            }
          }
        }
        if (plat == -1) {
          p->fl.grounded =
              NewRayCastScaleYMask((nuvec_s *)&((Unk4199a0Cam *)GameCam)->pos,
                                   (nuvec_s *)&c, 0.0f, 1.0f, 0, 0);
        }
      }
      if (Obj_CheckSurfaceHeight((Obj005f8fb0 *)p) != 0 && p->surf != 0 &&
          (p->surf->flags14 & 0x10) != 0 &&
          (((Unk4199a0World *)WORLD)->level->flags64 & 0x10000000) != 0) {
        p->fl.grounded = 1;
      }
      if ((i32)p->fl.grounded == prev) {
        if (p->f13fc < 0.3f) {
          p->f13fc += FRAMETIME;
          if (p->f13fc >= 0.3f) {
            p->f13fc = 0.3f;
            p->fl.settled = p->fl.grounded;
          }
        }
      } else {
        p->f13fc = 0.0f;
      }
    }
    p->f1400 = SeekLinearF(p->f1400, p->fl.settled ? 1.0f : 0.0f,
                           (f32)(FRAMETIME * 3.0));
  }
}

// FUNCTION: LEGOBATMAN 0x00419f60
void Unk_00419f60(void) {}

// FUNCTION: LEGOBATMAN 0x00419f70
void Unk_00419f70(void) {}

// FUNCTION: LEGOBATMAN 0x00419f80
void Unk_00419f80(void) {}

struct GameObject_s;
// FUNCTION: LEGOBATMAN 0x00419f90
i32 FUN_00419f90(GameObject_s *o_) {
  Unk00419f90Obj *o = (Unk00419f90Obj *)o_;
  if (o->f1325 != 0) {
    u16 a = o->f896;
    u16 b = o->f246;
    i32 d = RotDiff(a, b);
    signed char t = o->f9db;
    f64 k = (f64)0.8f;
    i32 r = abs(d) < 0x4000;
    if (t == 0x2a && o->f98c < o->f998 * k)
      r = 1 - r;
    else if (o->f9db == 0x4b && o->f9d9 == 2 && o->f988 < k)
      r = 1 - r;
    return r;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0041a060
void InteractiveDisplayManager::UpdateCamera(nuvec_s &pos, nuvec_s &target) {
  m_oSingleton.UpdateCamera_Internal(pos, target);
}

#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
#include "unk_004395a0_api.h"

struct Unk41a080Sock { // SOCKPOSITION, size 0x38
  u8 b0;
  i8 sock_index;      // 0x01
  i16 segment;        // 0x02
  f32 ratio;          // 0x04
  f32 f8[8];          // 0x08
  i16 next_segment;   // 0x28
  i8 candidate_count; // 0x2a
  u8 flags;           // 0x2b
  i32 i2c[3];         // 0x2c
};

// Saga's GAMECAMERA (saga-pc legoapi_types.h) in Batman's order.
struct GAMECAMERA_s {
  Unk41a080Sock sock_position;    // 0x000
  numtx_s mtx;                    // 0x038
  numtx_s target_mtx;             // 0x078
  numtx_s render_mtx;             // 0x0b8
  NUVEC shaken_right;             // 0x0f8
  NUVEC shaken_up;                // 0x104
  NUVEC dir;                      // 0x110
  NUVEC position;                 // 0x11c
  NUVEC target;                   // 0x128
  NUVEC blend_start_position;     // 0x134
  NUVEC desired_position;         // 0x140
  NUVEC blend_end_position;       // 0x14c
  NUVEC blend_destination_pos;    // 0x158
  NUVEC blend_start_target;       // 0x164
  u8 pad170[0x17c - 0x170];       // 0x170
  NUVEC blend_end_target;         // 0x17c
  NUVEC blend_destination_target; // 0x188
  u8 pad194[0x1bc - 0x194];       // 0x194
  f32 blend_time;                 // 0x1bc
  f32 blend_duration;             // 0x1c0
  f32 blend_curve;                // 0x1c4
  f32 judder_time;                // 0x1c8
  f32 judder_duration;            // 0x1cc
  u8 pad1d0[0x1e0 - 0x1d0];       // 0x1d0
  f32 position_seek;              // 0x1e0
  f32 angle_seek;                 // 0x1e4
  f32 pullback_target;            // 0x1e8
  f32 pullback;                   // 0x1ec
  f32 lateral_target;             // 0x1f0
  f32 lateral;                    // 0x1f4
  i32 pitch;                      // 0x1f8
  i32 yaw;                        // 0x1fc
  i32 roll;                       // 0x200
  u16 blend_start_pitch;          // 0x204
  u16 desired_pitch;              // 0x206
  u16 blend_start_yaw;            // 0x208
  u16 desired_yaw;                // 0x20a
  u16 blend_start_roll;           // 0x20c
  u16 desired_roll;               // 0x20e
  u8 judder_reverse;              // 0x210
  u8 judder_axis;                 // 0x211
  u8 reset_blend;                 // 0x212
  u8 blend_mode;                  // 0x213
  i8 mode;                        // 0x214
  i8 previous_mode;               // 0x215
  i8 previous_camera_mode;        // 0x216
  u8 pad217[0x238 - 0x217];       // 0x217
  f32 adjusted_pitch_offset;      // 0x238
  f32 adjusted_yaw_offset;        // 0x23c
};

struct Unk41a080Spline {
  u8 pad0[8];
  NUVEC *pts; // 0x08
};
struct Unk41a080Socket { // size 0x184
  u8 pad0[0x14];
  struct nugspline_s *spline; // 0x14
  u8 pad18[0x68 - 0x18];
  u16 flags; // 0x68
  u8 pad6a[0x184 - 0x6a];
};
struct Unk41a080SockSys {
  Unk41a080Socket *sockets; // 0x00
};
struct Unk41a080Splines {
  u8 pad0[8];
  Unk41a080Spline *spline8; // 0x08
  u8 padc[0x3c - 0xc];
  Unk41a080Spline *spline3c; // 0x3c
  u8 pad40[0x60 - 0x40];
  Unk41a080Spline *spline60; // 0x60
};
struct Unk41a080Level {
  u8 pad0[0x90];
  f32 f90; // 0x90
  u8 pad94[0xac - 0x94];
  f32 roll_scale; // 0xac
  u8 padb0[0xc0 - 0xb0];
  f32 pullback_scale; // 0xc0
  f32 lateral_scale;  // 0xc4
  u8 padc8[0xdb - 0xc8];
  u8 position_seek; // 0xdb
  u8 angle_seek;    // 0xdc
};
struct Unk41a080World {
  u8 pad0[0x12c];
  Unk41a080Level *level; // 0x12c
  u8 pad130[0x29cc - 0x130];
  Unk41a080SockSys *sock_sys; // 0x29cc
  u8 pad29d0[0x2b08 - 0x29d0];
  Unk41a080Splines *splines; // 0x2b08
};

#include "../gameapi/gamepads_unk.h"
struct Unk41a080Def {
  u8 pad0[4];
  u32 flags4; // 0x04
};
struct Unk41a080Techno {
  u8 pad0[0x6c];
  f32 f6c; // 0x6c
};
struct Unk41a080Obj {
  u8 pad0[0x54];
  Unk41a080Def *def; // 0x54
  u8 pad58[4];
  NUVEC position; // 0x5c
  u8 pad68[0x80 - 0x68];
  NUVEC collision_position; // 0x80
  u8 pad8c[0x1c0 - 0x8c];
  NUVEC previous_position; // 0x1c0
  u8 pad1cc[0x1f8 - 0x1cc];
  u32 f1f8; // 0x1f8
  u32 f1fc; // 0x1fc
  u8 pad200[0x246 - 0x200];
  u16 f246; // 0x246
  u8 pad248[0x254 - 0x248];
  u8 b254; // 0x254
  u8 pad255[2];
  u8 b257; // 0x257
  u8 pad258[0x9bc - 0x258];
  Unk41a080Techno *p9bc; // 0x9bc
  u8 pad9c0[0x9d9 - 0x9c0];
  u8 b9d9; // 0x9d9
  u8 pad9da;
  u8 b9db; // 0x9db
  u8 pad9dc[0x9ef - 0x9dc];
  i8 b9ef; // 0x9ef
  u8 pad9f0[0x1098 - 0x9f0];
  f32 f1098[3][4]; // 0x1098, camera axes
  u8 pad10c8[0x112c - 0x10c8];
  GAMEPAD_s *pad; // 0x112c
  u8 pad1130[0x1304 - 0x1130];
  u16 f1304; // 0x1304
  u8 pad1306[2];
  u16 f1308; // 0x1308
  u8 pad130a[0x132e - 0x130a];
  u16 f132e; // 0x132e
  u8 pad1330[0x1464 - 0x1330];
  NUVEC f1464; // 0x1464
  u8 pad1470[0x15c2 - 0x1470];
  u8 b15c2; // 0x15c2
};

struct Unk41a080Camera {
  numtx_s mtx; // 0x00
  f32 fov;     // 0x40
};
struct Unk41a080Save {
  u8 pad0[0x10];
  u8 b10; // 0x10
};

// Saga's VIEWCAM without its first word.
struct Unk41a080ViewCam {
  void *mode;     // 0x00
  NUVEC target;   // 0x04
  i16 pitch;      // 0x10
  i16 yaw;        // 0x12
  f32 distance;   // 0x14
  f32 height;     // 0x18
  f32 f1c;        // 0x1c
  f32 f20;        // 0x20
  GAMEPAD_s *pad; // 0x24
};

struct CHEAT_s;
// GLOBAL: LEGOBATMAN 0x00936144
f32 g_unk00936144 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00936148
f32 g_unk00936148 = 0.95f;
// GLOBAL: LEGOBATMAN 0x0093614c
NUVEC g_unk0093614c = {12.0f, 22.5f, -12.0f};
// GLOBAL: LEGOBATMAN 0x00936158
f32 g_unk00936158 = 51.0f;
// GLOBAL: LEGOBATMAN 0x0093615c
f32 g_unk0093615c = 1.0f;
// GLOBAL: LEGOBATMAN 0x00936160
i32 movegamecamera_forcesock = -1;
// GLOBAL: LEGOBATMAN 0x00936164
f32 g_unk00936164 = 0.005f;
// GLOBAL: LEGOBATMAN 0x0095f724
extern i32 GAMEPAD_START;
// GLOBAL: LEGOBATMAN 0x0095f728
extern i32 GAMEPAD_JUMP;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern i32 GAMEPAD_ACTION;
// GLOBAL: LEGOBATMAN 0x0095f730
extern i32 GAMEPAD_SPECIAL;
// GLOBAL: LEGOBATMAN 0x0095f734
extern i32 GAMEPAD_TAG;
// GLOBAL: LEGOBATMAN 0x0095f738
extern i32 GAMEPAD_TOGGLELEFT;
// GLOBAL: LEGOBATMAN 0x0095f73c
extern i32 GAMEPAD_TOGGLERIGHT;
// GLOBAL: LEGOBATMAN 0x0095f754
extern i32 GAMEPAD_SELECT;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x00960314
extern i32 BonusWinner;
// GLOBAL: LEGOBATMAN 0x009693f0
extern i32 complexsockposition_forcesock;
// GLOBAL: LEGOBATMAN 0x009696f0
extern numtx_s numtx_identity;
// GLOBAL: LEGOBATMAN 0x009a6ecc
extern f32 g_unk009a6ecc;
// GLOBAL: LEGOBATMAN 0x009c57e8
numtx_s g_unk009c57e8;
// GLOBAL: LEGOBATMAN 0x009c582c
i32 g_unk009c582c;
// GLOBAL: LEGOBATMAN 0x009c5828
i32 MiniCutCam;
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x009c5a10
extern i32 NewMode;
// GLOBAL: LEGOBATMAN 0x009c9718
extern f32 *g_unk009c9718;
// GLOBAL: LEGOBATMAN 0x009cb344
i32 g_unk009cb344;
// GLOBAL: LEGOBATMAN 0x00a95fa4
extern f32 g_unk00a95fa4;
struct numtx_s;
// GLOBAL: LEGOBATMAN 0x00a96128
struct nucamera_s;
struct numtx_s;
extern numtx_s *pNuCam;
// GLOBAL: LEGOBATMAN 0x00a97c54
extern f32 MainRenderTime;
// GLOBAL: LEGOBATMAN 0x00a97d4c
extern f32 g_unk00a97d4c;
struct GameObject_s;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x00ab3988
extern i32 PLAYERCOUNT;
// GLOBAL: LEGOBATMAN 0x00aca880
extern i32 g_unk00aca880[4];
struct LEVELDATA_s;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern LEVELDATA_s *NewLData;
// GLOBAL: LEGOBATMAN 0x00aca8a8
struct LEVELDATA_s;
extern LEVELDATA_s *TITLES_LDATA;
// GLOBAL: LEGOBATMAN 0x00acafd4
extern NUVEC Door_CutCamPos0;
// GLOBAL: LEGOBATMAN 0x00acafe4
extern f32 Door_CutCamWait;
// GLOBAL: LEGOBATMAN 0x00acafe8
extern NUVEC Door_CutCamPos1;
// GLOBAL: LEGOBATMAN 0x00acaff4
extern f32 Door_CutCamBlendTime;
// GLOBAL: LEGOBATMAN 0x00acb068
extern i32 Door_UseCutCam;
// GLOBAL: LEGOBATMAN 0x00acb06c
extern i32 Door_CutLookAtPlayers;
// GLOBAL: LEGOBATMAN 0x00acb108
extern f32 g_unk00acb108;
// GLOBAL: LEGOBATMAN 0x00acb10c
extern i16 ObstacleCamRotZ;
// GLOBAL: LEGOBATMAN 0x00acb10e
extern u8 g_unk00acb10e;
// GLOBAL: LEGOBATMAN 0x00acb114
extern Unk41a080Spline *ObstacleCamSpl;
// GLOBAL: LEGOBATMAN 0x00acb118
extern f32 ObstacleCamEnd;
// GLOBAL: LEGOBATMAN 0x00acb11c
extern f32 ObstacleCamBlendOutTime;
// GLOBAL: LEGOBATMAN 0x00acb670
extern NUVEC g_unk00acb670[2];
// GLOBAL: LEGOBATMAN 0x00acb688
extern f32 g_unk00acb688;
// GLOBAL: LEGOBATMAN 0x00acb68c
extern i32 g_unk00acb68c;
// GLOBAL: LEGOBATMAN 0x00acb690
extern f32 ObstacleCamTime;
// GLOBAL: LEGOBATMAN 0x00acb694
extern NUVEC *g_unk00acb694p;
// GLOBAL: LEGOBATMAN 0x00acb698
extern NUVEC *g_unk00acb698p;
// GLOBAL: LEGOBATMAN 0x00acb6c0
extern i32 g_unk00acb6c0;
// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 CUTSTOPGAME;
// GLOBAL: LEGOBATMAN 0x00acb760
extern i32 g_unk00acb760;
// GLOBAL: LEGOBATMAN 0x00acb764
extern i32 g_unk00acb764;
// GLOBAL: LEGOBATMAN 0x00ad7490
extern numtx_s g_unk00ad7490;
// GLOBAL: LEGOBATMAN 0x00ad7554
extern u8 g_unk00ad7554;
// GLOBAL: LEGOBATMAN 0x00ad755c
extern f32 g_unk00ad755c;

#define WORLD41A080 ((Unk41a080World *)WORLD)
#define PLAYER41A080(i) ((Unk41a080Obj *)Player[i])

#include <string.h>
i32 Unk_004963e0(void);
void GameCam_UpdateShake(GAMECAMERA_s *camera, f32 ambient_amount);
f32 SeekValF(f32 current, f32 target, f32 rate);
u16 SeekRot(u16 current, u16 target, f32 rate);
i32 Cheat_PowerUpActive(i32 index);
void FUN_00611d20(NUVEC *position, NUVEC *target);
void Minicam_Update(void);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
f32 NuCameraFocalLenToFOV(f32 focal_length);

// Saga's MoveGameCamera by its caller; saga-pc has no source for it.
static __forceinline f32 MagSqrXZ(NUVEC v) { return v.x * v.x + v.z * v.z; }
static __forceinline f32 DotXZ(NUVEC a, NUVEC b) {
  return a.x * b.x + a.z * b.z;
}

// FUNCTION: LEGOBATMAN 0x0041a080
void FUN_0041a080(GAMECAMERA_s *cam) {
  NUVEC pos;
  NUVEC target;
  NUVEC v50;
  NUVEC v8c;
  NUVEC look, d, move, along;
  NUVEC camera_positions[2];
  NUVEC player_positions[2];
  Unk41a080Obj *objs[2];
  i32 lean[2];
  i32 tilt[2];
  i32 flagged[2];
  u16 heading[2];
  f32 separation;
  numtx_s sum;
  Unk41a080Sock old_sock;
  i32 i;
  i32 n;
  i32 old_mode;
  i32 pitch;
  i32 yaw;
  i32 roll;
  i32 angle;
  i32 has_roll;
  i32 alt_roll;
  f32 roll_seek;
  f32 used_roll_seek;
  f32 tmp;
  f32 blend;
  f32 shake;
  f32 position_seek;
  f32 angle_seek;
  f32 ry, rx, ly, lx;
  f32 ratio, eased;
  f32 dx, dy, dz;

  used_roll_seek = 0.0f;
  roll_seek = 0.0f;
  blend = 0.5f;
  shake = 0.0f;
  g_unk009a6ecc = WORLD41A080->level->f90;
  MiniCutCam = 0;
  i32 menu = GetMenuID();
  if (MainRenderTime < 1.0f) {
    cam->render_mtx = numtx_identity;
    cam->mtx = cam->render_mtx;
    ((Unk41a080Camera *)((nucamera_s *)pNuCam))->mtx = cam->render_mtx;
    NuCameraSet((nucamera_s *)((nucamera_s *)pNuCam));

    CamResetFloats_005a1720(cam);
    return;
  }
  if (g_unk009c5830 > 0) {
    if (g_unk009c5830 == 1) {
      GameCam_Blend(0, 0.7f, 0.0f, 1);
    }
    g_unk009c5830--;
  }
  if (CutSceneCameraCTRL != 0 && (CUTSTOPGAME != 0 || g_unk00acb760 != 0)) {
    cam->render_mtx = g_unk00ad7490;
    cam->mtx = cam->render_mtx;
    g_unk00ad7554 = 0;
    ((Unk41a080Camera *)((nucamera_s *)pNuCam))->mtx = cam->render_mtx;
    if (g_unk00ad755c > 0.0f) {
      ((Unk41a080Camera *)((nucamera_s *)pNuCam))->fov =
          NuCameraFocalLenToFOV(g_unk00ad755c);
      if (((Unk41a080Save *)Game_)->b10 != 0) {
        ((Unk41a080Camera *)((nucamera_s *)pNuCam))->fov =
            ((Unk41a080Camera *)((nucamera_s *)pNuCam))->fov * 0.75f;
      }
    }

    NuCameraSet((nucamera_s *)((nucamera_s *)pNuCam));

    g_unk009c57e8 = cam->render_mtx;
    g_unk00acb764 = 1;
    return;
  }
  if (CUTSTOPGAME == 0 && NewMode == 0 && ((i32)NewLData) == 0) {
    old_mode = cam->mode;
    cam->previous_mode = cam->mode;
    old_sock = cam->sock_position;
    cam->mode = -1;
    if ((*(Unk41a080ViewCam *)&g_unk00936168).pad != 0) {
      cam->mode = 5;
    }
    if ((menu == 0xe || menu == 0xf) && Unk_004963e0() != 0) {
      cam->mode = 10;
    } else if (menu == 8 && WORLD41A080->splines->spline60 != 0) {
      cam->mode = 6;
    } else if (menu == 0xc && WORLD41A080->splines->spline3c != 0) {
      cam->mode = 7;
    } else if (ObstacleCamSpl != 0 &&
               (ObstacleCamTime <= ObstacleCamEnd || g_unk00acb68c != 0)) {
      f32 old_time = ObstacleCamTime;
      if (ObstacleCamTime < ObstacleCamEnd && g_unk00acb6c0 == 0) {
        ObstacleCamTime += FRAMETIME;
      }
      if (!(ObstacleCamTime >= ObstacleCamEnd) && g_unk00acb6c0 == 0) {
        if (g_unk00acb688 <= ObstacleCamTime &&
            ObstacleCamTime < ObstacleCamEnd) {
          cam->mode = 2;
          if (g_unk00acb688 > 0.0f && old_time < g_unk00acb688 &&
              g_unk00acb108 <= 0.0f) {
            cam->blend_duration = 0.0f;
            cam->previous_mode = -1;
            cam->blend_time = 0.0f;
            g_unk00a97d4c = 1.0f;
          }
        }
      } else {
        ObstacleCamTime = ObstacleCamEnd;
        if (g_unk00acb68c != 0) {
          cam->mode = 2;
          for (i = 0; g_unk00acb68c != 0 && i < 2; i++) {
            Unk41a080Obj *p = PLAYER41A080(i);
            if (p != 0 && (p->f1fc & 0x80) != 0) {
              if (p->b254 == 0 || p->pad->input_magnitude > 0.0f ||
                  (p->pad->buttons_held &
                   (GAMEPAD_START | ((u32)GAMEPAD_JUMP) |
                    ((u32)GAMEPAD_ACTION) | ((u32)GAMEPAD_SPECIAL) |
                    ((u32)GAMEPAD_TAG) | GAMEPAD_TOGGLELEFT |
                    GAMEPAD_TOGGLERIGHT)) != 0) {
                g_unk00acb68c = 0;
              }
            }
          }
        } else {
          ObstacleCamSpl = 0;
          if (ObstacleCamBlendOutTime <= 0.0f) {
            GameCam_Reset((GAMECAMERA_s *)cam);
            old_mode = cam->mode;
            cam->previous_mode = cam->mode;
            old_sock = cam->sock_position;
            g_unk00a97d4c = 0.0f;
          } else {
            blend = ObstacleCamBlendOutTime;
          }
        }
      }
    } else if (Door_UseCutCam != 0 && Door_CutLookAtPlayers != 0 &&
               Door_CutCamWait > 0.0f) {
      Door_CutCamWait -= FRAMETIME;
      cam->mode = 4;
    }
    if (cam->mode == -1) {
      cam->mode = 0;
      if (Door_UseCutCam != 0 && PickupFlickerFrame == 0) {
        cam->mode = 4;
      } else if (WORLD41A080->level == ((Unk41a080Level *)TITLES_LDATA) &&
                 WORLD41A080->splines->spline8 != 0) {
        cam->mode = 3;
      } else if (PLAYERCOUNT > 0 && WORLD41A080->sock_sys != 0) {
        cam->mode = 1;
      }
    }
    if (cam->mode != old_mode) {
      if (old_mode == 4) {
        f32 curve = Door_CutLookAtPlayers != 0 ? 0.0f : Door_CutCamWait;
        GameCam_Blend(cam, Door_CutCamBlendTime, curve, 1);
        Door_UseCutCam = 0;
      } else if (old_mode != -1) {

        if (cam->mode == 2) {
          tmp = g_unk00acb108;
        } else if (cam->mode == 10 || old_mode == 10 || cam->mode == 6 ||
                   old_mode == 6) {
          tmp = 1.5f;
        } else if (cam->mode == 8 || old_mode == 8) {
          tmp = g_unk0093615c;
        } else if (cam->mode == 9 || old_mode == 9) {
          tmp = 1.0f;
        } else if (cam->mode == 7 || old_mode == 7) {
          tmp = GAMEDEMO != 0 ? 3.0f : 1.5f;
        } else {
          tmp = blend;
        }
        if (cam->previous_mode != -1 && tmp != 0.0f) {
          GameCam_Blend(cam, tmp, 0.0f, 1);
        }
      }
    }
    // Exact, but this spelling is a guess: the one-pass loop shifts the
    // compiler's numbering as the original has it. The Mac compiler removes
    // such loops.
    for (i32 j = 0; j < 1; j++) {
      if (cam->mode == 2 || cam->mode == 4) {
        if (cam->blend_time < cam->blend_duration) {
          MiniCutCam = 1;
        } else {
          MiniCutCam = g_unk00acb68c != 0 ? 3 : 2;
        }
      } else if (cam->blend_time < cam->blend_duration &&
                 (cam->previous_camera_mode == 2 ||
                  cam->previous_camera_mode == 4)) {
        MiniCutCam = 4;
      }
    }
    pos = *PlayerStart.f_0_2;
    position_seek = WORLD41A080->level->position_seek;
    angle_seek = WORLD41A080->level->angle_seek;
    yaw = -1;
    pitch = -1;
    roll = 0;
    blend = 0.5f;
    has_roll = 0;
    alt_roll = 0;
    target = (*(NUVEC *)&g_unk00ab056c);
    GAMEPAD_s *pad = cam->mode == 5 ? (*(Unk41a080ViewCam *)&g_unk00936168).pad : GamePad;
    if (pad != 0 && pad->bound_pad != 0) {
      ry = pad->bound_pad->analog_left_y - 127.5f;
      if (NuFabs(ry) < 34.0f) {
        ry = 0.0f;
      }
      ry /= 127.5f;
      rx = pad->bound_pad->analog_left_x - 127.5f;
      if (NuFabs(rx) < 34.0f) {
        rx = 0.0f;
      }
      rx /= 127.5f;
      ly = pad->bound_pad->analog_right_y - 127.5f;
      if (NuFabs(ly) < 34.0f) {
        ly = 0.0f;
      }
      ly /= 127.5f;
      lx = pad->bound_pad->analog_right_x - 127.5f;
      if (NuFabs(lx) < 34.0f) {
        lx = 0.0f;
      }
      lx /= 127.5f;
    }
    switch (cam->mode) {
    case 1: {
      look = (*(NUVEC *)&g_unk00ab056c);
      n = 0;
      i32 count = 0;
      for (i = 0; i < 8 && n < 2; i++) {
        Unk41a080Obj *obj = PLAYER41A080(i);
        if (obj == 0) {
          continue;
        }
        if ((obj->f1fc & 0x80) != 0 || LookAtBoth != 0 ||
            (g_unk009c5830 != 0 && PLAYER41A080(0) != 0 &&
             PLAYER41A080(0)->b9ef == i)) {
          NUVEC *src;
          if (g_unk009cb344 != 0 && (obj->f1f8 & 0x40000) != 0) {
            continue;
          }
          if (BonusWinner != -1 && i != BonusWinner) {
            continue;
          }
          if (PickupFlickerFrame != 0 && (obj->f1fc & 0x1000) == 0) {
            continue;
          }
          flagged[i] = obj->def->flags4 & 0x2000;
          if (flagged[i] != 0) {
            count++;
          }
          Unk418ef0((u8 *)obj, (Unk418efVec *)&camera_positions[n],
                    (i32)&cam->position);
          if (obj->b9db == 0x2b && obj->b257 == 0) {
            src = &obj->previous_position;
          } else {
            NUVEC *t;
            if (obj->b9db == 0x51 && obj->b9d9 == 1 && obj->p9bc != 0 &&
                obj->p9bc->f6c > 0.0f &&
                (t = (NUVEC *)FUN_005a7dd0((char *)obj->p9bc)) != 0) {
              NuVecSub(&d, t, &obj->position);
              NuVecScale(&d, &d, obj->p9bc->f6c);
              NuVecAdd(&d, &d, &obj->position);
              look = d;
              src = &look;
            } else {
              src = &obj->position;
            }
          }
          player_positions[n] = *src;
          if ((obj->def->flags4 & 0x2000) != 0) {
            lean[n] = RotDiff(0, obj->f132e != 0 ? obj->f132e : obj->f1304);
            tilt[n] = RotDiff(0, obj->f1308);
          } else {
            tilt[n] = lean[n] = 0;
          }
          heading[n] = obj->f246;
          objs[n] = obj;
          n++;
        }
      }
      if (n > 0) {
        complexsockposition_forcesock = movegamecamera_forcesock;
        i32 diff = SockSysCamera(
            (SOCKSYS_s *)WORLD41A080->sock_sys, &cam->position,
            cam->mode != cam->previous_mode, camera_positions, player_positions,
            n, (SOCKPOSITION_s *)&cam->sock_position, &pos, &target, &blend,
            &position_seek, &angle_seek, &shake, &separation);
        blend *= 1.5f;
        if (WORLD41A080->level->pullback_scale > 0.0f ||
            WORLD41A080->level->lateral_scale != 0.0f) {
          f32 push;

          u16 direction = NuAtan2D(target.x - pos.x, target.z - pos.z);
          NuVecSub(&look, &pos, &target);
          look.y = 0.0f;
          NuVecNorm(&look, &look);
          if (count <= 0) {
            push = 0.0f;
          } else {
            if (n == 2) {
              if (flagged[0] != 0) {
                if (flagged[1] != 0) {
                  u16 mid = heading[0] + RotDiff(heading[0], heading[1]) / 2;
                  angle = mid;
                } else {
                  angle = heading[0];
                }
              } else {
                angle = heading[1];
              }
            } else {
              if (flagged[0] != 0)
                angle = heading[0];
              else
                angle = heading[1];
            }
            diff = RotDiff(direction, angle);
            push = 0.0f;
            if (cam->sock_position.sock_index == -1 ||
                (WORLD41A080->sock_sys->sockets[cam->sock_position.sock_index]
                     .flags &
                 0x1000) == 0) {
              if (abs(diff) > 0x4000) {
                push = (abs(diff) - 0x4000) * (1.0f / 16384.0f);
              }
            }
          }
          cam->pullback_target =
              SeekLinearF(cam->pullback_target, push, FRAMETIME);
          cam->pullback = SeekValF(cam->pullback, cam->pullback_target, 3.0f);
          NuVecScale(&v50, &look,
                     cam->pullback * WORLD41A080->level->pullback_scale);
          NuVecAdd(&pos, &pos, &v50);
          NuVecAdd(&target, &target, &v50);
          tmp = 0.0f;
          if (count > 0 &&
              (cam->sock_position.sock_index == -1 ||
               (WORLD41A080->sock_sys->sockets[cam->sock_position.sock_index]
                    .flags &
                0x1000) == 0)) {
            tmp = 1.0f - abs(0x4000 - abs(diff)) * (1.0f / 16384.0f);
            if (diff < 0) {
              tmp = -tmp;
            }
          }
          cam->lateral_target =
              SeekLinearF(cam->lateral_target, tmp, FRAMETIME);
          cam->lateral = SeekValF(cam->lateral, cam->lateral_target, 3.0f);
          NuVecRotateY(&v50, &look, 0x4000);
          NuVecScale(&v50, &v50,
                     WORLD41A080->level->lateral_scale * 0.5f * cam->lateral);
          NuVecSub(&pos, &pos, &v50);
          NuVecSub(&target, &target, &v50);
        }
        if (WORLD41A080->level->roll_scale != 0.0f &&
            cam->mode == cam->previous_mode) {
          i32 total = 0;
          NuVecRotateY(&v8c, &v001, cam->yaw);
          for (i = 0; i < n; i++) {
            i32 r = -RotDiff(0, lean[i]);
            if (objs[i] != 0) {
              total +=
                  (i32)((objs[i]->f1464.x * v8c.x + objs[i]->f1464.z * v8c.z) *
                        r);
            }
          }
          tmp = WORLD41A080->level->roll_scale;
          if (n > 1) {
            tmp *= 1.0f / (f32)n;
          }
          alt_roll = (u16)((f32)total * tmp);
          roll = -1;
          has_roll = 1;
          roll_seek = 1.0f;
        }
        if (BonusWinner != -1) {
          f32 distance = NuVecDist(&pos, &target, &v50);
          NuVecNorm(&v50, &v50);
          NuVecScale(&v50, &v50, distance * 0.666f);
          NuVecAdd(&pos, &target, &v50);
        }
      }
      movegamecamera_forcesock = -1;
      break;
    }
    case 2:
      Minicam_Update();
      if (g_unk00acb698p != 0) {
        g_unk00acb670[0] = *g_unk00acb698p;
      }
      if (g_unk00acb694p != 0) {
        g_unk00acb670[1] = *g_unk00acb694p;
      }
      pos = ObstacleCamSpl->pts[0];
      target = ObstacleCamSpl->pts[1];
      if (g_unk00acb10e != 0) {
        angle_seek = position_seek = 10.0f;
      }
      if ((u16)ObstacleCamRotZ != 0) {
        roll = (u16)ObstacleCamRotZ;
      }
      Hint_CancelCurrent();
      break;
    case 4:
      pos = Door_CutCamPos0;
      target = Door_CutCamPos1;
      if (Door_CutLookAtPlayers != 0) {
        FUN_004198e0((i32)&pos, (Unk4198e0Vec *)&target);
      }
      ComplexSockPosition((SOCKSYS_s *)WORLD41A080->sock_sys, &pos, -1, -1,
                          (SOCKPOSITION_s *)&cam->sock_position);
      break;
    case 3:
      pos = WORLD41A080->splines->spline8->pts[0];
      target = WORLD41A080->splines->spline8->pts[1];
      if (g_unk009c5a00 != 0) {
        yaw = 0;
      }
      break;
    case 5: {
      f32 step = NuFabs((*(Unk41a080ViewCam *)&g_unk00936168).distance) * g_unk00936164 * FRAMETIME;
      if ((*(Unk41a080ViewCam *)&g_unk00936168).pad != 0) {
        move.x = rx * 127.5f * step;
        move.y = (*(Unk41a080ViewCam *)&g_unk00936168).pad->bound_pad->analog_l1 * step;
        move.y -= (*(Unk41a080ViewCam *)&g_unk00936168).pad->bound_pad->analog_l2 * step;
        move.z = -ry * 127.5f * step;
        NuVecRotateY(&move, &move, cam->yaw);
        NuVecAdd(&(*(Unk41a080ViewCam *)&g_unk00936168).target, &(*(Unk41a080ViewCam *)&g_unk00936168).target, &move);
        (*(Unk41a080ViewCam *)&g_unk00936168).pitch += (i32)(ly * 16384.0f * FRAMETIME);
        if ((*(Unk41a080ViewCam *)&g_unk00936168).pitch > 0x4000) {
          (*(Unk41a080ViewCam *)&g_unk00936168).pitch = 0x4000;
        } else if ((*(Unk41a080ViewCam *)&g_unk00936168).pitch < -0x4000) {
          (*(Unk41a080ViewCam *)&g_unk00936168).pitch = -0x4000;
        }
        (*(Unk41a080ViewCam *)&g_unk00936168).yaw += (i32)(lx * -16384.0f * FRAMETIME);
        if (((*(Unk41a080ViewCam *)&g_unk00936168).pad->bound_pad->digital_buttons & GAMEPAD_SELECT) ==
            0) {
          (*(Unk41a080ViewCam *)&g_unk00936168).distance -= (*(Unk41a080ViewCam *)&g_unk00936168).pad->bound_pad->analog_r1 *
                                     (0.1f / (*(Unk41a080ViewCam *)&g_unk00936168).f1c);
          (*(Unk41a080ViewCam *)&g_unk00936168).distance += (*(Unk41a080ViewCam *)&g_unk00936168).pad->bound_pad->analog_r2 *
                                     (0.1f / (*(Unk41a080ViewCam *)&g_unk00936168).f1c);
          if ((*(Unk41a080ViewCam *)&g_unk00936168).distance < 0.1f) {
            (*(Unk41a080ViewCam *)&g_unk00936168).distance = 0.1f;
          }
        }
      }
      pos = (*(Unk41a080ViewCam *)&g_unk00936168).target;
      target = (*(Unk41a080ViewCam *)&g_unk00936168).target;
      target.y += (*(Unk41a080ViewCam *)&g_unk00936168).height;
      NuVecRotateX(&v8c, &v001, (*(Unk41a080ViewCam *)&g_unk00936168).pitch);
      NuVecRotateY(&v8c, &v8c, (*(Unk41a080ViewCam *)&g_unk00936168).yaw);
      pos.x += (*(Unk41a080ViewCam *)&g_unk00936168).distance * v8c.x;
      pos.y += (*(Unk41a080ViewCam *)&g_unk00936168).distance * v8c.y;
      pos.z += (*(Unk41a080ViewCam *)&g_unk00936168).distance * v8c.z;
      break;
    }
    case 7:
      FUN_00611d20(&pos, &target);
      break;
    case 10: {
      Unk41a080Spline *spline = (Unk41a080Spline *)Unk_004963e0();
      pos = spline->pts[0];
      target = spline->pts[1];
      if (g_unk009c9718 != 0) {
        target.y = *g_unk009c9718;
      }
      angle_seek = position_seek = 10.0f;
      break;
    }
    case 6:
      pos = WORLD41A080->splines->spline60->pts[0];
      target = WORLD41A080->splines->spline60->pts[1];
      pos.x += NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 9.321f) /
                                 9.321f * 65536.0f)) *
               0.05f;
      pos.y += NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 5.792f) /
                                 5.792f * 65536.0f)) *
               0.025f;
      pos.z += NuSinApprox((u16)(NuFmod(GameTimer.time_elapsed, 7.183f) /
                                 7.183f * 65536.0f)) *
               0.025f;
      break;
    case 12: {
      tmp = ((u8 *)&g_unk00aca880)[0] == 2 ? g_unk00936158 : 6.0f;
      tmp = (g_unk00a95fa4 + tmp) / 100.0f;
      f32 t2 = tmp;
      if (g_unk00936148 < tmp) {
        ((u8 *)&g_unk00aca880)[1] = 1;
        tmp = g_unk00936148;
      }
      PointAlongSpline(WORLD41A080->sock_sys->sockets->spline, tmp, &target,
                       (u16 *)&angle, 0, 0);
      if (t2 > 1.0f) {
        t2 = 1.0f;
      }
      PointAlongSpline(WORLD41A080->sock_sys->sockets->spline, t2, &along, 0, 0,
                       0);
      NuVecRotateY(&v8c, &v001, (u16)angle);
      NuVecRotateY(&v8c, &v8c, 0x4000);
      v50.x = v50.z = 0.0f;
      n = 0;
      for (i = 0; i < 2; i++) {
        if (PLAYER41A080(i) != 0) {
          d.x = PLAYER41A080(i)->collision_position.x - target.x;
          d.z = PLAYER41A080(i)->collision_position.z - target.z;
          f32 dot = DotXZ(d, v8c);
          v50.x += dot * v8c.x;
          v50.z += dot * v8c.z;
          n++;
        }
      }
      if (n == 2) {
        v50.x *= 0.5f;
        v50.z *= 0.5f;
      }
      NuVecAdd(&pos, &target, &g_unk0093614c);
      pos.x += v50.x;
      pos.z += v50.z;
      target.x = along.x + v50.x;
      target.z = along.z + v50.z;
      NuVecSub(&v50, &target, &pos);
      pitch = -NuAtan2D(v50.y, NuFsqrt(MagSqrXZ(v50)));
      yaw = NuAtan2D(v50.x, v50.z);
      position_seek = 8.0f;
      break;
    }
    }
    InteractiveDisplayManager::UpdateCamera(pos, target);
    if (cam->mode == old_mode) {
      if (old_sock.sock_index != -1 && cam->sock_position.sock_index != -1 &&
          (cam->sock_position.candidate_count != old_sock.candidate_count ||
           cam->sock_position.sock_index != old_sock.sock_index)) {
        GameCam_Blend(cam, blend, 0.0f, 1);
      } else if (cam->sock_position.sock_index != old_sock.sock_index) {
        GameCam_Blend(cam, 1.0f, 0.0f, 1);
      }
    }
    // Exact, but this spelling is a guess: a second one-pass loop, for the same
    // reason.
    for (i32 j = 0; j < 1; j++) {
      if (cam->reset_blend != 0) {
        cam->reset_blend = 0;
        cam->blend_destination_pos = pos;
        cam->blend_destination_target = target;
      }
      if (cam->blend_time < cam->blend_duration) {
        if (cam->blend_curve > 0.0f) {
          cam->blend_curve -= FRAMETIME;
        } else {
          cam->blend_time += FRAMETIME;
          if (cam->blend_duration < cam->blend_time) {
            cam->blend_time = cam->blend_duration;
          }
        }
      }
      if (cam->blend_time < cam->blend_duration) {
        ratio = cam->blend_time / cam->blend_duration;
        eased = ratio;
        eased += ratio;
        if (eased > 1.0f) {
          eased = 1.0f;
        }
      } else {
        ratio = eased = 0.0f;
      }
    }
    if (cam->blend_time < cam->blend_duration) {
      cam->blend_start_position.x =
          (cam->blend_destination_pos.x - cam->blend_end_position.x) * ratio +
          cam->blend_end_position.x;
      cam->blend_start_position.y =
          (cam->blend_destination_pos.y - cam->blend_end_position.y) * ratio +
          cam->blend_end_position.y;
      cam->blend_start_position.z =
          (cam->blend_destination_pos.z - cam->blend_end_position.z) * ratio +
          cam->blend_end_position.z;
      cam->blend_start_target.x =
          (cam->blend_destination_target.x - cam->blend_end_target.x) * ratio +
          cam->blend_end_target.x;
      cam->blend_start_target.y =
          (cam->blend_destination_target.y - cam->blend_end_target.y) * ratio +
          cam->blend_end_target.y;
      cam->blend_start_target.z =
          (cam->blend_destination_target.z - cam->blend_end_target.z) * ratio +
          cam->blend_end_target.z;
    }
    cam->position_seek = position_seek;
    cam->angle_seek = angle_seek;
    if (cam->mode != old_mode && cam->blend_time >= cam->blend_duration) {
      cam->position = pos;
      cam->position_seek = position_seek;
      cam->angle_seek = angle_seek;
    } else {
      if (cam->blend_time < cam->blend_duration) {
        pos.x = (pos.x - cam->blend_start_position.x) * ratio +
                cam->blend_start_position.x;
        pos.y = (pos.y - cam->blend_start_position.y) * ratio +
                cam->blend_start_position.y;
        pos.z = (pos.z - cam->blend_start_position.z) * ratio +
                cam->blend_start_position.z;
      }
      tmp = position_seek * FRAMETIME;
      if (tmp > 1.0f) {
        tmp = 1.0f;
      }
      tmp = g_unk00936144 * tmp;
      cam->position.x = (pos.x - cam->position.x) * tmp + cam->position.x;
      cam->position.y = (pos.y - cam->position.y) * tmp + cam->position.y;
      cam->position.z = (pos.z - cam->position.z) * tmp + cam->position.z;
    }
    cam->desired_position = pos;
    cam->target = target;
    dx = cam->target.x - cam->position.x;
    dy = cam->target.y - cam->position.y;
    dz = cam->target.z - cam->position.z;
    i32 want_pitch;
    if (pitch == -1) {
      want_pitch = -NuAtan2D(dy, NuFsqrt(dx * dx + dz * dz)) & 0xffff;
    } else {
      want_pitch = pitch;
    }
    if (cam->blend_time < cam->blend_duration && cam->blend_mode == 2) {
      want_pitch = (i32)(RotDiff(cam->blend_start_pitch, want_pitch) * eased) +
                   cam->blend_start_pitch;
    }
    cam->desired_pitch = want_pitch;
    i32 want_yaw = yaw;
    if (want_yaw == -1) {
      want_yaw = NuAtan2D(dx, dz);
    }
    if (cam->blend_time < cam->blend_duration && cam->blend_mode == 2) {
      want_yaw = (i32)(RotDiff(cam->blend_start_yaw, want_yaw) * eased) +
                 cam->blend_start_yaw;
    }
    cam->desired_yaw = want_yaw;
    i32 want_roll;
    if (roll == -1) {
      want_roll = has_roll != 0 ? (u16)alt_roll : 0;
    } else {
      want_roll = roll;
    }
    if (cam->blend_time < cam->blend_duration && cam->blend_mode == 2) {
      want_roll = (i32)(RotDiff(cam->blend_start_roll, want_roll) * eased) +
                  cam->blend_start_roll;
    }
    cam->desired_roll = want_roll;
    if (cam->mode != old_mode && cam->blend_time >= cam->blend_duration) {
      cam->pitch = want_pitch;
      cam->yaw = want_yaw;
      cam->roll = want_roll;
    } else {
      if (pitch != -1) {
        cam->pitch = pitch;
      } else {
        if (NuAngSubInline(cam->pitch, want_pitch) < 0) {
          g_unk00936144 += FRAMETIME;
          if (g_unk00936144 > 1.0f) {
            g_unk00936144 = 1.0f;
          }
        }
        cam->pitch = SeekRot(cam->pitch, want_pitch,
                             NuFsqrt(g_unk00936144) * cam->angle_seek);
      }
      if (yaw != -1) {
        cam->yaw = yaw;
      } else {
        cam->yaw = SeekRot(cam->yaw, want_yaw, g_unk00936144 * cam->angle_seek);
      }
      if (roll != -1) {
        cam->roll = roll;
      } else {
        used_roll_seek = roll_seek > 0.0f ? roll_seek : cam->angle_seek;
        cam->roll =
            SeekRot(cam->roll, want_roll, g_unk00936144 * used_roll_seek);
      }
    }
    i32 rot_x = cam->pitch;
    i32 rot_y = cam->yaw;
    i32 rot_z = cam->roll;
    g_unk00936144 += FRAMETIME * 0.1f;
    if (g_unk00936144 > 1.0f) {
      g_unk00936144 = 1.0f;
    }
    CamPadSway_005a1770(cam);
    i32 matrices = 0;
    memset(&sum, 0, sizeof(sum));
    for (i = 0; i < 2; i++) {
      if (PLAYER41A080(i) != 0 && (PLAYER41A080(i)->f1fc & 0x80) != 0 &&
          PLAYER41A080(i)->b15c2 == 4) {
        NuVecAdd((NUVEC *)&sum.m00, (NUVEC *)&sum.m00,
                 (NUVEC *)PLAYER41A080(i)->f1098[0]);
        NuVecAdd((NUVEC *)&sum.m10, (NUVEC *)&sum.m10,
                 (NUVEC *)PLAYER41A080(i)->f1098[1]);
        NuVecAdd((NUVEC *)&sum.m20, (NUVEC *)&sum.m20,
                 (NUVEC *)PLAYER41A080(i)->f1098[2]);
        matrices++;
      }
    }
    if (matrices > 0) {
      NuMtxSetIdentity(&cam->mtx);
      if (matrices > 1) {
        tmp = 1.0f / (f32)matrices;
        NuVecScale((NUVEC *)&sum.m00, (NUVEC *)&sum.m00, tmp);
        NuVecScale((NUVEC *)&sum.m10, (NUVEC *)&sum.m10, tmp);
        NuVecScale((NUVEC *)&sum.m20, (NUVEC *)&sum.m20, tmp);
        NuVecNorm((NUVEC *)&sum.m00, (NUVEC *)&sum.m00);
        NuVecNorm((NUVEC *)&sum.m10, (NUVEC *)&sum.m10);
        NuVecNorm((NUVEC *)&sum.m20, (NUVEC *)&sum.m20);
      }
      *(NUVEC *)&cam->mtx.m00 = *(NUVEC *)&sum.m00;
      *(NUVEC *)&cam->mtx.m10 = *(NUVEC *)&sum.m10;
      *(NUVEC *)&cam->mtx.m20 = *(NUVEC *)&sum.m20;
      NuMtxTranslate(&cam->mtx, &cam->position);
      cam->render_mtx = cam->mtx;
      NuMtxPreRotateZ(&cam->render_mtx, rot_z);
      NuVecNorm((NUVEC *)&cam->render_mtx.m00, (NUVEC *)&cam->render_mtx.m00);
      NuVecNorm((NUVEC *)&cam->render_mtx.m10, (NUVEC *)&cam->render_mtx.m10);
      NuVecNorm((NUVEC *)&cam->render_mtx.m20, (NUVEC *)&cam->render_mtx.m20);
      cam->target_mtx = cam->render_mtx;
    } else {
      NuMtxSetRotationZ(&cam->mtx, rot_z);
      NuMtxRotateX(&cam->mtx, (u16)cam->adjusted_pitch_offset + rot_x);
      NuMtxRotateY(&cam->mtx, (u16)cam->adjusted_yaw_offset + rot_y);
      NuMtxTranslate(&cam->mtx, &cam->position);
      cam->render_mtx = cam->mtx;
      NuMtxSetRotationZ(&cam->target_mtx, rot_z);
      NuMtxRotateX(&cam->target_mtx, rot_x);
      NuMtxRotateY(&cam->target_mtx, rot_y);
      NuMtxTranslate(&cam->target_mtx, &cam->position);
    }
    if (cam->judder_time > 0.0f) {
      cam->judder_time -= FRAMETIME;
      if (cam->judder_time > 0.0f) {
        i32 full =
            ((1 - (i32)(cam->judder_duration / -0.333f)) * 360 << 16) / 360;
        f32 wave = NuSinApprox((i32)((cam->judder_duration - cam->judder_time) /
                                     cam->judder_duration * full));
        f32 amount = cam->judder_duration * 546.0f;
        amount = wave * amount;
        tmp = cam->judder_time / cam->judder_duration * amount;
        if (cam->judder_reverse != 0) {
          tmp = -tmp;
        }
        if (cam->judder_axis == 0) {
          NuMtxPreRotateX(&cam->render_mtx, (u16)tmp);
        } else if (cam->judder_axis == 1) {
          NuMtxPreRotateY(&cam->render_mtx, (u16)tmp);
        } else {
          NuMtxPreRotateZ(&cam->render_mtx, (u16)tmp);
        }
      }
    }
    if (Cheat_PowerUpActive(-1) != 0)
      shake = 0.5f;
    else if (Cheat_IsOn(&Cheat[54]) != 0 &&
             ((((Unk41a080Obj *)player) != 0 &&
               ((Unk41a080Obj *)player)->b9db == 0x54) ||
              (((Unk41a080Obj *)player2) != 0 &&
               ((Unk41a080Obj *)player2)->b9db == 0x54)))
      shake = 0.5f;
    GameCam_UpdateShake(cam, shake);
    cam->shaken_right = *(NUVEC *)&cam->render_mtx.m00;
    cam->shaken_up = *(NUVEC *)&cam->render_mtx.m10;
    cam->dir = *(NUVEC *)&cam->render_mtx.m20;
    ((Unk41a080Camera *)((nucamera_s *)pNuCam))->mtx = cam->render_mtx;
    NuCameraSet((nucamera_s *)((nucamera_s *)pNuCam));
    MakePlayPlanes((PlayCam *)cam);
    FUN_004199a0();
  } else {
    CamResetFloats_005a1720(cam);
  }
}

// FUNCTION: LEGOBATMAN 0x0041cfe0
void Unk_0041cfe0(void) {}
