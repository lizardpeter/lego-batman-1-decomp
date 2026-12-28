// batman/, file unknown: inline virtuals of the level-object classes,
// emitted between 0x4f6c80 and 0x4f7530 (before LoadPerm2).

#include "../gameapi/apiobject_load.h"
#include "../gameapi/apiobject_unk_types.h"
#include "../gameapi/bolts_unk_types.h"
#include "../gameapi/characters_unk_types.h"
#include "../gameapi/characters_unk_vars.h"
#include "../gameapi/cheat_types.h"
#include "../gameapi/cutscene/cutscene_types.h"
#include "../gameapi/cutscene/gcutscn_vars.h"
#include "../gameapi/cutscene_unk_types.h"
#include "../gameapi/gamestatus_lsw_unk_vars.h"
#include "../gameapi/screen_unk_vars.h"
#include "../gameapi/unk_00648950_vars.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "interactivedisplay.h"
#include "interactivedisplaymanager.h"
#include "leveldata_unk.h"
#include "levels_unk_types.h"
#include "shop_unk_vars.h"
#include "shopcomputer.h"
#include "text_unk_types.h"
#include "text_unk_vars.h"
#include "unk_0041d1c0_types.h"
#include "unk_0041d1c0_vars.h"
#include "unk_004aed90_vars.h"
#include "unk_005bd720_vars.h"
#include "worldmap.h"
#include <string.h>

#include "../gameapi/apiobject_unk_api.h"
#include "../gameapi/characters_unk_api.h"
#include "../gameapi/cutscene/gcutscn_api.h"
#include "../gameapi/cutscene_unk_api.h"
#include "../gameapi/gizturret_unk_api.h"
#include "../gameapi/gamemenuall_api.h"
#include "../gameapi/gameliball_api.h"
#include "../gameapi/ripples_unk_api.h"
#include "../gameapi/unk_00584780_api.h"
#include "../gameapi/unk_0058b6d0_api.h"
#include "../gameapi/utilities_unk_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/nu3d/nu3d_pc_includes_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "pc/d3dCore.h"
#include "pcsettings.h"
#include "text_unk_api.h"
#include "unk_0041d1c0_api.h"
#include "unk_00431950_api.h"
#include "unk_004395a0_api.h"
#include "unk_004dbbc0_api.h"
#include "unk_004f28c0_api.h"
#include "unk_004b18d0_vars.h"
#include "hub_unk_vars.h"
#include "aiconditions_unk_api.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../gameapi/timer_unk.h"

struct SpecialSlot {
  u32 v[3];
};
void *g_unk009ccedc;
SpecialSlot g_unk009ccee0[2];
char g_unk009440e8[2][0x20] = {"biplane", "prop"};

extern f32 g_unk008515b0;
f32 g_unk00944260 = 0.075f;

struct ClearView2 {
  i32 i0;
  char pad4[8];
  char a[0x22c];
  char pad238[0x258 - 0x238];
  char b[0x22c];
  i32 i484;
  void Clear();
};

// FUNCTION: LEGOBATMAN 0x004f4450
i32 Unk_004f4450(i32 a, i32 b) { return b; }

// FUNCTION: LEGOBATMAN 0x004f4460
void Unk_004f4460(void) {}

// FUNCTION: LEGOBATMAN 0x004f4470
void ClearView2::Clear() {
  memset(b, 0, 0x22c);
  i0 = 0;
  i484 = 0;
  memset(a, 0, 0x22c);
}

struct Unk_004f44c0_s {
  u8 unk_00[0x10];
  char name[1]; // 0x10
  void SetName(const char *src);
};

// FUNCTION: LEGOBATMAN 0x004f44c0
void Unk_004f44c0_s::SetName(const char *src) { NuStrCpy(name, src); }

// FUNCTION: LEGOBATMAN 0x004f44e0
IconSlideMenu::IconSlideMenu() {
  count = 0;
  mode = 0;
}

struct Unk_004f44f0_s {
  f32 v00[3]; // 0x00
  u8 pad0c[0x10 - 0x0c];
  f32 f10, f14, f18; // 0x10
  u8 pad1c[0x20 - 0x1c];
  i32 f20;           // 0x20
  f32 f24;           // 0x24
  i32 f28, f2c, f30; // 0x28
  i32 f34, f38;      // 0x34
  f32 f3c;           // 0x3c
  i32 f40;           // 0x40
  Unk_004f44f0_s();
};

// FUNCTION: LEGOBATMAN 0x004f44f0
Unk_004f44f0_s::Unk_004f44f0_s() {
  v00[0] = v00[1] = v00[2] = 0.0f;
  f20 = 0;
  f18 = 0.0f;
  f28 = 0;
  f14 = 0.0f;
  f2c = -1;
  f10 = 0.0f;
  f30 = 0;
  f34 = 0;
  f24 = 20.0f;
  f38 = -1;
  f3c = 1.0f;
  f40 = 0;
}

// FUNCTION: LEGOBATMAN 0x004f4540
WorldMapInfo::WorldMapInfo() {
  f32 zero = 0.0f;
  f32 twenty = 20.0f;
  f32 one = 1.0f;
  WorldMapLocation *p = locations;
  i32 i = 15;
  do {
    p->area = 0;
    p->pos.z = zero;
    p->type = 0;
    p->pos.y = zero;
    p->i2c = -1;
    p->pos.x = zero;
    p->open = 0;
    p->v10.z = zero;
    p->complete = 0;
    p->v10.y = zero;
    p->id = -1;
    p->v10.x = zero;
    p->scaling = 0;
    p->f24 = twenty;
    p->scale = one;
    p++;
  } while (--i >= 0);
  zoom_playback_min = 0.4f;
  zoom_playback_max = 0.5f;
  zoom_interactive_min = 0.6f;
  zoom_interactive_max = 0.75f;
  map_aspect_ratio = one;
  pointer_radius = g_unk00944260;
  magnification = 1.6f;
  colour_mainline.r = one;
  colour_nextlocation.g = one;
  colour_mainline.g = zero;
  colour_mainline.b = zero;
  colour_nextlocation.r = zero;
  colour_nextlocation.b = zero;
}

// FUNCTION: LEGOBATMAN 0x004f4650
void ClearSpecialSlots(void) {
  g_unk009ccee0[0].v[0] = 0;
  g_unk009ccee0[0].v[1] = 0;
  g_unk009ccee0[0].v[2] = 0;
  g_unk009ccee0[1].v[0] = 0;
  g_unk009ccee0[1].v[1] = 0;
  g_unk009ccee0[1].v[2] = 0;
}

char g_unk0094409c[64] = {115, 116, 117, 102, 102, 92,  98, 105, 112, 108,
                          97,  110, 101, 46,  103, 115, 99, 0,   0,   0,
                          0,   0,   0,   0,   0,   0,   0,  0,   0,   0,
                          0,   0,   115, 116, 117, 102, 102};

// FUNCTION: LEGOBATMAN 0x004f4680
i32 FUN_004f4680(u32 *p, i32 a) {
  *p = (*p + 3) & ~3;
  void *s = NuGScnRead((variptr_u *)p, *(variptr_u *)&a, g_unk0094409c);
  g_unk009ccedc = s;
  return s != 0;
}

// FUNCTION: LEGOBATMAN 0x004f46c0
void FindSpecialSlots(void) {
  SpecialSlot *out = g_unk009ccee0;
  i32 name = (i32)g_unk009440e8;
  for (; name < (i32)g_unk009440e8 + 0x40; name += 0x20, out++) {
    memset(out, 0, sizeof(*out));
    if (g_unk009ccedc != 0) {
      NuSpecialFind((nugscn_s *)g_unk009ccedc, (nuhspecial_s *)out,
                    (char *)name, 1);
    }
  }
}

struct HintMtx {
  f32 m[4][4];
};
#include "../nu2api/numath/nuvec.h"
extern void FUN_0063e140(f32 v);
// GLOBAL: LEGOBATMAN 0x00944140
f32 g_unk00944140 = 1.0f;
// GLOBAL: LEGOBATMAN 0x0094413c
f32 g_unk0094413c = 2.0f;
// GLOBAL: LEGOBATMAN 0x00944134
u16 g_unk00944134 = 2730;
// GLOBAL: LEGOBATMAN 0x00944138
u16 g_unk00944138 = 24576;
// GLOBAL: LEGOBATMAN 0x00944144
f32 g_unk00944144 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00944128
nuvec_s g_unk00944128 = {-0.5f, -0.5f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009440dc
nuvec_s g_unk009440dc = {0.16f, 0.16f, 0.16f};
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x009cca74
extern f32 PANEL3DMULX;
// GLOBAL: LEGOBATMAN 0x009ccac4
extern f32 PANEL3DMULY;

// FUNCTION: LEGOBATMAN 0x004f4720
void FUN_004f4720(f32 t, f32 p) {
  HintMtx m;
  nuvec_s v;
  i32 i;
  if (p == 0.0f || p >= g_unk0094413c + g_unk00944140 || g_unk009ccedc == 0) {
    return;
  }
  NuVecRotateX(&v, &v001, g_unk00944134);
  NuVecRotateY(&v, &v, g_unk00944138);
  FUN_0063e140(g_unk00944144);
  for (i = 0; i < 2; i++) {
    if (NuSpecialExistsFn((nuhspecial_s *)&g_unk009ccee0[i])) {
      NuMtxSetScale((numtx_s *)&m, &g_unk009440dc);
      if (i == 1) {
        NuMtxRotateZ((numtx_s *)&m,
                     (u16)(i32)((f64)NuFmod(t, 0.3f) / (f64)0.3f * 65536.0));
      }
      NuMtxRotateZ((numtx_s *)&m,
                   (i32)(NuSinApprox((u16)(i32)((f64)NuFmod(t, 3.321f) /
                                                (f64)3.321f * 65536.0)) *
                         1638.0));
      if (p < g_unk0094413c) {
        f32 r = p / g_unk0094413c;
        f32 s = 1.0f - NuSinApprox((i32)(r * 16384.0));
        NuMtxRotateZ((numtx_s *)&m, (i32)(-s * 65536.0));
      } else if (p > g_unk0094413c) {
        f32 r = (p - g_unk0094413c) /
                ((g_unk00944140 + g_unk0094413c) - g_unk0094413c);
        f32 s = 1.0f - NuSinApprox(0x4000 - (i32)(r * -16384.0));
        NuMtxRotateZ((numtx_s *)&m, (i32)(-s * 49152.0));
      }
      NuMtxRotateX((numtx_s *)&m,
                   (i32)(NuSinApprox((u16)(i32)((f64)NuFmod(t, 2.888f) /
                                                (f64)2.888f * 65536.0)) *
                         1092.0));
      NuMtxRotateY((numtx_s *)&m,
                   (i32)(NuSinApprox((u16)(i32)((f64)NuFmod(t, 4.123f) /
                                                (f64)4.123f * 65536.0)) *
                         546.0));
      NuMtxRotateX((numtx_s *)&m, g_unk00944134);
      NuMtxRotateY((numtx_s *)&m, g_unk00944138);
      NuMtxTranslate((numtx_s *)&m, &g_unk00944128);
      m.m[3][0] += NuSinApprox((u16)(i32)((f64)NuFmod(t, 4.321f) / (f64)4.321f *
                                          65536.0)) *
                   0.025f;
      m.m[3][1] += NuSinApprox((u16)(i32)((f64)NuFmod(t, 4.999f) / (f64)4.999f *
                                          65536.0)) *
                   0.025f;
      m.m[3][2] += NuSinApprox((u16)(i32)((f64)NuFmod(t, 8.662f) / (f64)8.662f *
                                          65536.0)) *
                   0.025f;
      f32 s;
      if (p < g_unk0094413c) {
        f32 r = p / g_unk0094413c;
        s = 1.0f - NuSinApprox((i32)(r * 16384.0));
        m.m[3][0] = m.m[3][0] - s;
        s = (f32)(s * 3.0);
        m.m[3][0] -= v.x * s;
        m.m[3][1] -= v.y * s;
        m.m[3][2] -= v.z * s;
      } else if (p > g_unk0094413c) {
        f32 r = (p - g_unk0094413c) /
                ((g_unk00944140 + g_unk0094413c) - g_unk0094413c);
        f32 q = 1.0f - NuSinApprox(0x4000 - (i32)(r * -16384.0));
        s = q + q;
        m.m[3][0] += v.x * s;
        m.m[3][1] += v.y * s;
        m.m[3][2] += v.z * s;
      }
      m.m[3][0] *= PANEL3DMULX;
      m.m[3][1] *= PANEL3DMULY;
      DrawPanel3DObjectMtxNoAlpha((nuhspecial_s *)&g_unk009ccee0[i],
                                  (numtx_s *)&m);
    }
  }
}

struct SpecialMtx {
  u32 v[16];
};
void *g_unk009cd0c8;
// GLOBAL: LEGOBATMAN 0x00944058
char g_unk00944058[32] = "esrb_ten";
char g_unk00944078[32] = "esrb_ten";

struct Unk4f4ea0Game {
  char pad0[0x10];
  u8 f10;
};
struct Unk4f4ea0Cam {
  char pad0[0x48];
  f32 f48;
};
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
struct nucamera_s;
struct numtx_s;
extern numtx_s *pNuCam;
struct GAMESAVE_s;
struct numtx_s;

extern f32 g_unk00944148;
f32 g_unk0094414c = 0.2f;

// FUNCTION: LEGOBATMAN 0x004f4e40
void FUN_004f4e40() {
  if (g_unk009ccedc != 0) {
    NuGScnRemove((Unk007325c0Obj *)g_unk009ccedc);
    g_unk009ccedc = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x004f4e70
f32 Unk_004f4e70(f32 a) {
  f32 total = g_unk00944148 + (g_unk00944148 + a) + g_unk0094414c;
  return total;
}

// FUNCTION: LEGOBATMAN 0x004f4ea0
void FUN_004f4ea0() {
  if (((Unk4f4ea0Game *)Game_)->f10 != 0) {
    f32 r;
    switch ((u32)g_PCSettings.widescreen) {
    case 1:
      r = 16.0f / 9.0f;
      break;
    case 2:
      r = 1.6f;
      break;
    case 3:
      r = d3dCore.aspect2;
      break;
    case 0:
      r = 4.0f / 3.0f;
      break;
    default:
      r = 4.0f / 3.0f;
      break;
    }
    ((Unk4f4ea0Cam *)((nucamera_s *)pNuCam))->f48 = 1.0f / r;
  } else {
    ((Unk4f4ea0Cam *)((nucamera_s *)pNuCam))->f48 = 0.75f;
  }
}

struct Unk4f5000Tbl {
  i32 f_0;
  const char *f_4;
  const char *name;
  i32 f_c;
};
// GLOBAL: LEGOBATMAN 0x00944158
Unk4f5000Tbl g_unk00944158[4] = {{0, "batman", "batman_titles", 1050905},
                                 {0, "batman", "batman", 1050905},
                                 {0, "henchman", "r_goon", 99},
                                 {0, "bat", "bat", 1}};

struct Unk4f5000Ent {
  char pad0[0x40];
  char *name; // 0x40
  char pad44[0x50 - 0x44];
  Unk4f5000Tbl *tbl; // 0x50
  i32 f54;
  char pad58[0x5c - 0x58];
  u8 f5c;
  char pad5d;
  u8 f5e;
  char pad5f;
  u8 f60;
  char pad61[0x64 - 0x61];
};
struct Unk4f5000List {
  Unk4f5000Ent *base;
  u16 count;
};
struct Unk4f5000Obj {
  char pad0[0x18];
  Unk4f5000List *list;
  i32 *p1c;
};

// FUNCTION: LEGOBATMAN 0x004f4f40
static Unk4f5000Tbl *Unk4f5000Find(const char *name) {
  for (i32 j = 0; j < 4; j++) {
    if (NuStrICmp(name, g_unk00944158[j].name) == 0)
      return &g_unk00944158[j];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f4fa0
static void Unk4f5000Init(Unk4f5000Obj *obj, Unk4f5000Ent *e) {
  e->f5c |= 2;
  e->tbl = Unk4f5000Find(e->name);
  if (e->tbl == 0)
    Unk_004f4330(e->name);
  i32 *pp = obj->p1c;
  if (e->f5e != 0 && e->f54 < 0xff) {
    e->f60 = (u8)e->f54;
    e->f54 = e->f54 * 0x64 + *pp;
  } else {
    e->f60 = 0xff;
  }
}

// Keeps Unk4f5000Init alive and static until its other caller is in this file.
void Unk_InlineUser_004f4fa0(Unk4f5000Obj *obj, Unk4f5000Ent *e) {
  Unk4f5000Init(obj, e);
}

// FUNCTION: LEGOBATMAN 0x004f5000
void Unk4f5000(Unk4f5000Obj *obj) {
  Unk4f5000List *list = obj->list;
  for (i32 i = 0; i < list->count; i++) {
    Unk4f5000Init(obj, &list->base[i]);
  }
}

static void *g_unk009cd0c0;
extern void FUN_004f5d40();

extern i32 Text_Language;
char *Text_GetLanguagePath(i32 language);

// FUNCTION: LEGOBATMAN 0x004f5d90
static void Legal_GetName(char *buf) {
  i32 flag = g_unk00a96070;
  NuStrCpy(buf, "legal");
  if (!flag && (Text_Language == 2 || Text_Language == 3)) {
    NuStrCat(buf, "_us");
  } else if (!flag && Text_Language == 5) {
    NuStrCat(buf, "_usfrench");
  } else if (!flag && Text_Language == 6) {
    NuStrCat(buf, "_usspanish");
  } else {
    NuStrCat(buf, "_");
    NuStrCat(buf, Text_GetLanguagePath(Text_Language));
  }
}

struct BatIdentChar {
  void *result;
  char *dir;
  char *file;
  int pad;
};
int g_unk00944150 = 1;

static int g_unk009cd0b8;
void *g_unk009ccf08;
void *g_unk009ccf0c;
void *g_unk009ccefc;
void *g_unk009ccf00;
f32 g_unk009cd078;
f32 g_unk009cd07c;
f32 g_unk009cd080;
f32 g_unk009cd084;
f32 g_unk009cd088;
f32 g_unk009cd08c;
f32 g_unk009cd090;
f32 g_unk009cd094;
u8 g_unk009cd098;
u8 g_unk009cd099;
f32 g_unk009ccf60;
f32 g_unk009ccf64;
f32 g_unk009ccf68;
extern f32 g_unk00a95fe4;
i32 g_unk009cd0a0;
f32 g_unk009cd0bc;
void *g_unk009ccef8;
struct Unk00732530Obj;
void NuGCutSceneFixUp(void *asset, void *gscene, void *extra_scene, i32 page);
struct BURN_SET;

struct ShModel {
  char pad0[0x168];
  i32 c168;
  char pad16c[0x24];
  i32 c190;
};
struct ShSrc {
  ShModel *model;
  i32 pad4, pad8;
  u32 mask;
};
struct ShEntry {
  ShSrc *src;
  i32 pad4, pad8;
  f32 t;
  i32 pad10, pad14;
};
struct ShRec {
  char pad0[0x48];
  void *anim;
  void *shadow;
  char pad50[0xc];
  u8 f5c;
};
struct ShBase {
  char pad0[0x18];
  char *base;
};
struct ShQ {
  char pad0[0x18];
  i32 *recs;
  char pad1c[0x25];
  u8 f41;
};
struct ShOwner {
  char pad0[0x18];
  f32 mtx[16];
  char pad58[0];
};
struct ShObj {
  char pad0[0x18];
  char mtx[0x40];
  ShQ *q;
  char pad5c[0x2c];
  u8 f88;
  char pad89[0x1b];
  ShEntry **entries;
};
extern void EnableShadowMapRendering(i32 enable);
extern void ResetShadowMapRendering(void);
extern void FUN_0063e330(void *c, f32 f, void *a, void *buf);

// FUNCTION: LEGOBATMAN 0x004f5110
static __declspec(noinline) i32 FUN_004f5110(ShModel *model, u16 *list,
                                             u32 mask) {
  i32 count = 0;
  u32 bit = 1;
  for (i32 i = 0; i < 32 && model->c190 > i; i++) {
    if ((mask & bit) != 0) {
      *list++ = (u16)i;
      ++count;
    }
    bit <<= 1;
  }
  return count;
}

// Keeps FUN_004f5110 alive and static until its caller is known.
i32 Unk_InlineUser_004f5110(u16 *list, u32 mask, ShModel *model) {
  return FUN_004f5110(model, list, mask);
}

// FUNCTION: LEGOBATMAN 0x004f5150
void Unk_004f5150(i32 idx, ShObj *obj, f32 t) {
  u16 list[32];
  f32 c1044[0x400]; // 64 matrices
  f32 mtx[16];
  i32 m1088, m108c, m1090;
  i32 flag;
  f32 scale = 1.0f;
  u32 mask = 0xffffffff;
  ShEntry *ent = &(*obj->entries)[idx];
  ShSrc *src = ent->src;
  if (src != 0) {
    ShQ *q = obj->q;
    ShRec *rec = (ShRec *)((char *)*q->recs + idx * 100);
    ShModel *model = src->model;
    if (model != 0) {
      NuGCutCharAnimProcess((cut_load_character_s *)rec, t, (numtx_s *)mtx,
                            &flag, (u32 *)&m1088, (f32 *)&m108c, (f32 *)&m1090,
                            &scale, (i32 *)&mask);
      if (flag != 0) {
        if (mask == 0xffffffff) {
          mask = src->mask;
        }
        i32 count = 0;
        u16 *p = list;
        u32 bit = 1;
        for (i32 i = 0; i < 32 && model->c190 > i; i++) {
          if ((mask & bit) != 0) {
            *p++ = (u16)i;
            ++count;
          }
          bit <<= 1;
        }
        if (count >= 1) {
          void *shadow;
          ent->t = t;
          void *anim = rec->anim;
          void *data = rec->shadow;
          if (anim != 0) {
            NuHGobjEvalAnim2((NUHGOBJ_EVAL *)model, (ANI3_HEADER *)anim, t, 0,
                             0, (numtx_s *)c1044);
          } else {
            NuHGobjEval((NUHGOBJ_EVAL *)model, 0, 0, (numtx_s *)c1044);
          }
          if (data != 0) {
            shadow = NuHGobjEvalDwaBlend(count, (i16 *)list, (DwaAnim *)data,
                                         ent->t);
          } else {
            shadow = 0;
          }
          EnableShadowMapRendering(0);
          FUN_0063e330(&mtx[12], 1.0f, g_unk009ccefc, 0);
          if (model->c168 > 1) {
            SetUnk029f400c(q->f41, 1);
          }
          if ((obj->f88 & 0x80) != 0) {
            NuMtxMul((numtx_s *)mtx, (numtx_s *)mtx, (numtx_s *)obj->mtx);
          }
          NuHGobjRndrMtxDwa((Unk73ab20Hier *)model, (numtx_s *)mtx, count,
                            (i16 *)list, (numtx_s *)c1044, (void **)shadow,
                            rec->f5c & 8);
          ResetShadowMapRendering();
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004f53f0
void FUN_004f53f0(void) {
  GCutsceneSetCallback_ad7590(
      (void (*)(i32, GCutscene *, f32, void *))Unk_004f5150);
  GCutsceneSetCallback_ad759c((void (*)(void *))Unk4f5000);
  GCutsceneSetCallback_ad75a8(
      (void (*)(void *))CutScene_CreateCharacterInstance);
  GCutsceneSetCallback_ad75a4((void (*)(void *))CutScene_ResetCharacters);
  GCutsceneSetCallback_ad7598(0);
  GCutsceneSetCallback_ad75b4(0);
}

// FUNCTION: LEGOBATMAN 0x004f5440
static void LoadPermData(u32 *p, i32 end) {
  char buf[0x80];
  if (g_unk00944150 != 0) {
    g_unk009cd0b8 = 1;
    *p = (*p + 3) & ~3;
    g_unk009ccf08 = FUN_006ce9a0("cut\\ident\\batident.cu2", (variptr_u *)p,
                                 (variptr_u *)&end, 0);
    if (g_unk009ccf08 == 0) {
      g_unk00944150 = 0;
    } else {
      g_unk009cd0b8 = 2;
      for (i32 i = 0; i < 4; i++) {
        BatIdentChar *c = &((BatIdentChar *)&g_unk00944158)[i];
        *p = (*p + 3) & ~3;
        NuStrCpy(buf, "chars\\");
        NuStrCat(buf, c->dir);
        NuStrCat(buf, "\\");
        NuStrCat(buf, c->file);
        NuStrCat(buf, ".ghg");
        c->result = NuGHGRead(buf, (variptr_u *)p, *(variptr_u *)&end);
      }
      g_unk009cd0b8 = 3;
      *p = (*p + 3) & ~3;
      void *scn = NuGScnRead((variptr_u *)p, *(variptr_u *)&end,
                             "levels\\ttbatident\\ttbatident\\ttbatident.gsc");
      g_unk009ccef8 = scn;
      NuGCutSceneFixUp(g_unk009ccf08, scn, 0, -1);
      g_unk009ccf0c =
          FUN_006ceef0(g_unk009ccf08, 0, 0, "ttbatident", (variptr_u *)p, 0, 0);
      if (g_unk009ccf0c == 0) {
        g_unk00944150 = 0;
      } else {
        g_unk009cd0b8 = 4;
        g_unk009ccefc =
            rtlLoadSet("levels\\ttbatident\\ttbatident\\ttbatident.rtl",
                       (variptr_u *)p, *(variptr_u *)&end);
        g_unk009ccf00 =
            edrtlBurnoutLoad("levels\\ttbatident\\ttbatident\\ttbatident.bur",
                             (variptr_u *)p, *(variptr_u *)&end);
        g_unk009cd078 = 775.0f;
        g_unk009cd07c = 790.0f;
        g_unk009cd098 = 0;
        g_unk009cd099 = 0;
        g_unk009cd080 = 800.0f;
        g_unk009cd0b8 = 5;
        g_unk009cd084 = 815.0f;
        g_unk009cd088 = 0.0f;
        g_unk009cd08c = 0.0f;
        g_unk009cd090 = 0.0f;
        g_unk009cd094 = 0.0f;
        g_unk009ccf68 = 30.0f;
        *(f32 *)((char *)g_unk009ccf0c + 0x98) = g_unk00a95fe4 * 30.0;
        *(u32 *)((char *)g_unk009ccf0c + 0x88) &= ~8u;
        g_unk009ccf64 = 0.0f;
        g_unk009ccf60 = 0.0f;
        g_unk009cd0a0 = -1;
        CutSceneCameraCTRL = 0;
      }
    }
  }
  if (g_unk00944150 == 0) {
    g_unk009cd0bc = 999.999f;
  }
}

// FUNCTION: LEGOBATMAN 0x004f6080
static int FUN_004f6080(SpecialMtx *mtx, SpecialSlot *out) {
  char name[0x40];
  memset(out, 0, sizeof(*out));
  if (g_unk009cd0c0 != 0) {
    Legal_GetName(name);
    if (NuSpecialFind((nugscn_s *)g_unk009cd0c0, (nuhspecial_s *)out, name,
                      1) != 0) {
      *mtx = *(SpecialMtx *)NuSpecialGetDrawMtx((nuhspecial_s *)out);
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6130
void FUN_004f6130() {
  if (g_unk009cd0c0 != 0) {
    NuGScnRemove((Unk007325c0Obj *)g_unk009cd0c0);
    g_unk009cd0c0 = 0;
  }
  if (g_unk009ccedc != 0) {
    NuGScnRemove((Unk007325c0Obj *)g_unk009ccedc);
    g_unk009ccedc = 0;
  }
  FUN_004f5d40();
}

struct Slot944158 {
  void *p;
  char pad[12];
};

extern void *g_unk009ccef8;

// FUNCTION: LEGOBATMAN 0x004f5d40
void FUN_004f5d40() {
  Slot944158 *s = ((Slot944158 *)&g_unk00944158);
  do {
    if (s->p != 0)
      NuHGobjDestroy(s->p);
    s++;
  } while ((i32)s < (i32)(((Slot944158 *)&g_unk00944158) + 4));
  if (g_unk009ccef8 != 0) {
    NuGScnRemove((Unk007325c0Obj *)g_unk009ccef8);
    g_unk009ccef8 = 0;
  }
}

extern f32 g_unk00944148;
extern f32 g_unk0094414c;
f32 g_unk0094419c = -1.0f;
f32 g_unk00944198 = 3.0f;
volatile i32 g_unk009cced8; // set by the loading thread
// GLOBAL: LEGOBATMAN 0x00944154
char *g_unk00944154 = "Ident_WB_Batman";
i32 g_unk009ccf04;
extern i32 g_unk00a28b4c;
extern i32 NOMUSIC;
extern f32 FRAMETIME;
f32 g_unk009cd0b4;
#include "../gameapi/gamepads_unk.h"
volatile i32 g_unk00944098 = 1;
extern void rtlFrameUpdate(f32 frame_time);
extern void FUN_006d1e40(i32 a, i32 b, f32 c);
extern i32 instNuGCutSceneIsFinished(void *cutscene);

// FUNCTION: LEGOBATMAN 0x004f5740
void Unk_004f5740(f32 a, f32 b) {
  f32 p;
  if (g_unk00944150 == 0) {
    return;
  }
  if (g_unk009cd0b8 == 5 && g_unk009cced8 != 0 &&
      a >= (p = g_unk00944148 + 5.0 + g_unk00944148 + g_unk0094414c) &&
      b >= (p = g_unk00944148 + 4.0 + g_unk00944148 + g_unk0094414c)) {
    Unk_006cf0c0((Unk6cf0c0 *)g_unk009ccf0c);
    instNuGCutSceneStart((instnugcutscene_s *)g_unk009ccf0c);
    g_unk009cd0b8 = 6;
    if (g_unk00944154 != 0) {
      g_unk009cd0a0 = music_man.GetTrackHandle(0x10, g_unk00944154);
    } else {
      g_unk009cd0a0 = -1;
    }
    if (g_unk00a28b4c == 0 && NOMUSIC == 0 && g_unk009cd0a0 != -1 &&
        music_man.SelectTrackByHandle(0x10, g_unk009cd0a0) != 0 &&
        music_man.PlayTrack(0x10, 0) == 1) {
      music_man.SetFader(1.0f, 0.0f);
      *(f32 *)((char *)g_unk009ccf0c + 0x98) = 0.0f;
      g_unk009ccf04 = 1;
    } else {
      g_unk009ccf04 = 0;
    }
  }
  if (g_unk009cd0b8 == 6) {
    rtlFrameUpdate(FRAMETIME);
    g_unk009ccf60 = g_unk009ccf60 + FRAMETIME;
    if (g_unk009ccf04 != 0 && music_man.GetStatus(0x10, 0) != 4 &&
        g_unk009ccf60 < 3.0f) {
      *(f32 *)((char *)g_unk009ccf0c + 0x98) = 0.0f;
    } else {
      g_unk009ccf04 = 0;
      *(f32 *)((char *)g_unk009ccf0c + 0x98) = g_unk009ccf68 * FRAMETIME;
    }
    if (g_unk009ccef8 != 0) {
      NuGScnUpdate((NUGSCN_s *)g_unk009ccef8, FRAMETIME * 60.0);
    }
    FUN_006d1e40(0, 0, 1.0f);
    if (instNuGCutSceneIsFinished(g_unk009ccf0c) != 0) {
      g_unk009cd0b8 = 7;
    } else if (g_unk009ccf60 >= g_unk00944198) {
      g_unk009cd0b4 = g_unk009cd0b4 + FRAMETIME;
      if ((GamePad[0].buttons_pressed & GAMEPAD_SKIP) != 0 ||
          (GamePad[1].buttons_pressed & GAMEPAD_SKIP) != 0) {
        FUN_006d1200((CutEndInst_s *)g_unk009ccf0c);
        g_unk009cd0b8 = 7;
        music_man.StopAll(0);
        if (g_unk00944098 == 0) {
          g_unk0094419c = 0.0f;
        }
      }
    }
  }
  if (g_unk009cd0b8 == 7) {
    g_unk009cd0bc = g_unk009cd0bc + FRAMETIME;
  }
  if (g_unk0094419c >= 0.0f) {
    g_unk0094419c = g_unk0094419c + FRAMETIME;
  }
}

struct Cam4f5ae0 {
  u32 m[16];
  f32 f40;
  f32 pad44, pad48;
  f32 f4c, f50;
};
struct numtx_s;
extern numtx_s g_unk00ad7490;
extern f32 g_unk00ad755c;
struct numtl_s;
extern numtl_s *g_unk00a97cf0;
extern f32 NuCameraFocalLenToFOV(f32 focal_length);
extern void FUN_0063e140(f32 v);
extern void NuGCutSceneSysRender(i32 a);
extern void FUN_0061ce10(void *p);

struct F90View {
  char pad[0x90];
  f32 f90;
};
struct F8View {
  char pad[8];
  f32 f8;
};
// FUNCTION: LEGOBATMAN 0x004f5ae0
void Unk_004f5ae0(void) {
  if (g_unk00944150 != 0 && g_unk009cd0b8 == 6 && CutSceneCameraCTRL != 0) {
    *(SpecialMtx *)(*(Unk4f4ea0Cam **)(nucamera_s **)&pNuCam) =
        (*(SpecialMtx *)&g_unk00ad7490);
    if (g_unk00ad755c > 0.0f) {
      ((Cam4f5ae0 *)((Unk4f4ea0Cam *)((nucamera_s *)pNuCam)))->f40 =
          NuCameraFocalLenToFOV(g_unk00ad755c);
      if (((Unk4f4ea0Game *)Game_)->f10 != 0) {
        ((Cam4f5ae0 *)((Unk4f4ea0Cam *)((nucamera_s *)pNuCam)))->f40 =
            ((Cam4f5ae0 *)((Unk4f4ea0Cam *)((nucamera_s *)pNuCam)))->f40 * 0.75;
      }
    } else {
      ((Cam4f5ae0 *)((Unk4f4ea0Cam *)((nucamera_s *)pNuCam)))->f40 = 0.75f;
    }
    FUN_004f4ea0();
    ((Cam4f5ae0 *)((nucamera_s *)pNuCam))->f4c = 0.01f;
    ((Cam4f5ae0 *)((nucamera_s *)pNuCam))->f50 = 2000.0f;
    NuCameraSet((nucamera_s *)((nucamera_s *)pNuCam));
    FUN_0063e140(1.0f);
    NuGCutSceneSysRender(0);
    if (g_unk009ccef8 != 0) {
      FUN_0063e140(1.0f);
      FUN_006f04f0((NUGSCN_s *)g_unk009ccef8);
    }
    f32 lim = 30.0;
    if (((F90View *)g_unk009ccf0c)->f90 < 30.0) {
      NuRndrRect2di(
          0, 0, 0x2800, 0xe00,
          (u32)((1.0 - (((F90View *)g_unk009ccf0c)->f90 - 1.0) / 29.0) * 128.0)
              << 24,
          (numtl_s *)((i32)g_unk00a97cf0));
    } else {
      f32 e = ((F8View *)g_unk009ccf08)->f8 - lim;
      if (((F90View *)g_unk009ccf0c)->f90 > e) {
        NuRndrRect2di(
            0, 0, 0x2800, 0xe00,
            (u32)(((((F90View *)g_unk009ccf0c)->f90 - e) / lim) * 128.0) << 24,
            (numtl_s *)((i32)g_unk00a97cf0));
      } else {
        FUN_0061ce10(&g_unk009ccf08);
      }
    }
  }
}

extern variptr_u permbuffer_base;
union variptr_u;
extern variptr_u superbuffer_end;
extern void *g_unk009cd0c8;
i32 g_unk009cd0c4;
f32 g_unk009cd0d8 = g_unk0094413c + g_unk00944140;

// FUNCTION: LEGOBATMAN 0x004f5e40
void Unk_004f5e40(void) {
  char path[0x80];
  char name[0x40];
  u32 cur;
  i32 end;
  if (g_unk009cd0c0 == 0 && g_unk009cd0c4 == 0) {
    end = (*(i32 *)&superbuffer_end);
    cur = end - 0x400000;
    if (g_unk00944150 != 0) {
      cur = end - (end - (*(i32 *)&permbuffer_base)) / 2;
    }
    Text_Language = NuLanguageGet();
    Legal_GetName(name);
    NuStrCpy(path, "stuff\\legal\\");
    NuStrCat(path, "PC");
    NuStrCat(path, "\\");
    NuStrCat(path, name);
    NuStrFixExt(path, path, "gsc", 0x80);
    cur = (cur + 3) & ~3u;
    g_unk009cd0c0 = NuGScnRead((variptr_u *)&cur, *(variptr_u *)&end, path);
    NuStrCpy(path, "stuff\\legal\\");
    NuStrCat(path, "PC");
    NuStrCat(path, "\\");
    NuStrCat(path, g_unk00944058);
    NuStrCat(path, ".gsc");
    cur = (cur + 3) & ~3u;
    g_unk009cd0c8 = NuGScnRead((variptr_u *)&cur, *(variptr_u *)&end, path);
    cur = (cur + 3) & ~3u;
    g_unk009ccedc =
        NuGScnRead((variptr_u *)&cur, *(variptr_u *)&end, g_unk0094409c);
    if (g_unk009ccedc != 0) {
      FindSpecialSlots();
    } else {
      g_unk009cd0d8 = 999.999f;
    }
    g_unk009cd0c4 = 1;
    LoadPermData(&cur, end);
  }
}

// FUNCTION: LEGOBATMAN 0x004f6180
static int FindSpecialMtx_004f6180(SpecialSlot *out, SpecialMtx *mtx) {
  memset(out, 0, sizeof(*out));
  if (g_unk009cd0c8 != 0 &&
      NuSpecialFind((nugscn_s *)g_unk009cd0c8, (nuhspecial_s *)out,
                    g_unk00944078, 1) != 0) {
    *mtx = *(SpecialMtx *)NuSpecialGetDrawMtx((nuhspecial_s *)out);
    return 1;
  }
  return 0;
}

struct nugscn_s;
union variptr_u;
extern variptr_u permbuffer_ptr;
union variptr_u;
extern variptr_u permbuffer_end;

typedef union variptr_u VARIPTR;
union PartVariPtr;
struct BTSys_s;
struct AISYS_s;

struct numtl_s;
i32 rtlInitDynamic(VARIPTR *buffer, VARIPTR end, i32 max_lights);
void DebrisSetup(VARIPTR *buffer, VARIPTR buffer_end, char *texture_name,
                 i32 chunk_count, i32 key_count, i32 effect_count);
void Unk_SetGlobal_00560ba0(i32 v);
void Unk_SetGlobal_0055fe60(i32 v);
void edgraSetup(VARIPTR *buffer, VARIPTR *end, i32 clumps,
                i32 individual_clumps, i32 units_per_clump);
extern "C" void NuLgtSetArcMat(i32 mat, f32 a, f32 b, f32 c, f32 d);
void FUN_006e6fc0();
void InitParts(i32 count, PartVariPtr *buffer, PartVariPtr end);
void FUN_00562be0(void);
int NuFileExists(char *name);
struct APIDEBRISSYS_s;
void FUN_005d8480(u32 *cursor, void *tex, char *path);
void FUN_005ff920(char *name, VARIPTR *buffer, void **tex);
void FUN_00649e40(void *a, u32 *cursor, i32 *c);
void InitGrappleMtls(variptr_u *buffer, variptr_u *buffer_end);
void CharShadows_InitMaterial(variptr_u *buffer, variptr_u buffer_end);
void CreateUsefulMaterials(void);
void edgraClumpsReset(void);
void EdResetPages(void);
void NuTexAnimProgSysInit(void);
i32 NuTexAnimProgReadCFG(char *path, VARIPTR *buffer, VARIPTR end);
void InitTexAnimScripts(char *dir, char *file, variptr_u *buffer,
                        variptr_u end);
void LoadThingsScene();
void FloorTarget_Init(char *name, f32 period, char *name2, f32 period2,
                      f32 cycle);
void FUN_00620950(char *path, void *buf, void *buf_end);
void BackDrop_Init(char *path, VARIPTR *buffer, VARIPTR *end);
void edpartSetParticlePage(i32 page);
struct NUGSCN;
void PlayerItemTypeSys_LoadGlobal(char *file, nugscn_s *scene,
                                  variptr_u *buffer, variptr_u *buffer_end);
void AIScriptLoadAll(char *path, VARIPTR *buf, VARIPTR *buf_end, AISYS_s *sys);
void BoltSys_Init(char *path, BTSys_s *system, void *buf, void *buf_end);

// GLOBAL: LEGOBATMAN 0x0095dee4
extern f32 debris_thinning_level;
// GLOBAL: LEGOBATMAN 0x00abe184
extern i32 Grass_Available;
struct UnkMtl4f6230;
// GLOBAL: LEGOBATMAN 0x009cd0cc
numtl_s *g_unk009cd0cc;
// GLOBAL: LEGOBATMAN 0x009665e4
extern i32 g_unk009665e4;
// GLOBAL: LEGOBATMAN 0x009665e8
extern i32 g_unk009665e8;
// GLOBAL: LEGOBATMAN 0x0093a4d0
char *g_unk0093a4d0[400] = {
    "SABRE_RED",      "SABER_GREEN",    "SABER_BLUE",     "SABER_PURPLE",
    "COIN_BLUE",      "R2D2THRUSTER",   "SPLASH",         "BIGSPLASH",
    "MUDSPLASH",      "HEART",          "HEART_BIG",      "MINI_01",
    "MINI_02",        "MINI_03",        "TER_SPARK",      "SPEEDERDUST",
    "EXPLO_05",       "EXPLO_06",       "EXPLO_07",       "EXPLO_11",
    "TAG_BLUE",       "TAG_GREEN",      "BlueTrail",      "PurpleTrail",
    "LavaDie",        "ComboRed",       "ComboGreen",     "ComboBlue",
    "ComboPurple",    "SABER_RED1",     "SABER_GREEN1",   "SABER_BLUE1",
    "SABER_PURPLE1",  "PHOTON",         "EXPLO_ORAN_1AV", "PHOTON_EXPLO_S",
    "EXPLO_ORAN_1B",  "EXPLO_ORAN_1D",  "EXPLO_ORAN_2A",  "EXPLO_ORAN_2B",
    "EXPLO_ORAN_2C",  "BUILD_IT1",      "BUILD_IT2",      "BUILD_IT3",
    "BUILD_IT4",      "BUILD_IT5",      "BUILD_IT6",      "BUILD_IT7",
    "DRAG_POP_1",     "DRAG_POP_2",     "DRAG_POP_4",     "LEVER_SPARK",
    "ZAPPER_1",       "CHAR_SMOKE1",    "CHAR_SMOKE2",    "TIE_HIT1",
    "BUMP_01",        "EXPLO_06",       "EXPLO_06b",      "FORCE_BLUE",
    "FORCE_RED",      "EXPLO_02",       "RAIN",           "CHAR_GHOST",
    "DEATH_1",        "DEATH_2",        "DISH_1",         "DISH_2",
    "PUNCH_1",        "PUNCH_2",        "BLACKSLEEP1",    "BLACKSLEEP2",
    "BLACKSLEEP3",    "FREEZE_1",       "Freeze_2",       "Freeze_3",
    "Grow_1",         "Grow_2",         "Grow_3",         "EXPLO_ICE_1A",
    "EXPLO_ICE_1B",   "SONAR_1",        "TORCH_1",        "TORCH_2",
    "TORCH_3",        "DIG1",           "DIG2",           "MECH1",
    "MECH2",          "JOKER_PAN1",     "ROBIN_TARG",     "SNOW",
    "VEHICLE_DUST",   "VEHICLE_MUD",    "VEHICLE_WATER",  "CHAR_DUST",
    "CHAR_MUD",       "CHAR_WATER",     "PISTOL_F",       "EXPLO_ORAN_1C",
    "DIG_IN",         "CHROME1",        "CHROME2",        "MAGN0_1",
    "MAGN0_2",        "ATTRACTO_1",     "ATTRACTO_2",     "ATTRACTO_3",
    "FREEZE",         "EXPLO_ORAN_1A",  "EXPLO_ORAN_3A",  "EXPLO_ORAN_4A",
    "EXPLO_ORAN_3C",  "TRANS_1A",       "TRANS_1B",       "MIND1",
    "FLARE",          "VEHICLE_G1",     "VEHICLE_G2",     "VEHICLE_G3",
    "EXPLO_ORAN_1AV", "EXPLO_ORAN_1BV", "EXPLO_ORAN_1CV", "EXPLO_ORAN_1C",
    "BATCARJET",      "BATFLAME",       "BATICE",         "DRAG_DUST",
    "DRAG_SPARK",     "MOB_SMOKE",      "MOB_SPARK",      "LOVE",
    "GOOP",           "GOOPSTEP",       "DAMAGE_SMOKE",   "DAMAGE_FLAME",
    "TRANS_IMP"};
struct APIDEBRISSYS_s;
// GLOBAL: LEGOBATMAN 0x00ab057c
extern APIDEBRISSYS_s *perm_debrissys;
// GLOBAL: LEGOBATMAN 0x009622f8
i32 g_unk009622f8 = -1;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
void FUN_00415ef0(u8 *part);
extern i32 g_unk00961c0c;
struct TorpBolt;
void Unk_004fd9b0(TorpBolt *bolt);
void Torpedo_UpdateBolt(TorpBolt *bolt);
void FUN_004fdc00(TorpBolt *bolt);
void Torpedo_InitRicochet(TorpBolt *bolt, NUVEC *position);
f32 Torpedo_Scale(TorpBolt *bolt);
extern i32 g_unk00961c10;
extern i32 g_unk00961c14;
extern i32 FireBoltCreatureMinikit;
extern i32 FireBoltCreatureDefault;
extern i32 FireBoltCreatureLarge;
void FUN_00415c20(char *part);
extern i32 FireBoltCreatureSmall;
extern i32 g_unk00961c34;
extern i32 g_unk00961c38;
extern i32 g_unk00961c3c;
extern i32 g_unk00961c40;
extern i32 g_unk00961c44;
extern i32 g_unk00961c48;
extern i32 g_unk00961c4c;
extern i32 g_unk00961c54;
extern i32 g_unk00961c58;
extern i32 g_unk00961c50;
struct Unk004fdce0Bolt;
void FUN_00502c60(Unk004fdce0Bolt *bolt);
struct GameObject_s;
struct MoveBolt;
u16 FUN_004cb3a0(GameObject_s *object, nuvec_s *direction, MoveBolt *bolt);
i32 FUN_00415c60(char *object, i32 kind);
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00961c04
int g_unk00935c04_Default = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00961c08
int g_unk00935c04_Default_961c08 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00961c1c
int g_unk00935c04_Default_961c1c = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00961c28
int g_unk00935c04_Default_961c28 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00961c30
int g_unk00935c04_Default_961c30 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00935c28
BTFixUp_s g_unk00935c04_List_935c28[23] = {
    {"red", (i32 *)&g_unk00935c04_Default},
    {"bazooka",
     (i32 *)&g_unk00935c04_Default_961c08,
     {0, 0, (void (*)(bolt_s *))FUN_00415ef0}},
    {"photontorpedo_s",
     (i32 *)&g_unk00961c0c,
     {(void (*)(bolt_s *))Unk_004fd9b0, (void (*)(bolt_s *))Torpedo_UpdateBolt,
      (void (*)(bolt_s *))FUN_004fdc00,
      (void (*)(bolt_s *))Torpedo_InitRicochet,
      (void (*)(bolt_s *))Torpedo_Scale}},
    {"photontorpedo",
     (i32 *)&g_unk00961c10,
     {(void (*)(bolt_s *))Unk_004fd9b0, (void (*)(bolt_s *))Torpedo_UpdateBolt,
      (void (*)(bolt_s *))FUN_004fdc00,
      (void (*)(bolt_s *))Torpedo_InitRicochet,
      (void (*)(bolt_s *))Torpedo_Scale}},
    {"boulder", (i32 *)&g_unk00961c14},
    {"minikitred", (i32 *)&FireBoltCreatureMinikit},
    {"spaceship", (i32 *)&g_unk00935c04_Default_961c1c},
    {"bullet", (i32 *)&FireBoltCreatureDefault},
    {"villaintracer", (i32 *)&FireBoltCreatureLarge},
    {"rocket",
     (i32 *)&g_unk00935c04_Default_961c28,
     {0, 0, (void (*)(bolt_s *))FUN_00415c20}},
    {"herotracer", (i32 *)&FireBoltCreatureSmall},
    {"freeze", (i32 *)&g_unk00935c04_Default_961c30},
    {"torpedo_turret",
     (i32 *)&g_unk00961c34,
     {(void (*)(bolt_s *))Unk_004fd9b0, (void (*)(bolt_s *))Torpedo_UpdateBolt,
      (void (*)(bolt_s *))FUN_004fdc00,
      (void (*)(bolt_s *))Torpedo_InitRicochet,
      (void (*)(bolt_s *))Torpedo_Scale}},
    {"batmantorpedo",
     (i32 *)&g_unk00961c38,
     {(void (*)(bolt_s *))Unk_004fd9b0, (void (*)(bolt_s *))Torpedo_UpdateBolt,
      (void (*)(bolt_s *))FUN_004fdc00,
      (void (*)(bolt_s *))Torpedo_InitRicochet,
      (void (*)(bolt_s *))Torpedo_Scale}},
    {"robintorpedo",
     (i32 *)&g_unk00961c3c,
     {(void (*)(bolt_s *))Unk_004fd9b0, (void (*)(bolt_s *))Torpedo_UpdateBolt,
      (void (*)(bolt_s *))FUN_004fdc00,
      (void (*)(bolt_s *))Torpedo_InitRicochet,
      (void (*)(bolt_s *))Torpedo_Scale}},
    {"penguintorpedo",
     (i32 *)&g_unk00961c40,
     {(void (*)(bolt_s *))Unk_004fd9b0, (void (*)(bolt_s *))Torpedo_UpdateBolt,
      (void (*)(bolt_s *))FUN_004fdc00,
      (void (*)(bolt_s *))Torpedo_InitRicochet,
      (void (*)(bolt_s *))Torpedo_Scale}},
    {"scarecrowtorp",
     (i32 *)&g_unk00961c44,
     {(void (*)(bolt_s *))Unk_004fd9b0, (void (*)(bolt_s *))Torpedo_UpdateBolt,
      (void (*)(bolt_s *))FUN_004fdc00,
      (void (*)(bolt_s *))Torpedo_InitRicochet,
      (void (*)(bolt_s *))Torpedo_Scale}},
    {"flight_turret", (i32 *)&g_unk00961c48},
    {"evil_turret", (i32 *)&g_unk00961c4c},
    {"policeboss_torp",
     (i32 *)&g_unk00961c54,
     {(void (*)(bolt_s *))Unk_004fd9b0, (void (*)(bolt_s *))Torpedo_UpdateBolt,
      (void (*)(bolt_s *))FUN_004fdc00,
      (void (*)(bolt_s *))Torpedo_InitRicochet,
      (void (*)(bolt_s *))Torpedo_Scale}},
    {"policeboss_fast",
     (i32 *)&g_unk00961c58,
     {(void (*)(bolt_s *))Unk_004fd9b0, (void (*)(bolt_s *))Torpedo_UpdateBolt,
      (void (*)(bolt_s *))FUN_004fdc00,
      (void (*)(bolt_s *))Torpedo_InitRicochet,
      (void (*)(bolt_s *))Torpedo_Scale}},
    {"FBLaserbolt",
     (i32 *)&g_unk00961c50,
     {0, 0, (void (*)(bolt_s *))FUN_00502c60}},
    {0}};
// GLOBAL: LEGOBATMAN 0x00935c04
BTSys_s g_unk00935c04 = {
    0,
    (BTFixUp_s *)&g_unk00935c04_List_935c28,
    0,
    (void (*)(BoltObj_s *, NUVEC *, i32))AlertSurroundingCreatures,
    0,
    0,
    (i32(*)(BoltObj_s *, NUVEC *, BoltTypeKw_s *))FUN_004cb3a0,
    0,
    (i32(*)(BoltObj_s *, i32))FUN_00415c60};

// FUNCTION: LEGOBATMAN 0x004f61f0
static __declspec(noinline) void Unk_004f61f0() {
  if (g_unk009cd0c8 != 0) {
    NuGScnRemove((Unk007325c0Obj *)g_unk009cd0c8);
    g_unk009cd0c8 = 0;
  }
}

// Keeps Unk_004f61f0 alive and static until its caller is in this file.
void Unk_InlineUser_004f61f0() { Unk_004f61f0(); }

// FUNCTION: LEGOBATMAN 0x004f6220
void Unk_004f6220(void) {}

// GLOBAL: LEGOBATMAN 0x009f79c0
extern NUMTL *DebMat[20];

// FUNCTION: LEGOBATMAN 0x004f6230
void LoadPerm1(void) {
  char path[0x100];
  u8 shadow_random[0x800];
  i32 i;

  rtlInitDynamic(&permbuffer_ptr, *(VARIPTR *)(i32 *)&superbuffer_end, 0x40);
  *(u32 *)&permbuffer_ptr = (*(u32 *)&permbuffer_ptr + 3) & ~3u;
  DebrisSetup(&permbuffer_ptr, permbuffer_end, "stuff\\particle", 0x100, 0x100,
              0xc0);
  Unk_SetGlobal_00560ba0(0);
  debris_thinning_level = 1.0f;
  Unk_SetGlobal_0055fe60((i32)(NUVEC *)&global_camera.mtx.m30);
  if (Grass_Available != 0)
    edgraSetup(&permbuffer_ptr, *(VARIPTR **)&permbuffer_end, 0x80, 0x10, 0x20);
  g_unk009cd0cc = NuMtlCreateEx(1, 10);
  g_unk009cd0cc->diffuse_b = 1.0f;
  g_unk009cd0cc->diffuse_g = 1.0f;
  g_unk009cd0cc->diffuse_r = 1.0f;
  g_unk009cd0cc->attribs.word =
      (g_unk009cd0cc->attribs.word & ~0x1000u) | 0x2000u;
  g_unk009cd0cc->attribs.word =
      (g_unk009cd0cc->attribs.word & ~0x8000u) | 0x4000u;
  g_unk009cd0cc->attribs.word = (g_unk009cd0cc->attribs.word & ~0x20u) | 0x10u;
  g_unk009cd0cc->opacity = 0.999f;
  g_unk009cd0cc->attribs.word = (g_unk009cd0cc->attribs.word & ~0xdu) | 2u;
  g_unk009cd0cc->attribs.word =
      (g_unk009cd0cc->attribs.word & ~0x200u) | 0x100u;
  g_unk009cd0cc->attribs.word =
      (g_unk009cd0cc->attribs.word & ~0x800u) | 0x400u;
  g_unk009cd0cc->tex_id = DebMat[5]->tex_id;
  g_unk009cd0cc->attribs.word2 = (g_unk009cd0cc->attribs.word2 & ~2u) | 1u;
  NuMtlUpdate(g_unk009cd0cc);
  NuLgtSetArcMat((i32)g_unk009cd0cc, 0.0f, 0.50390625f, 0.25f, 0.5625f);
  FUN_006e6fc0();
  ((void (*)(i32, variptr_u *, variptr_u *))InitParts)(0x40, &permbuffer_ptr,
                                                       &permbuffer_end);
  FUN_00562be0();
  NuStrCpy(path, "stuff\\general.ptl");
  if (NuFileExists(path) != 0)
    g_unk009665e4 = edppLoadPage(path, 0, NULL);
  NuStrCpy(path, "stuff\\char.ptl");
  if (NuFileExists(path) != 0)
    g_unk009665e8 = edppLoadPage(path, 5, NULL);
  (*(i32 *)&perm_debrissys) = (i32)InitGameDebris(
      &permbuffer_ptr, &permbuffer_end, 0x190, 0x89, g_unk0093a4d0, 0);
  FUN_005d8480((u32 *)&permbuffer_ptr, *(void **)&permbuffer_end,
               "stuff\\streak.pnt");
  *(u32 *)&permbuffer_ptr = (*(u32 *)&permbuffer_ptr + 3) & ~3u;
  FUN_005ff920("rope", &permbuffer_ptr, (void **)&permbuffer_end);
  InitRipples(&g_unk009c5b24, &permbuffer_ptr, &permbuffer_end, 0x40);
  FUN_00649e40("stuff\\streak.pnt", (u32 *)&permbuffer_ptr,
               (i32 *)&permbuffer_end);
  InitGrappleMtls(&permbuffer_ptr, &permbuffer_end);
  CharShadows_InitMaterial(&permbuffer_ptr, permbuffer_end);
  for (i = 0; i < 0x800; i++)
    shadow_random[i] = (u8)(qrand() >> 8);
  FUN_006ed4e0(shadow_random);
  CreateUsefulMaterials();
  edgraClumpsReset();
  EdResetPages();
  NuTexAnimProgSysInit();
  if (NuTexAnimProgReadCFG("stuff\\ats\\ats.txt", &permbuffer_ptr,
                           permbuffer_end) != 0)
    InitTexAnimScripts("stuff\\ats", "ats.txt", &permbuffer_ptr,
                       permbuffer_end);
  LoadThingsScene();
  FloorTarget_Init("target", 5.0f, NULL, 0.0f, 0.5f);
  FUN_00620950("chars\\defined_locators.txt", &permbuffer_ptr, &permbuffer_end);
  if (g_9c5a04 != 0)
    BackDrop_Init("stuff\\starfield.gsc", &permbuffer_ptr, &permbuffer_end);
  NuMtlSetCurrentRenderPlane(15);
  edpartSetParticlePage(g_unk009665e4);
  NuStrCpy(path, "stuff\\general.par");
  if (NuFileExists(path) != 0)
    g_unk009622f8 = edpartLoadPage(path, 0, (NUGSCN_s *)things_scene);
  NuMtlSetCurrentRenderPlane(0);
  PlayerItemTypeSys_LoadGlobal("Chars\\PlayerItemTypes.txt", things_scene,
                               &permbuffer_ptr, &permbuffer_end);
  AIScriptLoadAll("scripts", &permbuffer_ptr, &permbuffer_end, NULL);
  BoltSys_Init("Stuff\\BoltTypes.txt", &g_unk00935c04, &permbuffer_ptr,
               &permbuffer_end);
}

extern nugscn_s *g_unk00a958b4;
char *g_unk00940f38 = "mem_card";

// GLOBAL: LEGOBATMAN 0x00938378
extern LEVELOBJECT g_unk00938378[750];

// FUNCTION: LEGOBATMAN 0x004f67d0
void LoadPermLoadSaveIconScene(void) {
  if (g_9c5a04 != 0) {
    g_unk00938378[0].name = g_unk00940f38;
    g_unk00a958b4 =
        NuGScnRead(&permbuffer_ptr, permbuffer_end, "stuff\\pc_bits.gsc");
  } else {
    g_unk00a958b4 =
        NuGScnRead(&permbuffer_ptr, permbuffer_end, "stuff\\save_icon.gsc");
  }
}

// FUNCTION: LEGOBATMAN 0x004f6840
int Ret6_004f6840() { return 6; }

// FUNCTION: LEGOBATMAN 0x004f6850
int Ret6_004f6850() { return 6; }

f32 g_unk00944148 = 0.3f;
extern f32 g_unk0094414c;

struct numtl_s;
extern numtl_s *g_unk00a97ce8;

// FUNCTION: LEGOBATMAN 0x004f6860
void FUN_004f6860(i32 unused, i32 unused2, f32 v) {
  u32 c = ((u32)(i32)(v * 100.0) << 24) | 0xffffff;
  NuRndrRect2di(0, 0, 0x2800, 0xe20, c, (numtl_s *)((i32)g_unk00a97ce8));
}

void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end);

// FUNCTION: LEGOBATMAN 0x004f68d0
void Unk_004f68d0(variptr_u *buf, variptr_u *buf_end) {
  if (Text_Language == 0) {
    Text_LoadFont("stuff\\text\\batman_font_j", buf, buf_end);
  } else {
    Text_LoadFont("stuff\\text\\batman_font", buf, buf_end);
  }
}

// FUNCTION: LEGOBATMAN 0x004f6920
void Unk_004f6920(variptr_u *buf, variptr_u *buf_end) {
  if (Text_Language == 0) {
    Text_LoadFont("stuff\\text\\batman_font_j", buf, buf_end);
  } else {
    Text_LoadFont("stuff\\text\\batman_font", buf, buf_end);
  }
}

// FUNCTION: LEGOBATMAN 0x004f6970
f32 FUN_004f6970(f32 t, f32 a) {
  if (t > 0.0f) {
    f32 total = g_unk00944148 + (g_unk00944148 + a) + g_unk0094414c;
    if (total > t) {
      if (t < g_unk00944148)
        return t / g_unk00944148;
      f32 u = g_unk00944148 + a;
      if (u > t)
        return 1.0f;
      f32 v = u + g_unk00944148;
      if (v > t)
        return 1.0f - (t - u) / (v - u);
    }
  }
  return 0.0f;
}

struct Unk4f6a50 {
  int f0, f4, f8;
  char b0[0x22c];
  char pad238[8];
  int f240, f244, f248, f24c, f250;
  char f254;
  char pad255[3];
  char b258[0x22c];
  int f484;
  Unk4f6a50 *FUN_004f6a50();
};
// FUNCTION: LEGOBATMAN 0x004f6a50
Unk4f6a50 *Unk4f6a50::FUN_004f6a50() {
  f240 = 0;
  f244 = 0;
  f24c = 0;
  f250 = 0;
  f4 = 0;
  f8 = 0;
  f254 = 0;
  memset(b258, 0, 0x22c);
  f0 = 0;
  f484 = 0;
  memset(b0, 0, 0x22c);
  return this;
}

struct Unk4f6ad0 {
  int f0, f4, f8;
  char b0[0x22c];
  int f238, f23c, f240, f244, f248, f24c, f250;
  char f254;
  char pad255[3];
  char b258[0x22c];
  int f484;
  void FUN_004f6ad0(int *cursor, int unused, int size);
};
// FUNCTION: LEGOBATMAN 0x004f6ad0
void Unk4f6ad0::FUN_004f6ad0(int *cursor, int unused, int size) {
  *cursor = (*cursor + 0xf) & ~0xf;
  f238 = *cursor;
  *cursor += size;
  f23c = *cursor;
  int *a = &f238;
  f240 = (int)a;
  f244 = (int)&f23c;
  f24c = 0;
  f250 = f23c - *a;
  f4 = 0;
  f8 = 0;
  f254 = 0;
  f248 = 0;
  memset(b258, 0, 0x22c);
  f0 = 0;
  f484 = 0;
  memset(b0, 0, 0x22c);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004f6be0
static f32 NuVecMagSqrInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x004f6c10
static f32 NuVecMagInline(f32 *v);

struct NuVec {
  f32 x, y, z;
  f32 LengthSquared() const;
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x004f6c50
f32 NuVec::LengthSquared() const { return x * x + y * y + z * z; }

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004f4340
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004f4400
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004f4420
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// The Mac names end in A: windows.h maps GetClassName to GetClassNameA.

struct WORLDINFO_s;
union variptr_u;

i32 GetMenuID();

// Raw view of WORLD->area (0x130) and its flags byte (0x7c).
struct LFO_AREADATA {
  u8 pad[0x7c];
  u8 flags; // 0x7c, 0x40 = lights flicker
};
struct LFO_WORLD {
  u8 pad[0x130];
  LFO_AREADATA *area; // 0x130
};

extern WORLDINFO_s *WORLD; // 0x00960894

// FUNCTION: LEGOBATMAN 0x004f6b80
InteractiveDisplay::InteractiveDisplay() {
  f220 = 1.0f;
  NuStrCpy(level_name, "");
  memset(transition_name, 0, sizeof(transition_name));
  f234 = 0.0f;
  reverse_direction = 0;
}

// FUNCTION: LEGOBATMAN 0x004f6c80
void InteractiveDisplay::ActivateLevel(WORLDINFO_s *world) {}

// FUNCTION: LEGOBATMAN 0x004f6c90
i32 InteractiveDisplay::GetDoesLevelLoadRender() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6ca0
const char *InteractiveDisplay::GetClassNameA() const {
  return "InteractiveDisplay";
}

// FUNCTION: LEGOBATMAN 0x004f6cb0
i32 InteractiveDisplay::GetUsesStrobePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f6cc0
i32 InteractiveDisplay::GetUsesWhiteNoise() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6cd0
i32 InteractiveDisplay::GetUsesInterlacePattern() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6ce0
i32 InteractiveDisplay::GetUsesOverlayTexture() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6cf0
i32 InteractiveDisplay::RenderWhenPaused() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6d00
i32 InteractiveDisplay::IsCameraTarget() const {
  if (IsInteractiveMode() || IsCameraTransitioning())
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6d30
i32 InteractiveDisplay::IsInteractiveMode() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6d40
i32 InteractiveDisplay::Unk004f6d40() const { return i228; }

// FUNCTION: LEGOBATMAN 0x004f6d50
f32 InteractiveDisplay::GetDisplayAspectRatio() const {
  return ((const VuVec *)v1d0)->LengthSq() != 0.0f
             ? ((const VuVec *)v1c0)->Length() / ((const VuVec *)v1d0)->Length()
             : 1.0f;
}

// FUNCTION: LEGOBATMAN 0x004f6e60
void InteractiveDisplay::LoadSettings(char *name) {}

// FUNCTION: LEGOBATMAN 0x004f6e70
f32 InteractiveDisplay::GetTextScaleMultiplier() const { return 4.5f; }

// FUNCTION: LEGOBATMAN 0x004f6e80
i32 InteractiveDisplay::IsCameraTransitioning() const {
  if (transition < 1.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6ea0
i32 InteractiveDisplay::ShouldUpdate() const {
  if (i228 && !NuStrICmp((char *)WORLD, level_name))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f6ee0
WorldMapBase::WorldMapBase() {
  f8b4 = 0.0f;
  episode_id = -1;
  active = 0;
}

// FUNCTION: LEGOBATMAN 0x004f6f70
const char *WorldMapBase::GetClassNameA() const { return "WorldMapBase"; }

// FUNCTION: LEGOBATMAN 0x004f6f80
i32 WorldMapBase::GetUsesInterlacePattern() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f6f90
i32 WorldMapBase::IsInteractiveMode() const { return mode == 1; }

// FUNCTION: LEGOBATMAN 0x004f6fa0
char *WorldMapBase::GetPointerSpecialName(WORLDINFO_s *world,
                                          i32 pointer) const {
  return "";
}

// FUNCTION: LEGOBATMAN 0x004f6fb0
f32 WorldMapBase::Unk004f6fb0() const { return info.pointer_radius; }

// FUNCTION: LEGOBATMAN 0x004f6fc0
f32 WorldMapBase::GetPointerRadiusWithMaxScale() const {
  return info.pointer_radius;
}

// FUNCTION: LEGOBATMAN 0x004f6fd0
f32 WorldMapBase::GetPointerRadiusWithScale() const {
  return info.pointer_radius;
}

// FUNCTION: LEGOBATMAN 0x004f6fe0
WorldMap::WorldMap() {}

// FUNCTION: LEGOBATMAN 0x004f7000
char *InteractiveDisplay::Unk004f7000() { return level_name; }

// FUNCTION: LEGOBATMAN 0x004f7010
i32 Unk004f7010() { return 0; }

// FUNCTION: LEGOBATMAN 0x004f7020
i32 WorldMap::GetDoesLevelLoadRender() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f7030
const char *WorldMap::GetClassNameA() const { return "WorldMap"; }

// FUNCTION: LEGOBATMAN 0x004f7040
i32 WorldMap::GetUsesInterlacePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7050
i32 WorldMap::GetUsesOverlayTexture() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7060
i32 WorldMap::GetUsesWhiteNoise() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7070
i32 WorldMapBase::Unk004f7070() const { return mode == 2; }

// FUNCTION: LEGOBATMAN 0x004f7080
i32 WorldMap::IsCameraTransitioning() const {
  if (transition < 1.0f && i990 == 0)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f70b0
i32 WorldMap::IsCameraTarget() const {
  if (IsInteractiveMode() || IsCameraTransitioning() || mode == 2)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f70f0
f32 WorldMap::GetPointerRadiusWithMaxScale() const {
  return info.pointer_radius * 1.5f;
}

// FUNCTION: LEGOBATMAN 0x004f7110
f32 WorldMap::GetPointerRadiusWithScale() const {
  return pointer_scale * info.pointer_radius;
}

// FUNCTION: LEGOBATMAN 0x004f7130
f32 WorldMap::GetTextScaleMultiplier() const {
  return NuStrIStr((char *)level_name, "batcave_f") ? 2.75f : 4.5f;
}

struct Unk00acb71c {
  u8 pad00[0x54];
  f32 f54; // 0x54
};

struct CutStopInfo_unk;
// GLOBAL: LEGOBATMAN 0x00acb71c
extern CutStopInfo_unk *g_unk00acb71c;

// FUNCTION: LEGOBATMAN 0x004f7170
i32 Unk004f7170() {
  if (((Unk00acb71c *)g_unk00acb71c) &&
      ((Unk00acb71c *)g_unk00acb71c)->f54 > 0.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f71a0
i32 WorldMap::IsVisible() const {
  if (((Unk00acb71c *)g_unk00acb71c) &&
      ((Unk00acb71c *)g_unk00acb71c)->f54 > 0.0f)
    return 0;
  if (InteractiveDisplay::IsVisible() &&
      (IsInteractiveMode() || mode == 2 || IsCameraTransitioning()))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7210
ShopComputer::ShopComputer() : InteractiveDisplay() {}

// FUNCTION: LEGOBATMAN 0x004f72e0
i32 ShopComputer::IsVillainMode() const { return villain_mode; }

// FUNCTION: LEGOBATMAN 0x004f72f0
i32 ShopComputer::IsInteractiveMode() const {
  if (GetMenuID() == 13 && GetMinPlayerDistance() < 3.0f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7330
const char *ShopComputer::GetClassNameA() const { return "ShopComputer"; }

// FUNCTION: LEGOBATMAN 0x004f7340
i32 ShopComputer::GetUsesWhiteNoise() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7350
i32 ShopComputer::GetUsesInterlacePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7360
i32 ShopComputer::GetUsesOverlayTexture() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7370
i32 ShopComputer::RenderWhenPaused() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7380
i32 ShopComputer::IsCameraTransitioning() const { return 0; }

// FUNCTION: LEGOBATMAN 0x004f7390
SecurityCamera::SecurityCamera() {}

// FUNCTION: LEGOBATMAN 0x004f73f0
const char *SecurityCamera::GetClassNameA() const { return "SecurityCamera"; }

// FUNCTION: LEGOBATMAN 0x004f7400
i32 SecurityCamera::GetUsesInterlacePattern() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7410
i32 SecurityCamera::GetUsesOverlayTexture() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7420
i32 SecurityCamera::GetUsesWhiteNoise() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7430
i32 SecurityCamera::IsCameraTarget() const { return m_focusCameraType == kind; }

// FUNCTION: LEGOBATMAN 0x004f7450
i32 SecurityCamera::RenderWhenPaused() const { return 1; }

// FUNCTION: LEGOBATMAN 0x004f7460
LightFlickerOverlay::LightFlickerOverlay() {}

// FUNCTION: LEGOBATMAN 0x004f74c0
const char *LightFlickerOverlay::GetClassNameA() const {
  return "LightFlickerOverlay";
}

// FUNCTION: LEGOBATMAN 0x004f74d0
i32 LightFlickerOverlay::Unk004f74d0() const {
  if (WORLD != 0 && ((LFO_WORLD *)WORLD)->area != 0 &&
      (((LFO_WORLD *)WORLD)->area->flags & 0x40))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7500
i32 LightFlickerOverlay::ShouldUpdate() const {
  if (WORLD != 0 && ((LFO_WORLD *)WORLD)->area != 0 &&
      (((LFO_WORLD *)WORLD)->area->flags & 0x40))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004f7530
i32 LightFlickerOverlay::IsVisible() const {
  if (WORLD != 0 && ((LFO_WORLD *)WORLD)->area != 0 &&
      (((LFO_WORLD *)WORLD)->area->flags & 0x40))
    return 1;
  return 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_004f6ca0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_004f6ca0(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
  v[49] = NuVecMagSqrInline(v);
}

inline void *operator new(size_t, void *p) { return p; }
#define PERMPTR (*(u32 *)&permbuffer_ptr)
#define PERMALIGN (PERMPTR = (PERMPTR + 15) & ~15u)

// FUNCTION: LEGOBATMAN 0x004f7560
void LoadPerm2(void) {
  WorldMap *maps[6];
  ShopComputer *shops[2];
  SecurityCamera *cams[2];
  LightFlickerOverlay *flicker;
  i32 i;
  InteractiveDisplayManager::InitializePerm(&permbuffer_ptr, &permbuffer_end);
  for (i = 0; i < 6; i++) {
    PERMALIGN;
    maps[i] = new ((void *)PERMPTR) WorldMap();
    PERMPTR += sizeof(WorldMap);
  }
  maps[0]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_hero1.txt",
      &permbuffer_ptr, &permbuffer_end);
  maps[1]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_hero2.txt",
      &permbuffer_ptr, &permbuffer_end);
  maps[2]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_hero3.txt",
      &permbuffer_ptr, &permbuffer_end);
  maps[3]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_villain1.txt",
      &permbuffer_ptr, &permbuffer_end);
  maps[4]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_villain2.txt",
      &permbuffer_ptr, &permbuffer_end);
  maps[5]->InitializePerm(
      "stuff\\interactivedisplay\\worldmap\\worldmap_villain3.txt",
      &permbuffer_ptr, &permbuffer_end);
  for (i = 0; i < 6; i++)
    InteractiveDisplayManager::AddDisplay(maps[i]);
  for (i = 0; i < 2; i++) {
    PERMALIGN;
    shops[i] = new ((void *)PERMPTR) ShopComputer();
    PERMPTR += sizeof(ShopComputer);
  }
  shops[0]->InitializePerm(
      "stuff\\interactivedisplay\\shopcomputer\\shopcomputer_hero.txt",
      &permbuffer_ptr, &permbuffer_end);
  shops[1]->InitializePerm(
      "stuff\\interactivedisplay\\shopcomputer\\shopcomputer_villain.txt",
      &permbuffer_ptr, &permbuffer_end);
  for (i = 0; i < 2; i++)
    InteractiveDisplayManager::AddDisplay(shops[i]);
  for (i = 0; i < 2; i++) {
    PERMALIGN;
    cams[i] = new ((void *)PERMPTR) SecurityCamera();
    PERMPTR += sizeof(SecurityCamera);
  }
  cams[0]->InitializePerm(SecurityCamera::Hologram, &permbuffer_ptr,
                          &permbuffer_end);
  cams[1]->InitializePerm(SecurityCamera::Projector, &permbuffer_ptr,
                          &permbuffer_end);
  for (i = 0; i < 2; i++)
    InteractiveDisplayManager::AddDisplay(cams[i]);
  PERMALIGN;
  flicker = new ((void *)PERMPTR) LightFlickerOverlay();
  PERMPTR += sizeof(LightFlickerOverlay);
  flicker->InitializePerm("", &permbuffer_ptr, &permbuffer_end);
  InteractiveDisplayManager::AddDisplay(flicker);
}

typedef union variptr_u VARIPTR;
struct nufpcomjmp_s;
struct SPECIALMOVEFIXUP_s;
struct Unk640420View;

struct UnkCollection4f7920 {
  u8 pad00[0x16];
  u8 flags;
  u8 pad17;
};

struct UnkLevelMusic4f7920 {
  u8 pad00[0x130];
  i32 track1_alt, track1;
  i32 track2_alt, track2;
  i32 track20_alt, track20;
  u8 pad148[0x150 - 0x148];
};

void ExtraCharacterFixUpAfterConfig(void);
void CharFlagsUpdate_00433600();
void AnimInclude_Init(char *filename, VARIPTR *mem, VARIPTR *mem2);
void Unk_LoadActionIndex(char *filename, char **arena);
void CharConfig_ConfigureAll(i32 count, nufpcomjmp_s *commands);
void SetPlayerIDs(i32 id0, i32 id1);
void Collection_Init(void *a, void *b, Unk640420View *c, u16 count, f32 f);
void FUN_006404a0(char *name, void *list, UnkCollection4f7920 *collection,
                  i32 flags0, i32 flags1, i32 a, i32 b, i32 count,
                  variptr_u *buffer, variptr_u *buffer_end, i32 c, f32 scale,
                  i32 (*check)(i32));
i32 Collection_CheckDrivingVehicleFn(i32 id);
i32 Collection_CheckFloatingVehicleFn(i32 id);
i32 Collection_CheckFlyingVehicleFn(i32 id);
void Areas_ConfigurePlayersAndResidents(variptr_u *buffer);
void SpecialMoves_Configure(char *filename, variptr_u *buffer,
                            variptr_u *buffer_end, SPECIALMOVEFIXUP_s *fixup);
void initHose();

void CC_variant(NUFPAR *parser);
void CC_security_guard(NUFPAR *parser);
void CC_security_access(NUFPAR *parser);
// GLOBAL: LEGOBATMAN 0x00936288
nufpcomjmp_s g_unk00936288[5] = {
    {"variant", (void (*)(NUFPAR *))CC_variant},
    {"security_type", (void (*)(NUFPAR *))CC_security_guard},
    {"security_guard", (void (*)(NUFPAR *))CC_security_guard},
    {"security_access", (void (*)(NUFPAR *))CC_security_access}};
// GLOBAL: LEGOBATMAN 0x00936570
char g_unk00936570[8] = {-1, -1, 0, 0, -1, -1, -1, -1};
struct COLLECTION_s;
struct COLLECTION_s;
// GLOBAL: LEGOBATMAN 0x009c58b8
extern COLLECTION_s g_unk009c58b8;
// GLOBAL: LEGOBATMAN 0x009c58d4
UnkCollection4f7920 g_unk009c58d4;
struct COLLECTION_s;
struct COLLECTION_s;
struct COLLECTION_s;
// GLOBAL: LEGOBATMAN 0x009cd804
i32 g_unk009cd804[2];
// GLOBAL: LEGOBATMAN 0x0096067c
extern i32 PlayerID[2];
// GLOBAL: LEGOBATMAN 0x00963fc4
extern i32 g_unk00963fc4;
// GLOBAL: LEGOBATMAN 0x00a94750
extern i32 g_unk00a94750;
// GLOBAL: LEGOBATMAN 0x0096595c
extern f32 g_unk0096595c;
// GLOBAL: LEGOBATMAN 0x00acd808
SPECIALMOVEFIXUP_s *g_unk00acd808;
// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA_s *LDataList;
// GLOBAL: LEGOBATMAN 0x00aca8a4
extern i32 LEVELCOUNT;

#define LEVELMUSIC(i) (((UnkLevelMusic4f7920 *)LDataList)[i])

// FUNCTION: LEGOBATMAN 0x004f7920
void Unk_004f7920() {
  LoadPerm2();
  AnimInclude_Init("chars\\animincludes.txt", &permbuffer_ptr, &permbuffer_end);
  ((void (*)(char *, variptr_u *, variptr_u *))Unk_LoadActionIndex)(
      "chars\\animindexes.txt", &permbuffer_ptr, &permbuffer_end);
  CharConfig_ConfigureAll(1, g_unk00936288);
  SetPlayerIDs(PlayerID[0], PlayerID[1]);
  ExtraCharacterFixUpAfterConfig();
  g_unk00a94750 = g_unk00963fc4 == 0;
  APILoadCharacterModels((APICHARACTERMODELLIST_s *)g_unk00936570, 1,
                         &permbuffer_ptr, permbuffer_end, 1, 0, 0, 1);
  g_unk0096595c = 0.8f;
  Collection_Init("All", NULL, (Unk640420View *)g_unk00ad0bd8.f_0, 0xf,
                  g_unk0096595c);
  FUN_006404a0("Characters", g_unk009cd804,
               (UnkCollection4f7920 *)&g_unk009c58b8, 0, 0x4002000, 0, 0, 0xc,
               &permbuffer_ptr, &permbuffer_end, 0, g_unk0096595c, NULL);
  FUN_006404a0("Vehicles", NULL, &g_unk009c58d4, 0x2000, 0x4000000, 0, 0, 7,
               &permbuffer_ptr, &permbuffer_end, 0, g_unk0096595c, NULL);
  FUN_006404a0("Minikits", NULL,
               (UnkCollection4f7920 *)&(*(COLLECTION_s *)&g_unk009c591c),
               0x4000000, 0, 0, 0, 0xc, &permbuffer_ptr, &permbuffer_end, 0,
               g_unk0096595c, NULL);
  FUN_006404a0("Shop", NULL, &(*(UnkCollection4f7920 *)&g_unk009c58ec), 0, 0, 0,
               1, 0xa, &permbuffer_ptr, &permbuffer_end, 0, g_unk0096595c,
               NULL);
  FUN_006404a0("DrivingVehicles", NULL,
               (UnkCollection4f7920 *)&(*(COLLECTION_s *)&g_unk009c58a0),
               0x2000, 0x4000000, 0, 0, 4, &permbuffer_ptr, &permbuffer_end, 0,
               g_unk0096595c, Collection_CheckDrivingVehicleFn);
  FUN_006404a0("FloatingVehicles", NULL,
               (UnkCollection4f7920 *)&(*(COLLECTION_s *)&g_unk009c5934),
               0x2000, 0x4000000, 0, 0, 5, &permbuffer_ptr, &permbuffer_end, 0,
               g_unk0096595c, Collection_CheckFloatingVehicleFn);
  FUN_006404a0("FlyingVehicles", NULL,
               (UnkCollection4f7920 *)&(*(COLLECTION_s *)&g_unk009c5904),
               0x2000, 0x4000000, 0, 0, 5, &permbuffer_ptr, &permbuffer_end, 0,
               g_unk0096595c, Collection_CheckFlyingVehicleFn);
  g_unk009c58d4.flags |= 1;
  (*(UnkCollection4f7920 *)&(*(COLLECTION_s *)&g_unk009c591c)).flags |= 1;
  (*(UnkCollection4f7920 *)&(*(COLLECTION_s *)&g_unk009c58a0)).flags |= 1;
  (*(UnkCollection4f7920 *)&(*(COLLECTION_s *)&g_unk009c5934)).flags |= 1;
  (*(UnkCollection4f7920 *)&(*(COLLECTION_s *)&g_unk009c5904)).flags |= 1;
  ((void (*)(variptr_u *, variptr_u *))Areas_ConfigurePlayersAndResidents)(
      &permbuffer_ptr, &permbuffer_end);
  SpecialMoves_Configure("chars\\specialmoves.txt", &permbuffer_ptr,
                         &permbuffer_end, g_unk00acd808);
  CharFlagsUpdate_00433600();
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (LDataList[i].flags & 0x400) {
      LEVELMUSIC(i).track1 = music_man.GetTrackHandle(1, "Level_Complete");
      LEVELMUSIC(i).track1_alt = LEVELMUSIC(i).track1;
      LEVELMUSIC(i).track2 = music_man.GetTrackHandle(2, "Level_Complete");
      LEVELMUSIC(i).track2_alt = LEVELMUSIC(i).track2;
      LEVELMUSIC(i).track20 = music_man.GetTrackHandle(0x20, "Level_Complete");
      LEVELMUSIC(i).track20_alt = LEVELMUSIC(i).track20;
    }
  }
  initHose();
}

class FadeBase;
class FadeSystem {
public:
  void Init();
  i32 AddFade(FadeBase *fade);
};
class Customiser {
public:
  static void Configure(char *file, VARIPTR *buffer, VARIPTR *buffer_end, i32 a,
                        i32 b, i32 c, i32 d, i32 e, i32 (*find)(char *));
};
struct vufnt_s;
struct PC_CONTROL_ITEM;
struct PC_CONTROL_CONFIG {
  struct vufnt_s *font;
  void (*draw_background)(f32, f32, f32);
  PC_CONTROL_ITEM **rows;
  void (*play_sound)(i32);
  const char *blocked_keys;
};
typedef struct nusound_filename_info_s nusound_filename_info_s;
struct SFX_FILE_INFO;
struct TEXTENTRY;
struct LEVELOBJECT;
struct LEVELSPLINE;
typedef struct CHARACTERDATA_s CHARACTERDATA;
struct AREAX;
struct EpisodeRec;
struct APICHARDATA;
struct GIZAIMESSAGESYS;

void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end);
void Text_InitStringTable(i32 count, variptr_u *buf, variptr_u *buf_end);
void Text_InitTable(TEXTENTRY *entry, i32 first, i32 last);
void Text_LoadStrings(variptr_u *buf, variptr_u *buf_end);
void Text_InitDefaultStrings(void);
void NuStringFilterLoad(char *path, VARIPTR *buf, VARIPTR buf_end);
nusound_filename_info_s *ConfigureMusic(char *file, VARIPTR *bufferStart,
                                        VARIPTR *bufferEnd);
void InitSfx(VARIPTR *cursor, VARIPTR end, const char *file);
void FUN_005a5470(i32 a, i32 b);
void FUN_004a77c0(u32 *p);
void LevelObjects_InitForGame(LEVELOBJECT *tab, VARIPTR *buf, VARIPTR *buf_end,
                              i32 max, i32 name_table_size);
void LevelSplines_InitForGame(LEVELSPLINE *splines);
void GameThingManager_Create(void);
void RegisterLswGizmoTypes(variptr_u *buffer, variptr_u *buffer_end);
void GameAnimSys_AllocateLevelProgressData(variptr_u *buf, variptr_u *buf_end,
                                           i32 capacity, i32 level_count);
void FUN_00481af0(void);
void RegisterSplineTypes_Batman(void);
void FUN_00477ec0(void);
void SetProceduralAnimationFn(void *function);
CHARACTERDATA *ConfigureCharacterList(char *file, VARIPTR *buffer_start,
                                      VARIPTR *buffer_end, i32 maximum,
                                      i32 *count_out, i32 game_stride,
                                      void **game_out);
void CharScenes_Init(VARIPTR *buf, VARIPTR *buf_end);
void IconScenes_Init(char *path, VARIPTR *buf, VARIPTR *buf_end);
void MiniKits_Init(VARIPTR *buffer, VARIPTR *end);
void CharacterBitsAlloc(u32 *cursor);
void CheatSys_Init(CHEATENTRY_s *list);
LEVELDATA_s *Levels_ConfigureList(char *path, VARIPTR *buffer,
                                  VARIPTR *buffer_end, i32 max_count,
                                  i32 *count_out, void (*fixup)(LEVELDATA_s *));
void FixUpLevels(void);
AREAX *Areas_ConfigureList(char *path, variptr_u *buffer, variptr_u *buffer_end,
                           i32 max_count, i32 *count_out);
void FUN_004ab9d0();
EpisodeRec *Episodes_ConfigureList(char *path, VARIPTR *buffer,
                                   VARIPTR *buffer_end, i32 max_count,
                                   i32 *count_out);
i32 LevelObject_FindIndexFromName(char *name);
void InitGameAfterConfig();
void CutScenes_ConfigureList(char *filename, VARIPTR *buffer, VARIPTR end);
void CutScenePlayer_Configure(char *file, VARIPTR *buffer, VARIPTR *end,
                              i16 *a4, i16 *a5, i16 *a6, i16 *a7, i16 *a8,
                              i16 *a9, i16 *a10);
void APICharacterSysInit(VARIPTR *cursor, VARIPTR end, i32 character_count,
                         i32 model_capacity, i32 model_id_capacity,
                         i32 animation_capacity, APICHARDATA *characters,
                         void *lights);
void SetActionInfo(ACTIONINFO_s *action_info,
                   EXTRAACTIONDATA_s *extra_action_data);
void CharPivot_Init(char *file, VARIPTR *buf);
void LoadVersionName(char *file);
void Game_Configure(char *file, variptr_u *buf, variptr_u buf_end,
                    i32 max_supercounters);
void CopyTables_005f9580(u8 **cursor);
void Unk_00674c30(void);
void Unk_004db8e0(void);
void PcControlRegister(PC_CONTROL_CONFIG *config, VARIPTR *buffer,
                       VARIPTR *end);
extern "C" i32 PcInput_SetValue_0051dfd0(i32 value);
void PcInput_SetValue_0051ff70(i32 v);
void FUN_004f6860(i32 unused, i32 unused2, f32 v);
i32 PcInputCommandAllowed(i32 port, i32 command);
void FUN_00408830(i32 v);
void FUN_004ab800(LEVELDATA_s *level);
extern "C" void FUN_0063e9b0(struct Unk63e9b0Owner *object);

// GLOBAL: LEGOBATMAN 0x009cd0d0
volatile i32 g_unk009cd0d0;
extern i16 tNULL;
extern i16 tUNKNOWN;
extern i16 g_unk009cd6cc;
extern i16 g_unk009cd6d0;
extern i16 g_unk009cd6d4;
extern i16 g_unk009cd6d8;
extern i16 g_unk009cd6dc;
extern i16 g_unk009cd6e0;
extern i16 g_unk009cd6f4;
extern i16 g_unk009cd708;
extern i16 g_unk009cd6f8;
extern i16 g_unk009cd718;
extern i16 g_unk009cd70c;
extern i16 g_unk009cd710;
extern i16 g_unk009cd714;
extern i16 g_unk009cd71c;
extern i16 g_unk009cd720;
extern i16 g_unk009cd724;
extern i16 g_unk009cd728;
extern i16 g_unk009cd730;
extern i16 g_unk009cd734;
extern i16 g_unk009cd738;
extern i16 g_unk009cd740;
extern i16 g_unk009cd744;
extern i16 g_unk009cd748;
extern i16 g_unk009cd74c;
extern i16 g_unk009cd750;
extern i16 g_unk009cd758;
extern i16 g_unk009cd760;
extern i16 g_unk009cd764;
extern i16 g_unk009cd768;
extern i16 g_unk009cd76c;
extern i16 g_unk009cd770;
extern i16 g_unk009cd780;
extern i16 g_unk009cd788;
extern i16 g_unk009cd790;
extern i16 g_unk009cd798;
extern i16 g_unk009cd7a4;
extern i16 g_unk009cd7a8;
extern i16 g_unk009cd7b8;
extern i16 g_unk009cd7bc;
extern i16 g_unk009cd7c0;
extern i16 g_unk009cd830;
extern i16 g_unk009cd834;
extern i16 g_unk009cd6ec;
extern "C" i16 g_unk009cd850;
extern "C" i16 g_unk009cd854;
extern "C" i16 g_unk009cd858;
extern i16 g_unk009cd85c;
extern i16 g_unk009cd868;
extern "C" i16 g_unk009cd86c;
extern i16 g_unk009cd870;
extern i16 g_unk009cd874;
extern i16 g_unk009cd880;
extern "C" i16 g_unk009cd884;
extern "C" i16 g_unk009cd894;
extern i16 g_unk009cd898;
extern i16 g_unk009cd8a8;
extern i16 tON;
extern i16 tOFF;
extern i16 tBACK;
extern i16 g_unk009cd8c4;
extern "C" i16 g_unk009cd8d0;
extern i16 g_unk009cd8d8;
extern i16 g_unk009cd8dc;
// GLOBAL: LEGOBATMAN 0x009cd8ec
i16 g_unk009cd8ec;
extern i16 g_unk009cd8f4;
extern "C" i16 g_unk009cd8f8;
extern i16 g_unk009cd904;
extern i16 g_unk009cd910;
extern "C" i16 g_unk009cd928;
extern i16 g_unk009cd92c;
extern "C" i16 g_unk009cd938;
extern i16 g_unk009cd940;
extern i16 g_unk009cd944;
extern i16 g_unk009cd954;
extern i16 g_unk009cd958;
extern i16 g_unk009cd9d4;
extern i16 g_unk009cd6f0;
extern i16 g_unk009cd94c;
extern i16 g_unk009cda5c;
extern i16 g_unk009cda60;
extern i16 g_unk009cda64;
extern i16 g_unk009cda68;
extern i16 g_unk009cda88;
extern "C" i16 g_unk009cda8c;
extern "C" i16 g_unk009cda90;
extern i16 g_unk009cda94;
extern "C" i16 g_unk009cda98;
extern i16 g_unk009cda9c;
extern i16 g_unk009cdaa0;
extern i16 g_unk009cdaa8;
extern i16 g_unk009cdaac;
extern i16 g_unk009cd700;
extern i16 g_unk009cd838;
extern i16 g_unk009cd83c;
extern i16 g_unk009cd840;
extern i16 g_unk009cd844;
extern i16 g_unk009cd848;
extern i16 g_unk009cd84c;
extern i16 g_unk009cd82c;
extern i16 g_unk009cd704;
extern i16 g_unk009cd908;
extern i16 g_unk009cd90c;
extern i16 g_unk009cdb54;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd6e4
short g_unk009443b8_Default_9cd6e4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd6e8
short g_unk009443b8_Default_9cd6e8;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd72c
short g_unk009443b8_Default_9cd72c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd73c
short g_unk009443b8_Default_9cd73c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd754
short g_unk009443b8_Default_9cd754;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd75c
short g_unk009443b8_Default_9cd75c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd77c
short g_unk009443b8_Default_9cd77c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd784
short g_unk009443b8_Default_9cd784;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd78c
short g_unk009443b8_Default_9cd78c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd794
short g_unk009443b8_Default_9cd794;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd7a0
short g_unk009443b8_Default_9cd7a0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd7ac
short g_unk009443b8_Default_9cd7ac;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd7b0
short g_unk009443b8_Default_9cd7b0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd7b4
short g_unk009443b8_Default_9cd7b4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd860
short g_unk009443b8_Default_9cd860;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd864
short g_unk009443b8_Default_9cd864;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd87c
short g_unk009443b8_Default_9cd87c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd888
short g_unk009443b8_Default_9cd888;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd88c
short g_unk009443b8_Default_9cd88c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd890
short g_unk009443b8_Default_9cd890;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd89c
short g_unk009443b8_Default_9cd89c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd8a0
short g_unk009443b8_Default_9cd8a0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd8a4
short g_unk009443b8_Default_9cd8a4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd8b4
short g_unk009443b8_Default_9cd8b4;
// GLOBAL: LEGOBATMAN 0x009cd8b8
extern i16 tACCEPT;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd8c8
extern short PcControlTextIds_Default_9cd8c8;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd8cc
extern short PcControlTextIds_Default_9cd8cc;
// Made-up name.
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd8d4
short g_unk009443b8_Default_9cd8d4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd8e0
short g_unk009443b8_Default_9cd8e0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd8e4
short g_unk009443b8_Default_9cd8e4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd8e8
short g_unk009443b8_Default_9cd8e8;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd8f0
short g_unk009443b8_Default_9cd8f0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd8fc
short g_unk009443b8_Default_9cd8fc;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd900
short g_unk009443b8_Default_9cd900;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd914
short g_unk009443b8_Default_9cd914;
// GLOBAL: LEGOBATMAN 0x009cd918
extern i16 tLEVEL;
// Made-up name.
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd91c
short g_unk009443b8_Default_9cd91c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd920
short g_unk009443b8_Default_9cd920;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd924
short g_unk009443b8_Default_9cd924;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd930
short g_unk009443b8_Default_9cd930;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd934
short g_unk009443b8_Default_9cd934;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd93c
short g_unk009443b8_Default_9cd93c;
// GLOBAL: LEGOBATMAN 0x009cd95c
extern i16 tAUDIOVOLUME;
// Made-up name.
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd960
short g_unk009443b8_Default_9cd960;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd964
short g_unk009443b8_Default_9cd964;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd968
short g_unk009443b8_Default_9cd968;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd96c
short g_unk009443b8_Default_9cd96c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd970
short g_unk009443b8_Default_9cd970;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd974
short g_unk009443b8_Default_9cd974;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd978
short g_unk009443b8_Default_9cd978;
// GLOBAL: LEGOBATMAN 0x009cd97c
extern i16 tMUSIC;
// Made-up name.
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd980
short g_unk009443b8_Default_9cd980;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd984
short g_unk009443b8_Default_9cd984;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd988
short g_unk009443b8_Default_9cd988;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd98c
short g_unk009443b8_Default_9cd98c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd990
short g_unk009443b8_Default_9cd990;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd994
short g_unk009443b8_Default_9cd994;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd99c
short g_unk009443b8_Default_9cd99c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9a0
short g_unk009443b8_Default_9cd9a0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9ac
short g_unk009443b8_Default_9cd9ac;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9b0
short g_unk009443b8_Default_9cd9b0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9b4
short g_unk009443b8_Default_9cd9b4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9b8
short g_unk009443b8_Default_9cd9b8;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9bc
short g_unk009443b8_Default_9cd9bc;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9c0
short g_unk009443b8_Default_9cd9c0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9c4
short g_unk009443b8_Default_9cd9c4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9c8
short g_unk009443b8_Default_9cd9c8;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9cc
short g_unk009443b8_Default_9cd9cc;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9d0
short g_unk009443b8_Default_9cd9d0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd950
short g_unk009443b8_Default_9cd950;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda84
short g_unk009443b8_Default_9cda84;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdaa4
short g_unk009443b8_Default_9cdaa4;
// GLOBAL: LEGOBATMAN 0x009cdab0
extern i16 tOPT_EXTRA;
// Made-up name.
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd6fc
short g_unk009443b8_Default_9cd6fc;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd774
short g_unk009443b8_Default_9cd774;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd778
short g_unk009443b8_Default_9cd778;
// GLOBAL: LEGOBATMAN 0x009cda14
extern i16 tCHEAT_ADAPTIVEDIFFICULTY;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9d8
extern i16 tCHEAT_EXTRATOGGLE;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9dc
extern i16 tCHEAT_DISGUISE;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda18
extern i16 tCHEAT_SILHOUETTES;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdae4
extern i16 tCHEAT_BEEPBEEP;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb3c
extern i16 tCHEAT_HIT_BUBBLES;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdaf0
extern i16 tCHEAT_POWERBRICKDETECTOR;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdae8
extern i16 tCHEAT_COINMAGNET;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb04
extern i16 tCHEAT_DISARMTROOPERS;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb28
extern i16 tCHEAT_CHARACTERSTUDS;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9e8
extern i16 tCHEAT_INVINCIBILITY;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9ec
extern i16 tCHEAT_X2;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9f4
extern i16 tCHEAT_X4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda00
extern i16 tCHEAT_X6;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda0c
extern i16 tCHEAT_X8;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda10
extern i16 tCHEAT_X10;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9f0
extern i16 tCHEAT_FASTBUILD;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9f8
extern i16 tCHEAT_REGENERATE;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd9fc
extern i16 tCHEAT_MINIKITDETECTOR;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb40
extern i16 tCHEAT_INSTANTCABLEZAP;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdad4
extern i16 tCHEAT_INFINITETORPEDOS;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb38
extern i16 tCHEAT_ICERINK;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb44
extern i16 tCHEAT_SUPERFREEZE;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb48
extern i16 tCHEAT_IMMUNETOFREEZE;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb4c
extern i16 tCHEAT_EXTRAHEARTS;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb50
extern i16 tCHEAT_ALWAYSSCOREMULTIPLY;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda38
extern i16 tCHEAT_BATARANGSX10;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda3c
extern i16 tCHEAT_BATARANGMAXDMG;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda20
extern i16 tCHEAT_DETONATORX6;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda24
extern i16 tCHEAT_GLIDESLAM;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda34
extern i16 tCHEAT_HEATAURA;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda1c
extern i16 tCHEAT_SONAR_360;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda2c
extern i16 tCHEAT_ATTRACTOSPEED;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda28
extern i16 tCHEAT_MAGNETMOVE;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda30
extern i16 tCHEAT_TECHNODECOY;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda40
extern i16 tCHEAT_FASTBATARANGS;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda44
extern i16 tCHEAT_SHARDDETECTOR;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb34
extern i16 tCHEAT_SONAR_DISABLE;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda48
extern i16 tCHEAT_SONAR_BATS;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda4c
extern i16 tCHEAT_FASTGRAPPLE;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda50
extern i16 tCHEAT_FLAMINGBATARANGS;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda54
extern i16 tCHEAT_FREEZINGBATARANGS;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cda58
extern i16 tCHEAT_ARMOURPLATING;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb58
extern short PcControlTextIds_Default_9cdb58;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb5c
extern short PcControlTextIds_Default_9cdb5c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb68
extern short PcControlTextIds_Default_9cdb68;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb60
extern short PcControlTextIds_Default_9cdb60;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb64
extern short PcControlTextIds_Default_9cdb64;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb98
extern short PcControlTextIds_Default_9cdb98;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb9c
extern short PcControlTextIds_Default_9cdb9c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdba0
extern short PcControlTextIds_Default_9cdba0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdba4
extern short PcControlTextIds_Default_9cdba4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdba8
extern short PcControlTextIds_Default_9cdba8;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbac
extern short PcControlTextIds_Default_9cdbac;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbb0
extern short PcControlTextIds_Default_9cdbb0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbb4
extern short PcControlTextIds_Default_9cdbb4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbc0
extern short PcControlTextIds_Default_9cdbc0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbb8
extern short PcControlTextIds_Default_9cdbb8;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbc4
extern short PcControlTextIds_Default_9cdbc4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbbc
extern short PcControlTextIds_Default_9cdbbc;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbc8
extern short PcControlTextIds_Default_9cdbc8;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbcc
extern short PcControlTextIds_Default_9cdbcc;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbd0
extern short PcControlTextIds_Default_9cdbd0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbd4
extern short PcControlTextIds_Default_9cdbd4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb6c
extern short PcControlTextIds_Default_9cdb6c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb70
extern short PcControlTextIds_Default_9cdb70;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb74
extern short PcControlTextIds_Default_9cdb74;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb78
extern short PcControlTextIds_Default_9cdb78;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb7c
extern short PcControlTextIds_Default_9cdb7c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb80
extern short PcControlTextIds_Default_9cdb80;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb84
extern short PcControlTextIds_Default_9cdb84;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb88
extern short PcControlTextIds_Default_9cdb88;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb8c
extern short PcControlTextIds_Default_9cdb8c;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb90
extern short PcControlTextIds_Default_9cdb90;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdb94
extern short PcControlTextIds_Default_9cdb94;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbe4
extern short PcControlTextIds_Default_9cdbe4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbdc
extern short PcControlTextIds_Default_9cdbdc;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbe0
extern short PcControlTextIds_Default_9cdbe0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbd8
extern short PcControlTextIds_Default_9cdbd8;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbe8
extern short PcControlTextIds_Default_9cdbe8;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbf0
extern short PcControlTextIds_Default_9cdbf0;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbec
extern short PcControlTextIds_Default_9cdbec;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbf4
extern short PcControlTextIds_Default_9cdbf4;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cdbf8
extern short PcControlTextIds_Default_9cdbf8;
// Made-up name.
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd998
short g_unk009443b8_Default_9cd998;
// GLOBAL: LEGOBATMAN 0x009443b8
TEXTENTRY g_unk009443b8[271] = {{(i16 *)&tNULL},
                                {(i16 *)&tUNKNOWN, 1},
                                {(i16 *)&g_unk009cd6cc, 2},
                                {(i16 *)&g_unk009cd6d0, 3},
                                {(i16 *)&g_unk009cd6d4, 4},
                                {(i16 *)&g_unk009cd6d8, 5},
                                {(i16 *)&g_unk009cd6dc, 6},
                                {(i16 *)&g_unk009cd6e0, 7},
                                {(i16 *)&g_unk009443b8_Default_9cd6e4, 8},
                                {(i16 *)&g_unk009443b8_Default_9cd6e8, 200},
                                {(i16 *)&g_unk009cd6f4, -1},
                                {(i16 *)&g_unk009cd708, -1},
                                {(i16 *)&g_unk009cd6f8, -1},
                                {(i16 *)&g_unk009cd718, -1},
                                {(i16 *)&g_unk009cd70c, -1},
                                {(i16 *)&g_unk009cd710, -1},
                                {(i16 *)&g_unk009cd714, -1},
                                {(i16 *)&g_unk009cd71c, -1},
                                {(i16 *)&g_unk009cd720, -1},
                                {(i16 *)&g_unk009cd724, -1},
                                {(i16 *)&g_unk009cd728, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd72c, -1},
                                {(i16 *)&g_unk009cd730, -1},
                                {(i16 *)&g_unk009cd734, -1},
                                {(i16 *)&g_unk009cd738, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd73c, -1},
                                {(i16 *)&g_unk009cd740, -1},
                                {(i16 *)&g_unk009cd744, -1},
                                {(i16 *)&g_unk009cd748, -1},
                                {(i16 *)&g_unk009cd74c, -1},
                                {(i16 *)&g_unk009cd750, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd754, -1},
                                {(i16 *)&g_unk009cd758, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd75c, -1},
                                {(i16 *)&g_unk009cd760, -1},
                                {(i16 *)&g_unk009cd764, -1},
                                {(i16 *)&g_unk009cd768, -1},
                                {(i16 *)&g_unk009cd76c, -1},
                                {(i16 *)&g_unk009cd770, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd77c, -1},
                                {(i16 *)&g_unk009cd780, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd784, -1},
                                {(i16 *)&g_unk009cd788, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd78c, -1},
                                {(i16 *)&g_unk009cd790, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd794, -1},
                                {(i16 *)&g_unk009cd798, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd7a0, -1},
                                {(i16 *)&g_unk009cd7a4, -1},
                                {(i16 *)&g_unk009cd7a8, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd7ac, 241},
                                {(i16 *)&g_unk009443b8_Default_9cd7b0, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd7b4, -1},
                                {(i16 *)&g_unk009cd7b8, -1},
                                {(i16 *)&g_unk009cd7bc, -1},
                                {(i16 *)&g_unk009cd7c0, -1},
                                {(i16 *)&g_unk009cd830, -1},
                                {(i16 *)&g_unk009cd834, -1},
                                {(i16 *)&g_unk009cd6ec, -1},
                                {(i16 *)&g_unk009cd850, -1},
                                {(i16 *)&g_unk009cd854, -1},
                                {(i16 *)&g_unk009cd858, -1},
                                {(i16 *)&g_unk009cd85c, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd860, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd864, -1},
                                {(i16 *)&g_unk009cd868, -1},
                                {(i16 *)&g_unk009cd86c, -1},
                                {(i16 *)&g_unk009cd870, -1},
                                {(i16 *)&g_unk009cd874, -1},
                                {(i16 *)&g_unk009cd878, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd87c, -1},
                                {(i16 *)&g_unk009cd880, -1},
                                {(i16 *)&g_unk009cd884, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd888, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd88c, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd890, -1},
                                {(i16 *)&g_unk009cd894, -1},
                                {(i16 *)&g_unk009cd898, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd89c, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd8a0, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd8a4, -1},
                                {(i16 *)&g_unk009cd8a8, -1},
                                {(i16 *)&tON, -1},
                                {(i16 *)&tOFF, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd8b4, -1},
                                {(i16 *)&tACCEPT, -1},
                                {(i16 *)&g_unk009cd8bc, -1},
                                {(i16 *)&tBACK, -1},
                                {(i16 *)&g_unk009cd8c4, -1},
                                {(i16 *)&PcControlTextIds_Default_9cd8c8, -1},
                                {(i16 *)&PcControlTextIds_Default_9cd8cc, -1},
                                {(i16 *)&g_unk009cd8d0, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd8d4, -1},
                                {(i16 *)&g_unk009cd8d8, -1},
                                {(i16 *)&g_unk009cd8dc, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd8e0, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd8e4, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd8e8, -1},
                                {(i16 *)&g_unk009cd8ec, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd8f0, -1},
                                {(i16 *)&g_unk009cd8f4, -1},
                                {(i16 *)&g_unk009cd8f8, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd8fc, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd900, -1},
                                {(i16 *)&g_unk009cd904, -1},
                                {(i16 *)&g_unk009cd910, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd914, -1},
                                {(i16 *)&tLEVEL, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd91c, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd920, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd924, -1},
                                {(i16 *)&g_unk009cd928, -1},
                                {(i16 *)&g_unk009cd92c, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd930, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd934, -1},
                                {(i16 *)&g_unk009cd938, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd93c, -1},
                                {(i16 *)&g_unk009cd940, -1},
                                {(i16 *)&g_unk009cd944, -1},
                                {(i16 *)&g_unk009cd948, -1},
                                {(i16 *)&g_unk009cd954, -1},
                                {(i16 *)&g_unk009cd958, -1},
                                {(i16 *)&tAUDIOVOLUME, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd960, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd964, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd968, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd96c, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd970, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd974, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd978, -1},
                                {(i16 *)&tMUSIC, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd980, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd984, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd988, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd98c, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd990, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd994, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd99c, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd9a0, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd9ac, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd9b0, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd9b4, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd9b8, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd9bc, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd9c0, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd9c4, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd9c8, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd9cc, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd9d0, -1},
                                {(i16 *)&g_unk009cd9d4, -1},
                                {(i16 *)&g_unk009cd6f0, -1},
                                {(i16 *)&g_unk009cd94c, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd950, -1},
                                {(i16 *)&g_unk009cda5c, 206},
                                {(i16 *)&g_unk009cda60, 207},
                                {(i16 *)&g_unk009cda64, 345},
                                {(i16 *)&g_unk009cda68, 346},
                                {(i16 *)&g_unk009443b8_Default_9cda84, 347},
                                {(i16 *)&g_unk009cda88, -1},
                                {(i16 *)&g_unk009cda8c, -1},
                                {(i16 *)&g_unk009cda90, -1},
                                {(i16 *)&g_unk009cda94, -1},
                                {(i16 *)&g_unk009cda98, -1},
                                {(i16 *)&g_unk009cda9c, -1},
                                {(i16 *)&g_unk009cdaa0, -1},
                                {(i16 *)&g_unk009443b8_Default_9cdaa4, -1},
                                {(i16 *)&g_unk009cdaa8, -1},
                                {(i16 *)&g_unk009cdaac, -1},
                                {(i16 *)&tOPT_EXTRA, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd6fc, -1},
                                {(i16 *)&g_unk009cd700, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd774, 368},
                                {(i16 *)&g_unk009443b8_Default_9cd778, -1},
                                {(i16 *)&g_unk009cd838, 372},
                                {(i16 *)&g_unk009cd83c, -1},
                                {(i16 *)&g_unk009cd840, -1},
                                {(i16 *)&g_unk009cd844, -1},
                                {(i16 *)&g_unk009cd848, -1},
                                {(i16 *)&g_unk009cd84c, -1},
                                {(i16 *)&g_unk009cd82c, 382},
                                {(i16 *)&g_unk009cd704, 383},
                                {(i16 *)&g_unk009cd908, 563},
                                {(i16 *)&g_unk009cd90c, 564},
                                {(i16 *)&tCHEAT_ADAPTIVEDIFFICULTY, 600},
                                {(i16 *)&tCHEAT_EXTRATOGGLE, -1},
                                {(i16 *)&tCHEAT_DISGUISE, -1},
                                {(i16 *)&tCHEAT_SILHOUETTES, -1},
                                {(i16 *)&tCHEAT_BEEPBEEP, -1},
                                {(i16 *)&tCHEAT_HIT_BUBBLES, -1},
                                {(i16 *)&tCHEAT_POWERBRICKDETECTOR, -1},
                                {(i16 *)&tCHEAT_COINMAGNET, -1},
                                {(i16 *)&tCHEAT_DISARMTROOPERS, -1},
                                {(i16 *)&tCHEAT_CHARACTERSTUDS, -1},
                                {(i16 *)&tCHEAT_INVINCIBILITY, -1},
                                {(i16 *)&tCHEAT_X2, -1},
                                {(i16 *)&tCHEAT_X4, -1},
                                {(i16 *)&tCHEAT_X6, -1},
                                {(i16 *)&tCHEAT_X8, -1},
                                {(i16 *)&tCHEAT_X10, -1},
                                {(i16 *)&tCHEAT_FASTBUILD, -1},
                                {(i16 *)&tCHEAT_REGENERATE, -1},
                                {(i16 *)&tCHEAT_MINIKITDETECTOR, -1},
                                {(i16 *)&tCHEAT_INSTANTCABLEZAP, -1},
                                {(i16 *)&tCHEAT_INFINITETORPEDOS, -1},
                                {(i16 *)&tCHEAT_ICERINK, -1},
                                {(i16 *)&tCHEAT_SUPERFREEZE, -1},
                                {(i16 *)&tCHEAT_IMMUNETOFREEZE, -1},
                                {(i16 *)&tCHEAT_EXTRAHEARTS, -1},
                                {(i16 *)&tCHEAT_ALWAYSSCOREMULTIPLY, -1},
                                {(i16 *)&tCHEAT_BATARANGSX10, 640},
                                {(i16 *)&tCHEAT_BATARANGMAXDMG, -1},
                                {(i16 *)&tCHEAT_DETONATORX6, -1},
                                {(i16 *)&tCHEAT_GLIDESLAM, -1},
                                {(i16 *)&tCHEAT_HEATAURA, -1},
                                {(i16 *)&tCHEAT_SONAR_360, -1},
                                {(i16 *)&tCHEAT_ATTRACTOSPEED, -1},
                                {(i16 *)&tCHEAT_MAGNETMOVE, -1},
                                {(i16 *)&tCHEAT_TECHNODECOY, -1},
                                {(i16 *)&tCHEAT_FASTBATARANGS, -1},
                                {(i16 *)&tCHEAT_SHARDDETECTOR, -1},
                                {(i16 *)&tCHEAT_SONAR_DISABLE, -1},
                                {(i16 *)&tCHEAT_SONAR_BATS, -1},
                                {(i16 *)&tCHEAT_FASTGRAPPLE, -1},
                                {(i16 *)&tCHEAT_FLAMINGBATARANGS, -1},
                                {(i16 *)&tCHEAT_FREEZINGBATARANGS, -1},
                                {(i16 *)&tCHEAT_ARMOURPLATING, -1},
                                {(i16 *)&g_unk009cdb54, 700},
                                {(i16 *)&tOPT_EXTRA, 920},
                                {(i16 *)&PcControlTextIds_Default_9cdb58, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb5c, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb68, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb60, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb64, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb98, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb9c, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdba0, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdba4, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdba8, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbac, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbb0, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbb4, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbc0, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbb8, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbc4, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbbc, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbc8, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbcc, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbd0, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbd4, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb6c, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb70, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb74, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb78, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb7c, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb80, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb84, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb88, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb8c, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb90, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdb94, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbe4, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbdc, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbe0, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbd8, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbe8, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbf0, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbec, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbf4, -1},
                                {(i16 *)&PcControlTextIds_Default_9cdbf8, -1},
                                {(i16 *)&g_unk009443b8_Default_9cd998, 990},
                                {0, -1}};
// GLOBAL: LEGOBATMAN 0x009cd0d4
volatile i32 g_unk009cd0d4;
// GLOBAL: LEGOBATMAN 0x009cd6c4
i16 tNULL;
// GLOBAL: LEGOBATMAN 0x009cd6cc
i16 g_unk009cd6cc;
// GLOBAL: LEGOBATMAN 0x009cd6d0
i16 g_unk009cd6d0;
// GLOBAL: LEGOBATMAN 0x009cd6d4
i16 g_unk009cd6d4;
// GLOBAL: LEGOBATMAN 0x009cd6d8
i16 g_unk009cd6d8;
// GLOBAL: LEGOBATMAN 0x009cd6dc
i16 g_unk009cd6dc;
// GLOBAL: LEGOBATMAN 0x009cd6e0
i16 g_unk009cd6e0;
// GLOBAL: LEGOBATMAN 0x009cd6ec
i16 g_unk009cd6ec;
// GLOBAL: LEGOBATMAN 0x009cd6f0
i16 g_unk009cd6f0;
// GLOBAL: LEGOBATMAN 0x009cd6f4
i16 g_unk009cd6f4;
// GLOBAL: LEGOBATMAN 0x009cd6f8
i16 g_unk009cd6f8;
// GLOBAL: LEGOBATMAN 0x009cd700
i16 g_unk009cd700;
// GLOBAL: LEGOBATMAN 0x009cd704
i16 g_unk009cd704;
// GLOBAL: LEGOBATMAN 0x009cd708
i16 g_unk009cd708;
// GLOBAL: LEGOBATMAN 0x009cd70c
i16 g_unk009cd70c;
// GLOBAL: LEGOBATMAN 0x009cd710
i16 g_unk009cd710;
// GLOBAL: LEGOBATMAN 0x009cd714
i16 g_unk009cd714;
// GLOBAL: LEGOBATMAN 0x009cd718
i16 g_unk009cd718;
// GLOBAL: LEGOBATMAN 0x009cd71c
i16 g_unk009cd71c;
// GLOBAL: LEGOBATMAN 0x009cd720
i16 g_unk009cd720;
// GLOBAL: LEGOBATMAN 0x009cd728
i16 g_unk009cd728;
// GLOBAL: LEGOBATMAN 0x009cd730
i16 g_unk009cd730;
// GLOBAL: LEGOBATMAN 0x009cd734
i16 g_unk009cd734;
// GLOBAL: LEGOBATMAN 0x009cd738
i16 g_unk009cd738;
// GLOBAL: LEGOBATMAN 0x009cd740
i16 g_unk009cd740;
// GLOBAL: LEGOBATMAN 0x009cd744
i16 g_unk009cd744;
// GLOBAL: LEGOBATMAN 0x009cd748
i16 g_unk009cd748;
// GLOBAL: LEGOBATMAN 0x009cd74c
i16 g_unk009cd74c;
// GLOBAL: LEGOBATMAN 0x009cd750
i16 g_unk009cd750;
// GLOBAL: LEGOBATMAN 0x009cd758
i16 g_unk009cd758;
// GLOBAL: LEGOBATMAN 0x009cd760
i16 g_unk009cd760;
// GLOBAL: LEGOBATMAN 0x009cd764
i16 g_unk009cd764;
// GLOBAL: LEGOBATMAN 0x009cd768
i16 g_unk009cd768;
// GLOBAL: LEGOBATMAN 0x009cd76c
i16 g_unk009cd76c;
// GLOBAL: LEGOBATMAN 0x009cd770
i16 g_unk009cd770;
// GLOBAL: LEGOBATMAN 0x009cd780
i16 g_unk009cd780;
// GLOBAL: LEGOBATMAN 0x009cd788
i16 g_unk009cd788;
// GLOBAL: LEGOBATMAN 0x009cd790
i16 g_unk009cd790;
// GLOBAL: LEGOBATMAN 0x009cd798
i16 g_unk009cd798;
// GLOBAL: LEGOBATMAN 0x009cd79c
i16 g_unk009cd79c;
// GLOBAL: LEGOBATMAN 0x009cd7a4
i16 g_unk009cd7a4;
// GLOBAL: LEGOBATMAN 0x009cd7a8
i16 g_unk009cd7a8;
// GLOBAL: LEGOBATMAN 0x009cd7b8
i16 g_unk009cd7b8;
// GLOBAL: LEGOBATMAN 0x009cd7bc
i16 g_unk009cd7bc;
// GLOBAL: LEGOBATMAN 0x009cd7c0
i16 g_unk009cd7c0;
// GLOBAL: LEGOBATMAN 0x009cd7e4
i16 g_unk009cd7e4;
// GLOBAL: LEGOBATMAN 0x009cd7ec
i16 g_unk009cd7ec;
// GLOBAL: LEGOBATMAN 0x009cd7f0
i16 g_unk009cd7f0;
// GLOBAL: LEGOBATMAN 0x009cd7fc
i16 g_unk009cd7fc;
// GLOBAL: LEGOBATMAN 0x009cd800
i16 g_unk009cd800;
// GLOBAL: LEGOBATMAN 0x009cd80c
i16 tMODE;
// GLOBAL: LEGOBATMAN 0x009cd824
i16 tPLAY;
// GLOBAL: LEGOBATMAN 0x009cd828
i16 g_unk009cd828;
// GLOBAL: LEGOBATMAN 0x009cd82c
i16 g_unk009cd82c;
// GLOBAL: LEGOBATMAN 0x00a958fc
extern nusound_filename_info_s *g_unk00a958fc;
// GLOBAL: LEGOBATMAN 0x009cb1ec
extern void *OldLevelHackData;
// GLOBAL: LEGOBATMAN 0x009cb1e4
extern void *LevelHackData;
// GLOBAL: LEGOBATMAN 0x009cb1e8
extern i32 LevelHackDataSize;
// GLOBAL: LEGOBATMAN 0x0095f8f0
class Fade;
extern Fade g_unk0095f8f0;
// GLOBAL: LEGOBATMAN 0x0095f8f8
class BlackWipe;
extern BlackWipe g_unk0095f8f8;
// GLOBAL: LEGOBATMAN 0x0095f900
class StillScreenWipe;
extern StillScreenWipe g_unk0095f900;
// GLOBAL: LEGOBATMAN 0x0095f908
class StillScreen;
extern StillScreen g_unk0095f908;
// GLOBAL: LEGOBATMAN 0x0095f910
class SpinWipe;
extern SpinWipe g_unk0095f910;
// GLOBAL: LEGOBATMAN 0x0095f918
class CrossFade;
extern CrossFade g_unk0095f918;
// GLOBAL: LEGOBATMAN 0x0095f920
class BlackCrossFade;
extern BlackCrossFade g_unk0095f920;
class FadeSystem;
class FadeSystem;
// GLOBAL: LEGOBATMAN 0x009cabec
class FadeSystem;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x00ad10a4
extern i32 g_unk00ad10a4;
// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
// GLOBAL: LEGOBATMAN 0x009381d8
LEVELSPLINE g_unk009381d8[26] = {{0, "start", 2, 0, -1, -1},
                                 {0, "start_cam", 2, 0, -1, -1},
                                 {0, "point_cam", 2, 2, -1, -1},
                                 {0, "finish_line", 2, 2, -1, -1},
                                 {0, "cam_start", 2, 2, -1, -1},
                                 {0, "split", 2, 2, -1, -1},
                                 {0, "map_cam", 2, 0, -1, -1},
                                 {0, "map_look", 2, 0, -1, -1},
                                 {0, "e1_entrance", 2, 2, -1, -1},
                                 {0, "e2_entrance", 2, 2, -1, -1},
                                 {0, "e3_entrance", 2, 2, -1, -1},
                                 {0, "e4_entrance", 2, 2, -1, -1},
                                 {0, "e5_entrance", 2, 2, -1, -1},
                                 {0, "e6_entrance", 2, 2, -1, -1},
                                 {0, "jabba_entrance1", 2, 2, -1, -1},
                                 {0, "custom_cam", 2, 2, -1, -1},
                                 {0, "Turn_Around_1", 2, 1024, -1, -1},
                                 {0, "Turn_Around_2", 2, 1024, -1, -1},
                                 {0, "custard", 4, 4, -1, -1},
                                 {0, "bonus_zone_1", 3, 0, -1, -1},
                                 {0, "bonus_zone_2", 3, 0, -1, -1},
                                 {0, "bonus_zone_3", 3, 0, -1, -1},
                                 {0, "bonus_zone_4", 3, 0, -1, -1},
                                 {0, "bonus_zone_5", 3, 0, -1, -1},
                                 {0, "mission_cam", 2, 2, -1, -1}};
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009cd0e0
Unk4f6ad0 g_unk00944054_Default;
// GLOBAL: LEGOBATMAN 0x00944054
Unk4f6ad0 *g_unk00944054 = (Unk4f6ad0 *)&g_unk00944054_Default;
// GLOBAL: LEGOBATMAN 0x00ab06e0
extern void (*g_unk00ab06e0)();
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;
struct GAMECHARACTERDATA_s;
extern i16 g_unk009363b4;
extern i16 g_unk009363b8;
extern i16 g_unk009363bc;
extern u16 g_unk009363c4;
extern i16 g_unk009363c0;
extern u16 g_unk009363cc;
extern i16 g_unk009363d4;
extern i16 g_unk009363e0;
extern u16 dat_009363e4;
extern u16 g_unk009363e8;
extern i16 g_unk009363f4;
extern u16 g_unk009363f8;
extern i16 g_unk009363fc;
extern i16 g_unk00936400;
extern i16 g_unk00936404;
extern i16 g_unk00936408;
extern i16 g_unk0093640c;
extern i16 g_unk00936410;
extern i16 g_unk00936414;
extern i16 g_unk00936418;
extern i16 g_unk0093641c;
extern i16 g_unk00936420;
extern u16 g_unk0093642c;
extern i16 g_unk00936434;
extern i16 g_unk00936438;
extern i16 g_unk0093643c;
extern u16 g_unk00936440;
extern i16 g_unk00936444;
extern i16 g_unk00936448;
extern u16 g_unk0093644c;
extern i16 g_unk00936454;
extern i16 g_unk00936458;
extern u16 g_unk00936460;
extern i16 id_BAT;
extern i16 g_unk0093646c;
extern i16 g_unk00936470;
extern u16 g_unk00936474;
extern u16 g_unk00936478;
extern i16 g_unk0093647c;
extern i16 g_unk00936480;
extern u16 g_unk00936484;
extern i16 g_unk00936488;
extern u16 g_unk0093648c;
extern u16 g_unk00936490;
extern i16 g_unk00936494;
extern u16 g_unk00936498;
extern i16 g_unk009364a0;
extern i16 id_DRAGBOMBGROUND;
extern i16 id_DRAGBOMBAIR;
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBLAND;
// GLOBAL: LEGOBATMAN 0x009364b4
extern i16 id_DRAGBOMBSPACE;
extern u16 g_unk009364b8;
extern u16 g_unk009364c0;
extern u16 g_unk009364c4;
extern u16 g_unk009364c8;
extern u16 g_unk009364cc;
extern i16 g_unk009364d0;
extern u16 g_unk009364d4;
extern u16 g_unk009364d8;
// GLOBAL: LEGOBATMAN 0x009364dc
extern u16 g_9364dc;
// GLOBAL: LEGOBATMAN 0x009364e0
extern u16 g_9364e0;
extern u16 g_unk009364e4;
extern i16 g_unk009364e8;
extern u16 g_unk009364ec;
extern u16 g_unk009364f0;
extern i16 g_unk009364f4;
extern u16 g_unk009364f8;
extern u16 g_unk009364fc;
extern i16 g_936500;
extern i16 g_unk00936510;
extern u16 g_unk00936504;
extern u16 g_unk00936508;
extern u16 g_unk0093650c;
extern u16 g_unk00936534;
extern u16 g_unk00936530;
extern u16 g_unk00936514;
extern u16 MoveAimCharacterId;
extern i16 g_unk00936538;
extern i16 g_unk0093653c;
extern u16 g_unk00936540;
extern i16 g_unk00936544;
extern u16 g_unk00936548;
extern u16 g_93654c;
extern i16 g_unk00936550;
extern i16 g_unk00936554;
extern i16 g_unk00936558;
extern u16 g_unk0093655c;
extern u16 g_unk00936560;
extern u16 g_unk00936564;
// GLOBAL: LEGOBATMAN 0x009363c8
extern short g_unk00937bbc_Default_9363c8;
// Made-up name.
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009363d0
short g_unk00936578_Default_9363d0 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009363d8
short g_unk00936578_Default_9363d8 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009363dc
short g_unk00936578_Default_9363dc = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009363ec
short g_unk00936578_Default_9363ec = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009363f0
short g_unk00936578_Default_9363f0 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00936424
short g_unk00936578_Default_936424 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00936428
short g_unk00936578_Default_936428 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00936430
short g_unk00936578_Default_936430 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00936450
short g_unk00936578_Default_936450 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x0093645c
short g_unk00936578_Default_93645c = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00936464
short g_unk00936578_Default_936464 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x0093649c
short g_unk00936578_Default_93649c = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x009364bc
short g_unk00936578_Default_9364bc = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x0093651c
short g_unk00936578_Default_93651c = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00936520
short g_unk00936578_Default_936520 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00936524
short g_unk00936578_Default_936524 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00936528
short g_unk00936578_Default_936528 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x0093652c
short g_unk00936578_Default_93652c = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00936568
short g_unk00936578_Default_936568 = -1;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x0093656c
short g_unk00936578_Default_93656c = -1;
// GLOBAL: LEGOBATMAN 0x00936578
CHARFIXUP_s g_unk00936578[112] = {
    {"weirdo1", (i16 *)&g_unk009363b4},
    {"weirdo2", (i16 *)&g_unk009363b8},
    {"batman", (i16 *)&g_unk009363bc},
    {"batcar", (i16 *)&g_unk009363c4},
    {"robin", (i16 *)&g_unk009363c0},
    {"alfred", (i16 *)&g_unk00937bbc_Default_9363c8},
    {"henchman", (i16 *)&g_unk009363cc},
    {"buggy", (i16 *)&g_unk00936578_Default_9363d0},
    {"glide_pack", (i16 *)&g_unk009363d4},
    {"radiocar", (i16 *)&g_unk00936578_Default_9363d8},
    {"policecar", (i16 *)&g_unk00936578_Default_9363dc},
    {"twoface", (i16 *)&g_unk009363e0},
    {"harleyquinn", (i16 *)&dat_009363e4},
    {"catwoman", (i16 *)&g_unk009363e8},
    {"catwoman2", (i16 *)&g_unk00936578_Default_9363ec},
    {"scarecrow", (i16 *)&g_unk00936578_Default_9363f0},
    {"riddler", (i16 *)&g_unk009363f4},
    {"madhatter", (i16 *)&g_unk009363f8},
    {"poisonbattrap", (i16 *)&g_unk009363fc},
    {"civvy", (i16 *)&g_unk00936400},
    {"whip", (i16 *)&g_unk00936404},
    {"PenguinBomb", (i16 *)&g_unk00936408},
    {"p_goon", (i16 *)&g_unk0093640c},
    {"p_goon_gun", (i16 *)&g_unk00936410},
    {"j_goon", (i16 *)&g_unk00936414},
    {"j_goon_gun", (i16 *)&g_unk00936418},
    {"r_goon", (i16 *)&g_unk0093641c},
    {"r_goon_gun", (i16 *)&g_unk00936420},
    {"jackinabox", (i16 *)&g_unk00936578_Default_936424},
    {"mower", (i16 *)&g_unk00936578_Default_936428},
    {"dodgem", (i16 *)&g_unk0093642c},
    {"gyrocopter", (i16 *)&g_unk00936578_Default_936430},
    {"clayface", (i16 *)&g_unk00936434},
    {"penguin", (i16 *)&g_unk00936438},
    {"umbrella", (i16 *)&g_unk0093643c},
    {"poisonivy", (i16 *)&g_unk00936440},
    {"batbike", (i16 *)&g_unk00936444},
    {"batcar", (i16 *)&g_unk00936448},
    {"riddlerGoonVan", (i16 *)&g_unk0093644c},
    {"riddlerGoonCar", (i16 *)&g_unk00936578_Default_936450},
    {"MrFreeze", (i16 *)&g_unk00936454},
    {"policeChopper", (i16 *)&g_unk00936458},
    {"factoryCannon", (i16 *)&g_unk00936578_Default_93645c},
    {"policeman_1", (i16 *)&g_unk00936460},
    {"policeman_2", (i16 *)&g_unk00936578_Default_936464},
    {"bat", (i16 *)&id_BAT},
    {"rat", (i16 *)&g_unk0093646c},
    {"Bat_Boat", (i16 *)&g_unk00936470},
    {"RobinJetSki", (i16 *)&g_unk00936474},
    {"PoliceJetSki", (i16 *)&g_unk00936478},
    {"mini_waynemansion", (i16 *)&g_unk0093647c},
    {"mini_arkham", (i16 *)&g_unk00936480},
    {"robin_sub", (i16 *)&g_unk00936484},
    {"PenguinSub", (i16 *)&g_unk00936488},
    {"Penguin_uBoat", (i16 *)&g_unk0093648c},
    {"water_cannon", (i16 *)&g_unk00936490},
    {"Penguin_Mine", (i16 *)&g_unk00936494},
    {"Joker", (i16 *)&g_unk00936498},
    {"jokerforklift", (i16 *)&g_unk00936578_Default_93649c},
    {"TwoFaceTruck", (i16 *)&g_unk009364a0},
    {"dragbombGround", (i16 *)&id_DRAGBOMBGROUND},
    {"dragbombAir", (i16 *)&id_DRAGBOMBAIR},
    {"dragbombWater", (i16 *)&id_DRAGBOMBWATER},
    {"dragBombBonus", (i16 *)&id_DRAGBOMBLAND},
    {"dragBombBonus2", (i16 *)&id_DRAGBOMBSPACE},
    {"crocodile", (i16 *)&g_unk009364b8},
    {"GrabberControl", (i16 *)&g_unk00936578_Default_9364bc},
    {"batWing", (i16 *)&g_unk009364c0},
    {"scarecrowPlane", (i16 *)&g_unk009364c4},
    {"battank", (i16 *)&g_unk009364c8},
    {"JokerHelicopter", (i16 *)&g_unk009364cc},
    {"JGoonHeli", (i16 *)&g_unk009364d0},
    {"ManBat", (i16 *)&g_unk009364d4},
    {"KillerMoth", (i16 *)&g_unk009364d8},
    {"t-rex", (i16 *)&g_9364dc},
    {"raptor", (i16 *)&g_9364e0},
    {"Nightwing", (i16 *)&g_unk009364e4},
    {"Batgirl", (i16 *)&g_unk009364e8},
    {"jokerVanFP", (i16 *)&g_unk009364ec},
    {"harlequin4x4", (i16 *)&g_unk009364f0},
    {"bombCar", (i16 *)&g_unk009364f4},
    {"stompyRobot", (i16 *)&g_unk009364f8},
    {"policeBossChopper", (i16 *)&g_unk009364fc},
    {"wrecking_ball_arm", (i16 *)&g_936500},
    {"policeTruckCab", (i16 *)&g_unk00936510},
    {"batCopter", (i16 *)&g_unk00936504},
    {"dustbinlorry", (i16 *)&g_unk00936508},
    {"killerkrocjetski", (i16 *)&g_unk0093650c},
    {"bossbot", (i16 *)&g_unk00936534},
    {"FBI_Agent", (i16 *)&g_unk00936578_Default_93651c},
    {"SwatTeam", (i16 *)&g_unk00936578_Default_936520},
    {"RiotPolice", (i16 *)&g_unk00936578_Default_936524},
    {"PoliceMarksman", (i16 *)&g_unk00936578_Default_936528},
    {"Bane", (i16 *)&g_unk00936578_Default_93652c},
    {"CommissionerGordon", (i16 *)&g_unk00936530},
    {"clownWalker", (i16 *)&g_unk00936514},
    {"clownWalkerP2", (i16 *)&MoveAimCharacterId},
    {"FairCrane", (i16 *)&g_unk00936538},
    {"bulldozer", (i16 *)&g_unk0093653c},
    {"walkersuit", (i16 *)&g_unk00936540},
    {"hovergunker", (i16 *)&g_unk00936544},
    {"riddlerJet", (i16 *)&g_unk00936548},
    {"ride_croc", (i16 *)&g_93654c},
    {"dummyChar", (i16 *)&g_unk00936550},
    {"dummyCharB", (i16 *)&g_unk00936554},
    {"dummyCharC", (i16 *)&g_unk00936558},
    {"policebike", (i16 *)&g_unk0093655c},
    {"icecreamvan", (i16 *)&g_unk00936560},
    {"bigmower", (i16 *)&g_unk00936564},
    {"f_goon", (i16 *)&g_unk00936578_Default_936568},
    {"f_goon_gun", (i16 *)&g_unk00936578_Default_93656c}};
// GLOBAL: LEGOBATMAN 0x009363bc
extern i16 g_unk009363bc;
// GLOBAL: LEGOBATMAN 0x009363c0
extern i16 g_unk009363c0;
// GLOBAL: LEGOBATMAN 0x009363b0
extern i16 g_unk009363b0[2];
// GLOBAL: LEGOBATMAN 0x00937394
CHARVARIANT_s g_unk00937394[14] = {
    {"weirdo"}, {"stormtrooper"}, {"fett"},     {"battledroid"}, {"clone"},
    {"tie"},    {"luke"},         {"critter"},  {"henchman"},    {"police"},
    {"civvy"},  {"joker"},        {"catwoman"}, {"wreckingball"}};
// GLOBAL: LEGOBATMAN 0x00937dc8
CHEATENTRY_s g_unk00937dc8[37] = {
    {(CHEAT_s *)((char *)&Cheat + 0x350), 0, "------", -1},
    {(CHEAT_s *)((char *)&Cheat + 0x60), 10000, "YK4TPH", -1, "shopextra01"},
    {(CHEAT_s *)((char *)&Cheat + 0x70), 20000, "RAFTU8", -1, "shopextra02"},
    {(CHEAT_s *)((char *)&Cheat + 0x90), 30000, "KLKL4G", -1, "shopextra03"},
    {(CHEAT_s *)((char *)&Cheat + 0x20), 40000, "GEC3MD", -1, "shopextra04"},
    {(CHEAT_s *)&Cheat, 50000, "EWAW7W", -1, "shopextra05"},
    {(CHEAT_s *)((char *)&Cheat + 0x210), 1000000, "N4NR3E", -1,
     "brickextra01"},
    {(CHEAT_s *)((char *)&Cheat + 0x240), 2000000, "CX9MAT", -1,
     "brickextra02"},
    {(CHEAT_s *)((char *)&Cheat + 0x270), 3000000, "MLVNF2", -1,
     "brickextra03"},
    {(CHEAT_s *)((char *)&Cheat + 0x2a0), 4000000, "WCCDB9", -1,
     "brickextra04"},
    {(CHEAT_s *)((char *)&Cheat + 0x2d0), 0x4c4b40, "18HW07", -1,
     "brickextra05"},
    {(CHEAT_s *)((char *)&Cheat + 0x100), 100000, "LK2DY4", -1, "brickextra07"},
    {(CHEAT_s *)((char *)&Cheat + 0x120), 200000, "DY13BD", -1, "brickextra08"},
    {(CHEAT_s *)((char *)&Cheat + 0x260), 300000, "ZXGH9J", -1, "brickextra09"},
    {(CHEAT_s *)((char *)&Cheat + 0xd0), 400000, "MMN786", -1, "brickextra10"},
    {(CHEAT_s *)((char *)&Cheat + 0x340), 500000, "9LRGNB", -1, "brickextra10"},
    {(CHEAT_s *)((char *)&Cheat + 0x230), 100000, "GHJ2DY", -1, "brickextra06"},
    {(CHEAT_s *)((char *)&Cheat + 0x320), 200000, "JXUDY6", -1, "brickextra11"},
    {(CHEAT_s *)((char *)&Cheat + 0x250), 300000, "HJH7HJ", -1, "brickextra13"},
    {(CHEAT_s *)((char *)&Cheat + 0x330), 400000, "ML3KHP", -1, "brickextra14"},
    {(CHEAT_s *)((char *)&Cheat + 0x200), 500000, "WYD5CP", -1, "brickextra15"},
    {(CHEAT_s *)((char *)&Cheat + 0x430), 10000, "RM4PR8", -1, "suitupgrade01",
     (i16 *)&g_unk009443b8_Default_9cd950},
    {(CHEAT_s *)((char *)&Cheat + 0x410), 20000, "JRBDCB", -1, "suitupgrade02",
     (i16 *)&g_unk009443b8_Default_9cd950},
    {(CHEAT_s *)((char *)&Cheat + 0x3f0), 30000, "XWP645", -1, "suitupgrade03",
     (i16 *)&g_unk009443b8_Default_9cd950},
    {(CHEAT_s *)((char *)&Cheat + 0x440), 40000, "D8NYWH", -1, "suitupgrade04",
     (i16 *)&g_unk009443b8_Default_9cd9b0},
    {(CHEAT_s *)((char *)&Cheat + 0x3a0), 50000, "BBD7BY", -1, "suitupgrade05",
     (i16 *)&g_unk009443b8_Default_9cd9b4},
    {(CHEAT_s *)((char *)&Cheat + 0x390), 10000, "TNTN6B", -1, "suitupgrade06",
     (i16 *)&g_unk009443b8_Default_9cd9b8},
    {(CHEAT_s *)((char *)&Cheat + 0x460), 20000, "N8JZEK", -1, "suitupgrade07",
     (i16 *)&g_unk009443b8_Default_9cd9b8},
    {(CHEAT_s *)((char *)&Cheat + 0x360), 30000, "THTL4X", -1, "suitupgrade08",
     (i16 *)&g_unk009443b8_Default_9cd9bc},
    {(CHEAT_s *)((char *)&Cheat + 0x370), 40000, "TL3EKT", -1, "suitupgrade09",
     (i16 *)&g_unk009443b8_Default_9cd9bc},
    {(CHEAT_s *)((char *)&Cheat + 0x380), 50000, "XFP4E2", -1, "suitupgrade10",
     (i16 *)&g_unk009443b8_Default_9cd9bc},
    {(CHEAT_s *)((char *)&Cheat + 0x450), 10000, "XPN4NG", -1, "suitupgrade11",
     (i16 *)&g_unk009443b8_Default_9cd9c4},
    {(CHEAT_s *)((char *)&Cheat + 0x3d0), 20000, "TQ09K3", -1, "suitupgrade12",
     (i16 *)&g_unk009443b8_Default_9cd9c8},
    {(CHEAT_s *)((char *)&Cheat + 0x3b0), 30000, "ZOLM6N", -1, "suitupgrade13",
     (i16 *)&g_unk009443b8_Default_9cd9cc},
    {(CHEAT_s *)((char *)&Cheat + 0x3c0), 40000, "EVG26J", -1, "suitupgrade14",
     (i16 *)&g_unk009443b8_Default_9cd9d0},
    {(CHEAT_s *)((char *)&Cheat + 0x420), 50000, "KHJ544", -1, "suitupgrade15",
     (i16 *)&g_unk009443b8_Default_9cd9d0}};
struct AREADATA_s;
// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA_s *ADataList;
// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 AREACOUNT;
struct EDATA_s;
// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 EPISODECOUNT;
// GLOBAL: LEGOBATMAN 0x009363b4
extern i16 g_unk009363b4;
// GLOBAL: LEGOBATMAN 0x009363b8
extern i16 g_unk009363b8;
// GLOBAL: LEGOBATMAN 0x009cd834
i16 g_unk009cd834;
// GLOBAL: LEGOBATMAN 0x009cd838
i16 g_unk009cd838;
// GLOBAL: LEGOBATMAN 0x009cd83c
i16 g_unk009cd83c;
// GLOBAL: LEGOBATMAN 0x009cd840
i16 g_unk009cd840;
// GLOBAL: LEGOBATMAN 0x009cd844
i16 g_unk009cd844;
// GLOBAL: LEGOBATMAN 0x009cd848
i16 g_unk009cd848;
// GLOBAL: LEGOBATMAN 0x009cd84c
i16 g_unk009cd84c;
// GLOBAL: LEGOBATMAN 0x00942cb0
extern ACTIONINFO_s *g_unk00942cb0;
// GLOBAL: LEGOBATMAN 0x00942cb8
EXTRAACTIONDATA_s g_unk00942cb8[38] = {{"run1", 3},
                                       {"idle1", 1},
                                       {"interface1", 24},
                                       {"deactivated1", 65},
                                       {"fall1", 5},
                                       {"fire1", 2},
                                       {"force1", 11},
                                       {"walk1"},
                                       {"tiptoe1", 4},
                                       {"jump1", 6},
                                       {"land1", 7},
                                       {"shoot1", 22},
                                       {"block", 26},
                                       {"takehit1", 61},
                                       {"punch", 81},
                                       {"punch1", 81},
                                       {"punch2", 85},
                                       {"punch3", 86},
                                       {"trooperaccess", 69},
                                       {"throw1", 101},
                                       {"hunteraccess", 70},
                                       {"stun1", 167},
                                       {"stunned1", 170},
                                       {"ride", 108},
                                       {"stun_die", 186},
                                       {"ride_generic", 108},
                                       {"ride_generic_offset", 112},
                                       {"ride_armsbyside", 131},
                                       {"ride_stickfront", 132},
                                       {"ride_stickside", 134},
                                       {"ride_bike", 193},
                                       {"ride_standing", 194},
                                       {"ride_scooter", 195},
                                       {"ride_ws_idle", 196},
                                       {"ride_ws_walk", 197},
                                       {"ride_ws_attack", 297},
                                       {"ride_ws_attack2", 298}};
struct GIZAIMESSAGESYS_s;
// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
class GameThingManager;
// GLOBAL: LEGOBATMAN 0x00ad2a50
extern GameThingManager *g_sfxThingManager;
// GLOBAL: LEGOBATMAN 0x00ad7448
extern VUFNT *SmartTextFont;
struct vufnt_s;
// GLOBAL: LEGOBATMAN 0x00ad7434
extern vufnt_s *QFont2D;
// GLOBAL: LEGOBATMAN 0x00944098
extern volatile i32 g_unk00944098;

#define THINGS_BUF (&permbuffer_ptr)
#define THINGS_END (&permbuffer_end)

// FUNCTION: LEGOBATMAN 0x004f7d80
void Unk_004f7d80(i32 show_legal) {
  if (Text_Language == 0)
    Text_LoadFont("stuff\\text\\batman_font_j", THINGS_BUF, THINGS_END);
  else
    Text_LoadFont("stuff\\text\\batman_font", THINGS_BUF, THINGS_END);
  while (g_unk009cd0d0 != 3) {
  }
  Text_InitStringTable(0x3e8, THINGS_BUF, THINGS_END);
  Text_InitTable(g_unk009443b8, 0, 0x3e7);
  Text_LoadStrings(THINGS_BUF, THINGS_END);
  Text_InitDefaultStrings();
  g_unk009cd0d4 = 1;
  if (show_legal != 0)
    Unk_004f5e40();
  NuStringFilterLoad("stuff\\text\\badwords.txt", THINGS_BUF, permbuffer_end);
  g_unk00a958fc = ConfigureMusic("audio\\music.txt", THINGS_BUF, THINGS_END);
  SfxSetFileTable((sfx_file_info_s *)g_unk00a958fc);
  InitSfx(THINGS_BUF, permbuffer_end, "Audio\\Audio.cfg");
  g_unk009cced8 = 1;
  FUN_005a5470((i32)THINGS_BUF, *(i32 *)THINGS_END);
  OldLevelHackData = GameBufferAlloc(THINGS_BUF, THINGS_END, 0x80);
  LevelHackData = GameBufferAlloc(THINGS_BUF, THINGS_END, 0x80);
  LevelHackDataSize = 0;
  ((void (*)(variptr_u *, variptr_u))FUN_004a77c0)(THINGS_BUF, permbuffer_end);
  (*(FadeSystem *)&g_unk00a97d6c).Init();
  (*(FadeSystem *)&g_unk00a97d6c).AddFade((FadeBase *)&g_unk0095f8f0);
  (*(FadeSystem *)&g_unk00a97d6c).AddFade((FadeBase *)&g_unk0095f8f8);
  (*(FadeSystem *)&g_unk00a97d6c).AddFade((FadeBase *)&g_unk0095f900);
  (*(FadeSystem *)&g_unk00a97d6c).AddFade((FadeBase *)&g_unk0095f908);
  (*(FadeSystem *)&g_unk00a97d6c).AddFade((FadeBase *)&g_unk0095f918);
  (*(FadeSystem *)&g_unk00a97d6c).AddFade((FadeBase *)&g_unk0095f910);
  (*(FadeSystem *)&g_unk00a97d6c).AddFade((FadeBase *)&g_unk0095f920);
  g_unk009cabec = &(*(FadeSystem *)&g_unk00a97d6c);
  if (g_unk00936e34 != 0) {
    g_unk00ad10a4 = 1;
    g_unk00962144 = 0;
  }
  LevelObjects_InitForGame(g_unk00938378, THINGS_BUF, THINGS_END, 0x2ee,
                           0x1f40);
  LevelSplines_InitForGame(g_unk009381d8);
  LoadPermLoadSaveIconScene();
  g_unk00944054->FUN_004f6ad0((int *)THINGS_BUF, (int)THINGS_END, 0x200);
  GameThingManager_Create();
  RegisterLswGizmoTypes(THINGS_BUF, THINGS_END);
  GameAnimSys_AllocateLevelProgressData(THINGS_BUF, THINGS_END, 0x280, 0xc);
  ((void (*)(variptr_u *, variptr_u *))FUN_00481af0)(THINGS_BUF, THINGS_END);
  RegisterSplineTypes_Batman();
  g_unk00ab06e0 = (void (*)())GizObstacle_SetDefaultSFXFn_BATMAN;
  FUN_00477ec0();
  SetProceduralAnimationFn((void (*)())NuAnimBuffProceduralAnimation);
  CDataList =
      ConfigureCharacterList("chars\\chars.txt", THINGS_BUF, THINGS_END, 0x148,
                             &CHARCOUNT, 0x240, (void **)&GCDataList);
  CharScenes_Init(THINGS_BUF, THINGS_END);
  IconScenes_Init("stuff\\icons\\", THINGS_BUF, THINGS_END);
  FixUpCharacters(g_unk00936578);
  MiniKits_Init(THINGS_BUF, THINGS_END);
  CharacterBitsAlloc((u32 *)THINGS_BUF);
  g_unk009363b0[0] = g_unk009363bc;
  g_unk009363b0[1] = g_unk009363c0;
  SetPlayerIDs(g_unk009363b0[0], g_unk009363b0[1]);
  CharVariants_Init(g_unk00937394, 0xe);
  CheatSys_Init(g_unk00937dc8);
  LDataList = Levels_ConfigureList("levels\\levels.txt", THINGS_BUF, THINGS_END,
                                   0x16d, &LEVELCOUNT, FUN_004ab800);
  FixUpLevels();
  (*(AREAX **)&ADataList) = Areas_ConfigureList("levels\\areas.txt", THINGS_BUF,
                                                THINGS_END, 0x48, &AREACOUNT);
  FUN_004ab9d0();
  (*(EpisodeRec **)&EDataList) = Episodes_ConfigureList(
      "levels\\episodes.txt", THINGS_BUF, THINGS_END, 6, &EPISODECOUNT);
  Customiser::Configure("chars\\weirdo\\customiser_data.txt", THINGS_BUF,
                        THINGS_END, g_unk009363b4, g_unk009363b8, 0xc, 0x12,
                        0xf, LevelObject_FindIndexFromName);
  FUN_00434120();
  InitGameAfterConfig();
  CutScenes_ConfigureList("cut\\cutscenes.txt", THINGS_BUF, permbuffer_end);
  CutScenePlayer_Configure("cut\\clips.txt", THINGS_BUF, THINGS_END,
                           &g_unk009cd834, &g_unk009cd838, &g_unk009cd83c,
                           &g_unk009cd840, &g_unk009cd844, &g_unk009cd848,
                           &g_unk009cd84c);
  APICharacterSysInit(THINGS_BUF, permbuffer_end, CHARCOUNT, 0x30, 0x1a3, 0x900,
                      (APICHARDATA *)CDataList, FUN_0063e9b0);
  SetActionInfo(g_unk00942cb0, g_unk00942cb8);
  ((void (*)(char *, variptr_u *, variptr_u))CharPivot_Init)(
      "chars\\pivots.txt", THINGS_BUF, permbuffer_end);
  (*(GIZAIMESSAGESYS **)&gizaimessagesys) =
      (GIZAIMESSAGESYS *)CreateGizAIMessageSys(THINGS_BUF, THINGS_END, 0x40);
  *(u32 *)THINGS_BUF = (*(u32 *)THINGS_BUF + 0xf) & ~0xfu;
  LoadVersionName("stuff\\version.txt");
  if (g_9c5a04 != 0)
    BackDrop_Init("stuff\\starfield.gsc", THINGS_BUF, THINGS_END);
  LoadPerm1();
  Unk_004f7920();
  Game_Configure("stuff\\game.txt", THINGS_BUF, permbuffer_end, 1);
  ((void (*)(variptr_u *, variptr_u))CopyTables_005f9580)(THINGS_BUF,
                                                          permbuffer_end);
  ((void(__fastcall *)(void *))Unk_00674c30)((void *)g_sfxThingManager);
  Unk_004db8e0();

  PC_CONTROL_CONFIG config;
  memset(&config, 0, sizeof(config));
  vufnt_s *font = SmartTextFont;
  u8 keys[4] = {0x3b, 0x3c, 1, 0};
  config.font = font != NULL ? font : QFont2D;
  config.draw_background = (void (*)(f32, f32, f32))FUN_004f6860;
  config.rows = NULL;
  config.play_sound = FUN_00408830;
  config.blocked_keys = (const char *)keys;
  PcControlRegister(&config, THINGS_BUF, THINGS_END);
  PcInput_SetValue_0051dfd0((i32)_UCToString);
  PcInput_SetValue_0051ff70((i32)PcInputCommandAllowed);
  permbuffer_ptr.void_ptr = (void *)((permbuffer_ptr.addr + 0xf) & ~0xf);
  g_unk00944098 = 1;
}

struct MENU;
struct APIOBJECTSYS_s;
struct vufnt_s;
struct BGPROCREQ;
extern "C" void CreateFadeMaterials(void);
APIOBJECTSYS_s *APIObjectSysInit(i32 size, variptr_u *buf, variptr_u *buf_end);
void Unk_005a0e30(void);
i32 NuQFntSetCoordinateSystem(i32 mode);
BGPROCREQ *bgPostRequest(void *fn, void *param, void *data, int size);
void NuFrameBegin(void);
f32 NuFrameEnd(void);
void ReadPads(void);
void FUN_004b3560(GAMEPAD_s *pad, i32 check_buttons);
void NuSound3Update();
void __fastcall NuMusic_Process_005380f0(NuMusic *music, f32 delta);
vufnt_s *Text_IsFontLoaded(void);
void NuRndrEndScene(void);
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour,
                     f32 depth);
void FUN_004a9c60(f32 a);
void DrawMenu(i32 paused);
void IntroText_Draw(f32 alpha);

// GLOBAL: LEGOBATMAN 0x009cced4
i32 g_unk009cced4;
// GLOBAL: LEGOBATMAN 0x009cced0
APIOBJECTSYS_s *g_unk009cced0;
// GLOBAL: LEGOBATMAN 0x00940f40
extern i32 g_unk00940f40;
// GLOBAL: LEGOBATMAN 0x009cac38
extern i32 g_unk009cac38;
// GLOBAL: LEGOBATMAN 0x00a97ba8
extern i32 readpads_always;
// GLOBAL: LEGOBATMAN 0x00ad6974
extern i32 menu_flash;
// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 GameMenuLevel;
// GLOBAL: LEGOBATMAN 0x00ad341c
extern i32 saveload_status;
// GLOBAL: LEGOBATMAN 0x00a9601c
f32 g_unk00a9601c;
// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 CUTSTOPGAME;
// GLOBAL: LEGOBATMAN 0x00936f04
DcoCutScene g_unk00936f04 = {&Cheat[2], -1, -1, 206};

// The start-up screens: shows the legal/logo objects, each faded in, held and
// faded out in turn, while Unk_004f7d80 loads the permanent data in the
// background. Without them the data is loaded in the foreground.
// FUNCTION: LEGOBATMAN 0x004f84b0
void FUN_004f84b0(void) {
  WORLDINFO_s *world;
  FUN_004f53f0();
  CreateFadeMaterials();
  if (g_unk009cced4 == 0) {
    g_unk009cced0 = APIObjectSysInit(0x1648, THINGS_BUF, THINGS_END);
  }
  ((void (*)(i32))Unk_005a0e30)(1);
  g_unk00944098 = 0;
  g_unk009cced8 = 0;
  world = WORLD;
  WORLD = NULL;
  if (g_unk00940f40 != 0 && g_unk009cac38 == 0) {
    SpecialSlot save_icon;
    SpecialSlot legal;
    SpecialSlot logo;
    HintMtx save_icon_mtx;
    SpecialMtx legal_mtx;
    SpecialMtx logo_mtx;
    nuvec_s scale;
    f32 save_icon_time;
    f32 menu_time;
    f32 card_time;
    f32 legal_time;
    f32 logo_time;
    f32 intro_time;
    f32 elapsed;
    f32 fade_out;
    f32 alpha;
    FRAMETIME = g_unk00a95fe4;
    elapsed = 0.0f;
    fade_out = g_unk0094414c;
    *(SpecialMtx *)(*(Unk4f4ea0Cam **)(nucamera_s **)&pNuCam) =
        (*(SpecialMtx *)&numtx_identity);
    ((Cam4f5ae0 *)((Unk4f4ea0Cam *)((nucamera_s *)pNuCam)))->f4c = 0.15f;
    ((Cam4f5ae0 *)((Unk4f4ea0Cam *)((nucamera_s *)pNuCam)))->f50 = 10000.0f;
    NuCameraSet((nucamera_s *)((Unk4f4ea0Cam *)((nucamera_s *)pNuCam)));
    InitPanel(((Unk4f4ea0Game *)Game_)->f10);
    NuQFntSetCoordinateSystem(3);
    memset(&save_icon, 0, sizeof(save_icon));
    scale.x = scale.y = scale.z = 0.125f;
    NuMtxSetScale((numtx_s *)&save_icon_mtx, &scale);
    save_icon_mtx.m[3][2] = 1.0f;
    save_icon_time = Unk_004f4e70(2.5f);
    g_unk009cd0d0 = 3;
    menu_time = 0.0f;
    card_time = 0.0f;
    if (GAMEDEMO != 0) {
      card_time = Unk_004f4e70(0.2f);
    }
    memset(&legal, 0, sizeof(legal));
    legal_time = 0.0f;
    if (g_unk00a96070 == 0) {
      logo_time = 0.0f;
    } else {
      logo_time = Unk_004f4e70(4.0f);
    }
    g_unk009cd0d8 = 0.0f;
    memset(&logo, 0, sizeof(logo));
    memset(g_unk009ccee0, 0, sizeof(g_unk009ccee0));
    intro_time = Unk_004f4e70(3.0f);
    bgPostRequest((void *)Unk_004f7d80, NULL, NULL, 0);
    while (g_unk00944098 == 0 || fade_out > 0.0f) {
      NuFrameBegin();
      readpads_always = 1;
      ReadPads();
      FUN_004b3560(GamePad, 0);
      Unk_004f5740(legal_time, logo_time);
      if (g_unk009ccedc != NULL && legal_time >= Unk_004f4e70(5.0f) &&
          logo_time >= Unk_004f4e70(4.0f) &&
          g_unk009cd0d8 < g_unk0094413c + g_unk00944140 + 0.1f) {
        if (g_unk009cd0d8 < g_unk0094413c) {
          g_unk009cd0d8 += FRAMETIME;
          if (g_unk009cd0d8 > g_unk0094413c) {
            g_unk009cd0d8 = g_unk0094413c;
          }
        } else if (g_unk00944098 != 0) {
          g_unk009cd0d8 += FRAMETIME;
        }
      }
      elapsed += FRAMETIME;
      UpdateTimer(&g_unk00a95ff0);
      menu_flash =
          NuFmod(g_unk00a95ff0.time_elapsed_mod_seconds, 0.2f) < 0.1f ? 1 : 0;
      if (g_unk00a28b4c == 0) {
        NuSound3Update();
        NuMusic_Process_005380f0(&music_man, FRAMETIME);
      }
      if (save_icon_time < Unk_004f4e70(2.5f) && g_unk00a958b4 != NULL) {
        if (save_icon_time == 0.0f &&
            !NuSpecialExistsFn((nuhspecial_s *)&save_icon)) {
          if (!NuSpecialFind(g_unk00a958b4, (nuhspecial_s *)&save_icon,
                             g_unk00938378[0].name, 1)) {
            save_icon_time = Unk_004f4e70(2.5f);
          }
        } else {
          save_icon_time += FRAMETIME;
          if (save_icon_time > Unk_004f4e70(2.5f)) {
            save_icon_time = Unk_004f4e70(2.5f);
          }
        }
      }
      if (menu_time < g_unk00944148 + g_unk0094414c &&
          save_icon_time >= Unk_004f4e70(2.5f) && Text_IsFontLoaded()) {
        if (g_unk009cd0d0 == 0) {
          NewMenuBatte(7, 0, -1);
          g_unk00a97d6c.FadeSysFade = -1.0f;
          g_unk009cd0d0 = 1;
        }
        if (g_unk009cd0d0 == 1 && GameMenuLevel == 0) {
          g_unk009cd0d0 = 2;
        }
        if (g_unk009cd0d0 == 2) {
          menu_time += FRAMETIME;
          if (menu_time >= g_unk00944148 + g_unk0094414c) {
            g_unk009cd0d0 = 3;
          }
        }
      }
      if (card_time < Unk_004f4e70(0.2f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cd0d0 == 3 &&
          g_unk009cd0d4 != 0 && saveload_status == 1 && GameMenuLevel == 0) {
        card_time += FRAMETIME;
        if (card_time >= Unk_004f4e70(0.2f)) {
          card_time = Unk_004f4e70(0.2f);
        }
      }
      if (legal_time < Unk_004f4e70(5.0f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cd0d0 == 3 &&
          card_time >= Unk_004f4e70(0.2f) && g_unk009cd0c4 != 0) {
        if (legal_time == 0.0f && !NuSpecialExistsFn((nuhspecial_s *)&legal)) {
          if (g_unk009cd0c0 == NULL || !FUN_004f6080(&legal_mtx, &legal)) {
            legal_time = Unk_004f4e70(5.0f);
          }
        } else {
          legal_time += FRAMETIME;
          if (legal_time > Unk_004f4e70(5.0f)) {
            legal_time = Unk_004f4e70(5.0f);
          }
        }
      }
      if (logo_time < Unk_004f4e70(4.0f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cd0d0 == 3 &&
          card_time >= Unk_004f4e70(0.2f) && legal_time >= Unk_004f4e70(5.0f) &&
          g_unk009cd0c4 != 0) {
        if (logo_time == 0.0f && !NuSpecialExistsFn((nuhspecial_s *)&logo)) {
          if (g_unk009cd0c8 == NULL ||
              !FindSpecialMtx_004f6180(&logo, &logo_mtx)) {
            logo_time = Unk_004f4e70(4.0f);
          }
        } else {
          logo_time += FRAMETIME;
          if (logo_time > Unk_004f4e70(4.0f)) {
            logo_time = Unk_004f4e70(4.0f);
          }
        }
      }
      if (intro_time < Unk_004f4e70(3.0f) &&
          save_icon_time >= Unk_004f4e70(2.5f) && g_unk009cd0d0 == 3 &&
          card_time >= Unk_004f4e70(0.2f) && legal_time >= Unk_004f4e70(5.0f) &&
          g_unk009cd0bc >= 0.1f && logo_time >= Unk_004f4e70(4.0f) &&
          Text_IsFontLoaded() && g_unk009cd0d4 != 0) {
        intro_time += FRAMETIME;
        if (intro_time > Unk_004f4e70(3.0f)) {
          intro_time = Unk_004f4e70(3.0f);
        }
      }
      if (g_unk00944098 != 0 && save_icon_time >= Unk_004f4e70(2.5f) &&
          g_unk009cd0d0 == 3 && card_time >= Unk_004f4e70(0.2f) &&
          legal_time >= Unk_004f4e70(5.0f) && logo_time >= Unk_004f4e70(4.0f) &&
          g_unk009cd0bc >= 0.1f && intro_time >= Unk_004f4e70(3.0f) &&
          g_unk009cd0d8 >= g_unk00944140 + g_unk0094413c) {
        fade_out -= FRAMETIME;
        if (fade_out < 0.0f) {
          fade_out = 0.0f;
        }
      }
      NuRndrBeginScene(1);
      NuRndrGradClear(0xf00, 0x80000000, 0x80000000, 1.0f);
      Unk_004f5ae0();
      *(SpecialMtx *)(*(Unk4f4ea0Cam **)(nucamera_s **)&pNuCam) =
          (*(SpecialMtx *)&numtx_identity);
      FUN_004f4ea0();
      ((Cam4f5ae0 *)((nucamera_s *)pNuCam))->f4c = 0.15f;
      ((Cam4f5ae0 *)((nucamera_s *)pNuCam))->f50 = 10000.0f;
      NuCameraSet((nucamera_s *)((nucamera_s *)pNuCam));
      if (fade_out >= 0.1f && g_unk0094419c > 0.0f) {
        if (fade_out < g_unk0094414c) {
          alpha = (fade_out - 0.1f) / (g_unk0094414c - 0.1f);
        } else if (g_unk0094419c < 0.25f) {
          alpha = g_unk0094419c * 4.0f;
        } else {
          alpha = 1.0f;
        }
        alpha *=
            NuSinApprox((i32)(NuFmod(g_unk0094419c, 0.5f) * 2.0f * 65536.0f)) *
                0.1f +
            0.9f;
        FUN_004a9c60(alpha);
      }
      if (fade_out == g_unk0094414c) {
        alpha = FUN_004f6970(save_icon_time, 2.5f);
        if (alpha > 0.0f) {
          NuSpecialDrawAtAlpha((nuhspecial_s *)&save_icon,
                               (numtx_s *)&save_icon_mtx, alpha);
        }
        DrawMenu(0);
        alpha = FUN_004f6970(legal_time, 5.0f);
        if (alpha > 0.0f) {
          NuSpecialDrawAtAlpha((nuhspecial_s *)&legal, (numtx_s *)&legal_mtx,
                               alpha);
        }
        alpha = FUN_004f6970(logo_time, 4.0f);
        if (alpha > 0.0f) {
          NuSpecialDrawAtAlpha((nuhspecial_s *)&logo, (numtx_s *)&logo_mtx,
                               alpha);
        }
        FUN_004f4720(elapsed, g_unk009cd0d8);
        alpha = FUN_004f6970(intro_time, 3.0f);
        if (alpha > 0.0f) {
          IntroText_Draw(alpha);
        }
      }
      NuRndrEndScene();
      FRAMETIME = NuFrameEnd();
      if (FRAMETIME > g_unk00a9601c && CUTSTOPGAME == 0) {
        FRAMETIME = g_unk00a9601c;
      }
    }
    FUN_004f6130();
    if (g_unk009cd0c8 != NULL) {
      NuGScnRemove((Unk007325c0Obj *)g_unk009cd0c8);
      g_unk009cd0c8 = NULL;
    }
    WORLD = world;
  } else {
    g_unk009cd0d0 = 3;
    Unk_004f7d80(0);
    if (g_unk009cd0c0 != NULL) {
      NuGScnRemove((Unk007325c0Obj *)g_unk009cd0c0);
      g_unk009cd0c0 = NULL;
    }
    FUN_004f4e40();
    FUN_004f5d40();
    if (g_unk009cd0c8 != NULL) {
      NuGScnRemove((Unk007325c0Obj *)g_unk009cd0c8);
      g_unk009cd0c8 = NULL;
    }
    WORLD = world;
  }
  CutScenes_InitSystem(&g_unk00936f04);
}

// FUNCTION: LEGOBATMAN 0x004f9840
void Unk_004f9840(void) {}
