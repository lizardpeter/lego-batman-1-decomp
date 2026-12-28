// gameapi/unk_00671b30.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/hub_unk_vars.h"
#include "../batman/unk_005bd720_vars.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nucore/nuvuvec_consts.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_identity.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/numath_includes_vars.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "characters_unk_vars.h"
#include "customiser.h"
#include "custompieceanim.h"
#include "gameapi_types.h"

#include "../batman/unk_0041d1c0_api.h"
#include "../batman/unk_005bd720_api.h"
#include "../nu2api/nu3d/nu3d_pc_includes_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/nusound/nusound3_include_unk_api.h"
#include "apiobject_unk_api.h"
#include "carrying_unk_api.h"
#include "customiser_unk_api.h"
#include "gamemessages_unk_api.h"
#include "gamepads_unk_api.h"
#include "playeritems_unk_api.h"
#include "terrain_unk_api.h"
#include "unk_0063feb0_api.h"
#include "unk_00671b30_vars.h"
#include "utilities_unk_api.h"
#include "../batman/levels_unk_vars.h"
#include "timer_unk.h"

// FUNCTION: LEGOBATMAN 0x00671d10
static void MtxCopy_00671d10(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  dst[5] = src[5];
  dst[6] = src[6];
  dst[7] = src[7];
  dst[8] = src[8];
  dst[9] = src[9];
  dst[10] = src[10];
  dst[11] = src[11];
  dst[12] = src[12];
  dst[13] = src[13];
  dst[14] = src[14];
  dst[15] = src[15];
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00671d70
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00671dd0
static void NuMtxSetTransInline(f32 *m, f32 *v);

// 23 bytes, m in ecx, v in eax.
// FUNCTION: LEGOBATMAN 0x00671df0
static void NuMtxSetDiagInline(f32 *m, f32 *v) {
  m[0] = v[0];
  m[5] = v[1];
  m[10] = v[2];
  m[15] = v[3];
}

// FUNCTION: LEGOBATMAN 0x00671b30
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00671b50
static i32 NuAngSubInline(i32 a, i32 b);

// A second copy of NuAngSubInline's body; the header it came from is unknown.
// FUNCTION: LEGOBATMAN 0x00671b70
static i32 NuRotDiffInline(i32 a, i32 b) {
  i32 d = (a - b) & 0xffff;
  if (d >= 0x8000)
    d -= 0x10000;
  return d;
}
// FUNCTION: LEGOBATMAN 0x00671b90
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00671c30
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00671c40
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00671c60
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00671c80
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00671ca0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00671cc0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00671ce0
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x00671d00
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00671b30(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00671b30(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00671c80(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_00671ce0(f32 *v) {
  NuVec4NormInline(v, v + 4);
  NuVecCrossInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00671dd0(f32 *v, i32 i) {
  NuMtxSetTransInline(v + 16, v);
}

// Keeps the angle-difference and diagonal copies above alive.
void Unk_InlineUser_00671b50(f32 *v, i32 *a, i32 i) {
  a[0] = NuAngSubInline(a[1], i);
  a[2] = NuRotDiffInline(a[3], i);
  NuMtxSetDiagInline(v + 16, v);
}

// FUNCTION: LEGOBATMAN 0x00671e10
static void MtxMul_00671e10(f32 *dst, f32 *a, f32 *b) {
  __declspec(align(16)) f32 t[16];
  t[0] = (a[0] * b[0]) + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
  t[1] = a[1] * b[5] + a[0] * b[1] + a[2] * b[9] + a[3] * b[13];
  t[2] = a[1] * b[6] + a[0] * b[2] + a[2] * b[10] + a[3] * b[14];
  t[3] = 0.0f;
  t[4] = a[5] * b[4] + b[0] * a[4] + a[6] * b[8] + b[12] * a[7];
  t[5] = a[5] * b[5] + a[4] * b[1] + a[6] * b[9] + b[13] * a[7];
  t[6] = a[5] * b[6] + a[4] * b[2] + a[6] * b[10] + b[14] * a[7];
  t[7] = 0.0f;
  t[8] = a[9] * b[4] + b[0] * a[8] + a[10] * b[8] + a[11] * b[12];
  t[9] = a[9] * b[5] + a[8] * b[1] + a[10] * b[9] + a[11] * b[13];
  t[10] = a[9] * b[6] + a[8] * b[2] + a[10] * b[10] + a[11] * b[14];
  t[11] = 0.0f;
  t[12] = a[13] * b[4] + b[0] * a[12] + a[14] * b[8] + a[15] * b[12];
  t[13] = a[13] * b[5] + a[12] * b[1] + a[14] * b[9] + a[15] * b[13];
  t[14] = a[13] * b[6] + a[12] * b[2] + a[14] * b[10] + a[15] * b[14];
  t[15] = 1.0f;
  MtxCopy_00671d10(dst, t);
}

// FUNCTION: LEGOBATMAN 0x00671fd0
static __declspec(noinline) u8 *FUN_00671fd0(u8 *p) { return p + 0x30; }

// Keeps FUN_00671fd0 alive and static: its callers are not known.
u8 *Unk_InlineUser_00671fd0(u8 *p) { return FUN_00671fd0(p); }

struct Mtx00671fe0 {
  f32 m[16];
  Mtx00671fe0 *FUN_00671fe0(f32 *src);
};

// FUNCTION: LEGOBATMAN 0x00671fe0
Mtx00671fe0 *Mtx00671fe0::FUN_00671fe0(f32 *src) {
  NuMtxCopyInline(m, src);
  return this;
}

// FUNCTION: LEGOBATMAN 0x00671ff0
static i32 Customise_FindLetter(char character) {
  i32 letter;
  for (letter = 0; letter < 38; ++letter) {
    if ("- ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"[letter] == character) {
      break;
    }
  }
  if (letter >= 38) {
    return 0;
  }
  return letter;
}
// Keeps Customise_FindLetter alive and static until its callers are in this
// file.
void Unk_InlineUser_00671ff0(char *s, i32 *out) {
  out[0] = Customise_FindLetter(s[0]);
  out[1] = Customise_FindLetter(s[1]);
}

// FUNCTION: LEGOBATMAN 0x00672020
void CustomiserInternal::ResetCustomPieceAnim(CustomPieceAnim *v) {
  v->current_angle = 0;
  v->hold_time = qrand() * 1.5259021893143654e-05 * 0.5 * 0.5;
  v->start_angle = 0;
  v->target_angle = 0;
  v->elapsed = 0.0f;
  v->duration = 0.0f;
}

extern f32 FRAMETIME;
i32 RotDiff(u16 current, u16 target);

// FUNCTION: LEGOBATMAN 0x00672070
void CustomiserInternal::UpdateCustomPieceAnim(CustomPieceAnim *anim,
                                               u16 minimum, u16 maximum) {
  if (anim->elapsed < anim->duration) {
    anim->elapsed += FRAMETIME;
    if (anim->elapsed >= anim->duration) {
      anim->elapsed = anim->duration;
      anim->hold_time = qrand() * 1.5259021893143654e-05 * 0.5 + 0.5;
    }
    f32 s =
        NuSinApprox(0x4000 - (i32)(anim->elapsed / anim->duration * -32768.0));
    f64 difference = RotDiff(anim->start_angle, anim->target_angle);
    anim->current_angle =
        (u16)(difference * (1.0 - (s + 1.0) * 0.5) + anim->start_angle);
  } else {
    anim->hold_time -= FRAMETIME;
    if (anim->hold_time <= 0.0f) {
      anim->start_angle = anim->current_angle;
      f64 difference = RotDiff(minimum, maximum);
      anim->target_angle =
          (u16)(qrand() * 1.5259021893143654e-05 * difference + minimum);
      anim->elapsed = 0.0f;
      anim->duration = qrand() * 1.5259021893143654e-05 + 1.0;
    }
  }
}

struct NameFlag00672220 {
  const char *name;
  u32 a;
  u32 b;
};

// GLOBAL: LEGOBATMAN 0x009685a8
NameFlag00672220 g_nameFlags00672220[10] = {{"bountyhunter", 0x1000000},
                                            {"combat_roll", 0, 0x40000000},
                                            {"zipup", 0x100000},
                                            {"jedi", 8},
                                            {"sith", 12, 2},
                                            {"blaster", 0x100080, 0x40000000},
                                            {"alreadygothat", 0, 16},
                                            {"stormtrooperhelmet", 0, 0x40000},
                                            {"batarang", 0, 0x20000000}};

struct Obj00672220 {
  char pad0[0x910];
  const char *name;
};

struct Out00672220 {
  char pad0[0x14];
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x00672220
void CustomiserInternal::PieceConfig(Out00672220 *out, Obj00672220 *obj) {
  NameFlag00672220 *e = g_nameFlags00672220;
  if (e->name != 0) {
    do {
      if (NuStrICmp(obj->name, e->name) == 0) {
        out->a |= e->a;
        out->b |= e->b;
        return;
      }
      e++;
    } while (e->name != 0);
  }
}

struct Unk672310Inner {
  char pad0[0x2c];
  char *tbl[11];
  char pad1[0x17c - 0x58];
  u8 ids[11];
};

struct Tab00672ed0;
i32 FUN_00640950(i32 a, u32 mask);

struct Entry672270 {
  char pad0[4];
  u16 id;
  char pad6[0xb];
  u8 b11;
  u16 f12;
  u32 f14;
};

struct Ent00672d90 {
  char *name;
  char pad4[0xe];
  u16 f12;
};
struct Tab00672d90 {
  char pad0[0x2c];
  Ent00672d90 *t[1];
};
struct Unk672c00View;
// FUNCTION: LEGOBATMAN 0x00672270
i32 CustomiserInternal::IsPieceCharacterAvailable(Entry672270 *e) {
  if (GAMEDEMO) {
    if (!(e->f12 & 0x10))
      goto ok;
    return 0;
  }
  if ((e->f12 & 0x180) && !Game_100PercentComplete())
    return 0;
  if (e->id != 0xffff) {
    if (InCollectList_Index((i16)e->id, 0, 0) == -1)
      goto ok;
    if (!Collection_Got((i16)e->id))
      return 0;
  }
  {
    u32 m = e->f14 & 0xc;
    if (m && !FUN_00640950(-1, m))
      return 0;
  }
  if (e->b11 != 0xff && !FUN_00640950((i8)e->b11, 0))
    return 0;
ok:
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00672310
u32 CustomiserInternal::GetPartsExtraLayerBits(u16 *idx, i32 sel, i32 unused,
                                               i32 mode) {
  u32 r = 0;
  for (i32 i = 0; i < 11; i++) {
    if (((Unk672310Inner *)data)->ids[i] != 0xff &&
        !(((Unk672310Inner *)data)->tbl[i][idx[i] * 0x2c + 0x12] & 0x40)) {
      if ((mode == 0 && i != sel) || (mode == 1 && i == sel)) {
        r |= 1 << ((Unk672310Inner *)data)->ids[i];
      }
    }
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x00672380
i32 CustomiserInternal::MenuVisibleItemType(i32 n) const {
  i32 count = 0;
  for (i32 i = 0; i < 16; i++) {
    if (visible[i] != 0) {
      if (count == n) {
        return i;
      }
      count++;
    }
  }
  return 16;
}

// FUNCTION: LEGOBATMAN 0x006723b0
i32 CustomiserInternal::MenuVisibleItemCount() const {
  i32 s = 0;
  for (i32 i = 0; i < 16; i++)
    s += visible[i];
  return s;
}

struct Unk6723e0Player {
  char pad0[0x1fc];
  u32 flags1fc;
  u32 Bit7() const { return (flags1fc >> 7) & 1; }
};
struct GameObject_s;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

// FUNCTION: LEGOBATMAN 0x006723e0
i32 CustomiserInternal::GetCharacterPlayerId(i32 arg) {
  u32 p1 = ((Unk6723e0Player *)Player[0])->Bit7();
  Unk6723e0Player *q = (Unk6723e0Player *)Player[1];

  if (p1 && (q->flags1fc & 0x80)) {
    return arg;
  }
  if (((Unk6723e0Player *)Player[0])->Bit7()) {
    if (swapped && arg == 1) {
      return 0;
    }
    if (!swapped && arg == 0) {
      return 0;
    }
  }
  if (((Unk6723e0Player *)Player[1])->Bit7()) {
    if (swapped && arg == 0) {
      return 1;
    }
    if (!swapped && arg == 1) {
      return 1;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00672460
i32 CustomiserInternal::IsInTestDriveLeaveTransition(i32 i) const {
  return *(f32 *)((char *)this + i * 0x60 + 0x1bc) < 2.0f;
}

// FUNCTION: LEGOBATMAN 0x00672490
void CustomiserInternal::MenuSetCurrentItemType(i32 a, i32 b) {
  i32 total = MenuVisibleItemCount();
  for (i32 i = 0; i < total; i++) {
    if (MenuVisibleItemType(i) == b) {
      f4c[a] = b;
      menu_target[a] = menu_position[a] = (f32)i;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00672520
i32 CustomiserInternal::MenuGetCurrentItemType(i32 i) {
  if (f6c[i] == 0.0f)
    return f4c[i];
  return 0x10;
}

extern f32 FRAMETIME;
extern f32 g_unk0086ed50;
f32 SeekLinearF(f32 current, f32 target, f32 step);

struct Acc00672540 {
  f32 v[2];
  Acc00672540() {
    v[0] = 1.0f;
    v[1] = 1.0f;
  }
};
static const f32 kMin = 1.0f;
static const f32 kMax = 5.0f;
static const f32 kAcc = 10.0f;

// FUNCTION: LEGOBATMAN 0x00672540
void CustomiserInternal::MenuUpdateTurntable(i32 i) {
  i32 slot = i;
  f32 prev = menu_position[slot];
  if (f74[slot] != 0.0f) {
    i32 s;
    if (f74[slot] > 0.0f) {
      s = 1;
    } else {
      s = -1;
    }
    menu_target[slot] = (f32)((i32)(menu_position[slot] + 0.5) + s);
  }
  static Acc00672540 acc;
  double t;
  if (f74[slot] != 0.0f) {
    f32 v = kAcc * FRAMETIME + acc.v[slot];
    acc.v[slot] = v;
    acc.v[slot] = v < kMax ? v : kMax;
    if (f74[slot] != 0.0f) {
      t = f74[slot] + menu_position[slot];
    } else {
      t = menu_target[slot];
    }
  } else {
    t = menu_target[slot];
  }
  f32 *p = &menu_position[slot];
  *p = SeekLinearF(*p, t, acc.v[slot] * FRAMETIME);
  f6c[slot] = (*p - prev) / FRAMETIME;
  if (menu_position[slot] == menu_target[slot] && f74[slot] == 0.0f) {
    acc.v[slot] = kMin;
    f6c[slot] = 0.0f;
    i32 n = MenuVisibleItemCount();
    while (menu_position[slot] < 0.0f) {
      menu_position[slot] = menu_position[slot] + (f32)n;
    }
    while ((f32)n <= menu_position[slot]) {
      menu_position[slot] = menu_position[slot] - (f32)n;
    }
    menu_target[slot] = menu_position[slot];
    f5c[slot] = menu_position[slot];
    MenuSetCurrentItemType(slot,
                           MenuVisibleItemType((i32)menu_position[slot] % n));
    if (f6c[slot] == 0.0f && f4c[slot] < 11) {
      f40[slot] = f6c[slot] != 0.0f ? 0x10 : f4c[slot];
    }
  }
}

struct Unk672870Vec;

struct Tab00673420;
// FUNCTION: LEGOBATMAN 0x00672790
char *CustomiserInternal::MenuGetItemName(MenuItemType type) {
  switch (type) {
  case MENUITEM_HAT:
    return "Hat";
  case MENUITEM_HAIR:
    return "Hair";
  case MENUITEM_HEAD:
    return "Head";
  case MENUITEM_WEAPON:
    return "Weapon";
  case MENUITEM_SPECIAL:
    return "Special";
  case MENUITEM_ARMS:
    return "Arms";
  case MENUITEM_HANDS:
    return "Hands";
  case MENUITEM_CAPE:
    return "Cape";
  case MENUITEM_BODY:
    return "Body";
  case MENUITEM_UNDERPANTS:
    return "Underpants";
  case MENUITEM_LEGS:
    return "Legs";
  case MENUITEM_RANDOM:
    return "[Random]";
  case MENUITEM_NAME:
    return "[Name]";
  case MENUITEM_SWAP:
    return "[Swap]";
  case MENUITEM_TEST:
    return "[Test]";
  case MENUITEM_EXIT:
    return "[Exit]";
  }
  return "!UNKNOWN!";
}

struct Unk672870Vec {
  f32 x, y, z, w;
};
struct __declspec(align(16)) Unk672870Al {
  f32 x, y, z, w;
};
struct GAMECAMERA_s;
extern GAMECAMERA_s *GameCam;

// FUNCTION: LEGOBATMAN 0x00672870
void CustomiserInternal::MenuGetCameraToItemAxes(Unk672870Vec *pos,
                                                 Unk672870Vec *fwd,
                                                 Unk672870Vec *right,
                                                 Unk672870Vec *up) {
  Unk672870Al v[2];
  Unk672870Al &r = v[0];
  Unk672870Al &t = v[1];
  t.x = *(f32 *)(((char *)GameCam) + 0x11c);
  t.y = *(f32 *)(((char *)GameCam) + 0x120);
  t.z = *(f32 *)(((char *)GameCam) + 0x124);
  r.x = t.x - pos->x;
  r.y = t.y - pos->y;
  r.z = t.z - pos->z;
  fwd->x = r.x;
  fwd->y = r.y;
  fwd->z = r.z;
  fwd->w = r.w;
  *(Unk672870Vec *)&t = *fwd;
  t.y = 0.0f;
  NuVecCross((struct nuvec_s *)&r, (struct nuvec_s *)fwd, (struct nuvec_s *)&t);
  right->x = r.x;
  right->y = r.y;
  right->z = r.z;
  right->w = r.w;
  NuVecNorm((struct nuvec_s *)right, (struct nuvec_s *)right);
  right->w = 1.0f;
  NuVecCross((struct nuvec_s *)&r, (struct nuvec_s *)fwd,
             (struct nuvec_s *)right);
  up->x = r.x;
  up->y = r.y;
  up->z = r.z;
  up->w = r.w;
  NuVecNorm((struct nuvec_s *)up, (struct nuvec_s *)up);
  up->w = 1.0f;
}

struct nuvec_s;
extern char *g_unk00936e6c[5];

// FUNCTION: LEGOBATMAN 0x00672980
void CustomiserInternal::MenuDrawCurrentItemWidget(Unk672870Vec *pos, f32 value,
                                                   i32 count) {
  if (count <= 10) {
    Unk672870Al fwd, right, up;
    MenuGetCameraToItemAxes(pos, (Unk672870Vec *)&fwd, (Unk672870Vec *)&right,
                            (Unk672870Vec *)&up);
    f32 uy = up.y;
    f32 s = (f32)(value * 0.75 * 2.1f);
    Unk672870Vec d;
    f32 ux = up.x;
    d.x = ux * s;
    d.y = uy * s;
    d.z = up.z * s;
    Unk672870Vec p;
    p.x = pos->x + d.x;
    p.y = d.y + pos->y;
    p.z = pos->z + d.z;
    AddGameMessage(g_unk00936e6c[0], (nuvec_s *)&p, 0.75f, 0, 0.75f, 255, 255,
                   255, 0x87, 0.0f);
    Unk672870Vec q;
    q.x = pos->x - d.x;
    q.y = pos->y - d.y;
    q.z = pos->z - d.z;
    p.x = q.x;
    p.y = q.y;
    p.z = q.z;
    p.w = q.w;
    AddGameMessage(g_unk00936e6c[1], (nuvec_s *)&p, 0.75f, 0, 0.75f, 255, 255,
                   255, 0x87, 0.0f);
  }
}

// FUNCTION: LEGOBATMAN 0x00672ad0
void CustomiserInternal::GetActiveWeirdoIndex(i32 *a, i32 *b) {
  if (HubFreePlayModel.active[0]) {
    if (!((char)HubFreePlayModel.active[1])) {
      *a = 0;
      *b = 1;
      return;
    }
  } else if ((char)HubFreePlayModel.active[1]) {
    *a = 1;
    *b = 1;
    return;
  }
  *a = 0;
  *b = 2;
}

i32 Customiser_GetSlotState_00610300(i32 i);

// FUNCTION: LEGOBATMAN 0x00672b30
i32 CustomiserInternal::GetNextMode(i32 i) {
  return (Customiser_GetSlotState_00610300(i) + 1) % 3;
}

// GLOBAL: LEGOBATMAN 0x0086ede8
extern const f32 g_unk0086ede8[2] = {0.25f, 0.25f};
// GLOBAL: LEGOBATMAN 0x00ad2a20
f32 g_unk00ad2a20[8];

// FUNCTION: LEGOBATMAN 0x00672b50
static __declspec(noinline) i32 FUN_00672b50(i32 index) {
  if (g_unk00a95ff0.time_elapsed - g_unk00ad2a20[index] < g_unk0086ede8[index])
    return 0;
  g_unk00ad2a20[index] = g_unk00a95ff0.time_elapsed;
  return 1;
}

// Keeps FUN_00672b50 static and in its register convention until its caller is
// in this file.
i32 Unk_InlineUser_00672b50(i32 *p) { return FUN_00672b50(p[0]); }

struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;

struct Unk672c00View {
  char pad0[0x12];
  u16 flags12;
  char pad14[0x14];
  i32 mode28;
};

struct Unk672b80World {
  char pad0[0x14];
  i32 f14;
  char pad18[0x130 - 0x18];
  char *p130;
  char pad134[0x5294 - 0x134];
  char *arr5294[1];
};

struct Unk672b80Entry {
  char pad0[4];
  char b4;
};

// FUNCTION: LEGOBATMAN 0x00672b80
i32 CustomiserInternal::IsPieceLoaded(i32 a, i32 b) {
  if (a == 3 || a == 4) {
    return 1;
  }
  Unk672b80World *w = (Unk672b80World *)WorldInfo_CurrentlyActive();
  if (w == 0 || w->p130 == 0 || !(w->p130[0x7c] & 0x40)) {
    return 1;
  }
  char *base = w->arr5294[a];
  if (base == 0) {
    return 0;
  }
  char *sp = base + b * 0x24;
  if (((Unk672b80Entry **)data)[a]->b4 != 0) {
    if (NuSpecialExistsFn((nuhspecial_s *)(sp + 4)) == 0) {
      return 0;
    }
  } else if (*(i32 *)(sp + 0x14) == 0) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00672c00
i32 CustomiserInternal::IsPieceUnlocked(Unk672c00View *p) {
  if (p->mode28 == 1 && !AllMiniKitsDone((char *)Game_AreaSave, 0x4000)) {
    return 0;
  }
  if (p->mode28 == 2 && !AllMiniKitsDone((char *)Game_AreaSave, 0x8000)) {
    return 0;
  }
  if ((p->flags12 & 0x180) && !Game_100PercentComplete()) {
    return 0;
  }
  return 1;
}

struct Ent00672ed0 {
  u16 w0;
  u16 w2;
  u16 w4;
  char pad6[0x3a - 6];
  u8 b3a;
};
struct Rec00672ed0 {
  char pad0[4];
  i16 s4;
  i16 s6;
  char pad8[0x12 - 8];
  u8 f12;
  char pad13[0x2c - 0x13];
};
struct Tab00672ed0 {
  char pad0[0x2c];
  Rec00672ed0 *t2c;
  Rec00672ed0 *t30;
  Rec00672ed0 *t34;
};
struct Cd00672ed0 {
  char pad0[0x16];
  i16 s16;
  char pad18[0x48 - 0x18];
};
struct CHARACTERDATA_s;

// FUNCTION: LEGOBATMAN 0x00672c60
i32 CustomiserInternal::FindSetFromName(char *name) {
  if (NuStrICmp(name, "hat") == 0)
    return 0;
  if (NuStrICmp(name, "hair") == 0)
    return 1;
  if (NuStrICmp(name, "head") == 0)
    return 2;
  if (NuStrICmp(name, "cape") == 0)
    return 7;
  if (NuStrICmp(name, "body") == 0)
    return 8;
  if (NuStrICmp(name, "arm") == 0)
    return 5;
  if (NuStrICmp(name, "hand") == 0)
    return 6;
  if (NuStrICmp(name, "weapon") == 0)
    return 3;
  if (NuStrICmp(name, "special") == 0)
    return 4;
  if (NuStrICmp(name, "under_pants") == 0)
    return 9;
  if (NuStrICmp(name, "legs") == 0)
    return 10;
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00672d90
i32 CustomiserInternal::IsPieceAvailable(i32 a, i32 b) {
  // The two checks below are members (the call sites load ecx) that ignore
  // this.
  Ent00672d90 *e =
      (Ent00672d90 *)((char *)((Tab00672d90 *)GetData())->t[a] + b * 0x2c);
  if (g_unk009c5a00 != 0) {
    if (a == 7) {
      return 0;
    }
    if (a == 3) {
      i32 ix = PlayerItemType_FindIXFromName(e->name);
      return PlayerItemType_FindFromIx(ix) != 0;
    }
  }
  i32 ok;
  if ((e->f12 & 0x40) || IsPieceLoaded(a, b) != 0) {
    ok = 1;
  } else {
    ok = 0;
  }
  i32 c = IsPieceUnlocked(
      (Unk672c00View *)((char *)((Tab00672d90 *)GetData())->t[a] + b * 0x2c));
  i32 av = IsPieceCharacterAvailable(
      (Entry672270 *)((char *)((Tab00672d90 *)GetData())->t[a] + b * 0x2c));
  if (ok && c && av) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00672e50
i32 CustomiserInternal::NextPiece(i32 start, i32 cat, i32 step) {
  i32 n = data->counts[cat];
  if (data != 0) {
    i32 i = 0;
    if (n > 0) {
      i32 cur = start;
      do {
        cur += step;
        if (step > 0 && cur >= n) {
          cur = 0;
        } else if (step < 0 && cur < 0) {
          cur = n - 1;
        }
        if (IsPieceAvailable(cat, cur) != 0) {
          break;
        }
        i++;
      } while (i < n);
      return cur;
    }
    return start;
  }
  return start;
}

// FUNCTION: LEGOBATMAN 0x00672ed0
i32 CustomiserInternal::GetCharacterIcon(i32 x) {
  Ent00672ed0 *e = (Ent00672ed0 *)Unk_0060ff90(x, 0);
  i32 v = -1;
  if (e->b3a != 0 && !(((Tab00672ed0 *)data)->t2c[e->w0].f12 & 0x20) &&
      !(((Tab00672ed0 *)data)->t34[e->w4].f12 & 1)) {
    v = ((Tab00672ed0 *)data)->t2c[e->w0].s6;
    if (v == -1) {
      v = ((Tab00672ed0 *)data)->t2c[e->w0].s4;
    }
  }
  if (v == -1) {
    v = ((Tab00672ed0 *)data)->t30[e->w2].s6;
    if (v == -1) {
      v = ((Tab00672ed0 *)data)->t30[e->w2].s4;
    }
  }
  if (v != -1) {
    return ((Cd00672ed0 *)CDataList)[v].s16;
  }
  return g_unk009631b8;
}

struct Mtx00672f60 {
  f32 m[16];
  void FUN_00672f60();
};

// FUNCTION: LEGOBATMAN 0x00672f60
void Mtx00672f60::FUN_00672f60() {
  MtxCopy_00671d10(m, ((f32 *)&vumtx_identity));
}

// FUNCTION: LEGOBATMAN 0x00672f70
i32 FUN_00672f70(i32 i) { return g_customiserInternal.angles[i][1]; }

#include <stdlib.h>
// GLOBAL: LEGOBATMAN 0x009686c0
static f32 g_unk009686c0 = 1.0f;
extern f32 g_unk00ad2a20[];
struct Vec00674140 {
  char pad[0x40];
};
i32 Customiser_GetSlotState_00610300(i32 i);

static const f32 g_unk0086ed4c = 2.0f;

struct Slot00672f80 {
  char pad0[0x1bc];
  f32 timer;
  f32 pos[4];
  f32 tgt[4];
  i32 pad24;
  i32 val;
};

// FUNCTION: LEGOBATMAN 0x00672f80
void CustomiserInternal::UpdateTestDriveLeaveTransition(f32 dt, i32 i) {
  __declspec(align(16)) f32 a[4];
  __declspec(align(16)) f32 b[4];
  Slot00672f80 *p = (Slot00672f80 *)((char *)this + i * 0x60);
  if (*(f32 *)((char *)this + i * 0x60 + 0x1bc) >= g_unk0086ed4c) {
    p->timer = g_unk0086ed4c;
    return;
  }
  f32 t = p->timer += dt;
  f64 h = t * 0.5;
  f32 s = NuSinApprox(0x4000 - (i32)(h * -32768.0));
  f32 f = 1.0f - (s + 1.0f) * 0.5;
  f32 *g = &g_customiserInternal.mtx[i][12];
  a[0] = g[0];
  a[1] = g[1];
  a[2] = g[2];
  NuVecAddInline(b, &f150[i].x, a);
  a[0] = b[0] - p->tgt[0];
  a[1] = b[1] - p->tgt[1];
  a[2] = b[2] - p->tgt[2];
  NuVecScaleInline(b, a, f);
  a[0] = p->tgt[0] + b[0];
  a[1] = p->tgt[1] + b[1];
  a[2] = p->tgt[2] + b[2];
  NuVec4Copy(p->pos, a);
  f32 x = (f32)p->val;
  *(i32 *)((char *)this + (i * 3 + 0xf) * 0x20) =
      (i32)(x + f * ((f32)g_customiserInternal.angles[i][1] - x));
}

void PlaySfx(char *name, nuvec_s *position);
void FUN_00611850(i32 x, i32 y);
#include "gamepads_unk.h"
struct Ent00673ef0 {
  char pad0[0x3a];
  u8 b3a;
};
struct Ent00673ef0 *FUN_0060ff90_2(i32 x, i32 y);
struct Pl00673130 {
  char pad0[0x58];
  u16 a58;
  u16 a5a;
  nuvec_s pos;
  char pad68[0x15b0 - 0x68];
  i16 f15b0;
};

// FUNCTION: LEGOBATMAN 0x00673130
void CustomiserInternal::TestDriveModeLeave(i32 a, i32 b) {
  i32 idx = GetCharacterPlayerId(a);
  if (idx < 0) {
    return;
  }
  if (b != 0) {
    test_drive[a].leave_time = 0.0f;
    nuvec_s *v = &((Pl00673130 *)Player[idx])->pos;
    NuVec4Set(test_drive[a].pos, v->x, v->y, v->z, 1.0f);
    NuVec4Copy(test_drive[a].from, test_drive[a].pos);
    i32 g = g_customiserInternal.angles[a][1];
    i32 nc = ((Pl00673130 *)Player[idx])->a58 - 0x8000;
    i32 step = g > nc ? 0x10000 : -0x10000;
    i32 n = 0;
    i32 cur = nc;
    do {
      n++;
      nc += step;
      f32 dn = NuFabs((f32)(g - nc));
      f32 dc = NuFabs((f32)(g - cur));
      if (!(dn < dc)) {
        break;
      }
      cur = nc;
    } while (n < 100);
    cur += NuRandFloat() > 0.5f ? 0x10000 : -0x10000;
    test_drive[a].yaw = cur;
    test_drive[a].from_yaw = cur;
  } else {
    test_drive[a].leave_time = g_unk0086ed4c;
  }
  NewPlayerCharacter((char *)Player[idx], test_drive[a].model,
                     ((Pl00673130 *)Player[idx])->f15b0, 0);
  ((Pl00673130 *)Player[idx])->pos = *(nuvec_s *)test_drive[a].position;
  ((Pl00673130 *)Player[idx])->a58 = (u16)test_drive[a].angle;
  ((Pl00673130 *)Player[idx])->a5a = ((Pl00673130 *)Player[idx])->a58;
  *(i32 *)((char *)this + 0xc8 + a * 4) = 0;
  Unk_0060ff20(a, 0);
}

// FUNCTION: LEGOBATMAN 0x00673370
void CustomiserInternal::MenuInitialise() {
  for (i32 i = 0; i < 2; i++) {
    if (Customiser_GetSlotState_00610300(i) == 2) {
      TestDriveModeLeave(i, 1);
    }
  }
  for (i32 i = 0; i < 16; i++) {
    visible[i] = 1;
    if (i < 11 && data->counts[i] == 0) {
      visible[i] = 0;
    }
  }
  visible[14] = 0;
  visible[15] = 0;
  if (HubFreePlayModel.active[0] != 0) {
    if (((char)HubFreePlayModel.active[1]) != 0) {
      goto set;
    }
  } else {
    if (((char)HubFreePlayModel.active[1]) == 0) {
    set:
      visible[13] = 0;
    }
  }
  fc0[1] = 0;
  fc0[0] = 0;
  fc8[1] = 0;
  fc8[0] = 0;
}

char *g_unk00968568[16] = {
    "MenuIcon_Hat",        "MenuIcon_Hair",    "MenuIcon_Head",
    "MenuIcon_Weapons",    "MenuIcon_Special", "MenuIcon_Arms",
    "MenuIcon_Hands",      "MenuIcon_Cape",    "MenuIcon_Body",
    "MenuIcon_Underpants", "MenuIcon_Legs",    "MenuIcon_Random",
    "MenuIcon_ChangeName", "MenuIcon_Swap",    "MenuIcon_TestDrive",
    "MenuIcon_Exit"};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
#include "../nu2api/nu3d/nuhspecial.h"
typedef struct numtx_s numtx_s;

struct Item00673420 {
  char pad0[0x12];
  u8 bits0 : 6;
  u8 none : 1;
  u8 bit7 : 1;
  char pad13[0x2c - 0x13];
};

struct Tab00673420 {
  char pad[0x2c];
  Item00673420 *tab[11];
};

static __inline i32 Unk_None00673420(Tab00673420 *t, i32 type, i32 pl) {
  return t->tab[type][((u16 *)Unk_0060ff90(pl, 0))[type]].none;
}

// FUNCTION: LEGOBATMAN 0x00673420
void CustomiserInternal::MenuDrawItem(nuvec_s *pos, f32 scale, i32 type,
                                      i32 pl) {
  __declspec(align(16)) f32 cam[16];
  __declspec(align(16)) f32 m1[16];
  __declspec(align(16)) f32 m3[16];
  nuhspecial_s h;
  char name[32];
  NuMtxCopyInline(cam, (f32 *)(((char *)GameCam) + 0xb8));
  NuMtxSetTransInline(cam, (f32 *)&VuVec_Zero);
  i32 none = 0;
  if (type < 11) {
    none = Unk_None00673420((Tab00673420 *)data, type, pl);
  }
  if (none) {
    if (type == 7) {
      NuSPrintf(name, "MenuIcon_NoCape");
    } else {
      NuSPrintf(name, "%s_None", g_unk00968568[type]);
    }
  } else {
    NuSPrintf(name, g_unk00968568[type]);
  }
  if (NuSpecialFind(*(nugscn_s **)(((char *)WORLD) + 0x52ec), &h, name, 1) !=
      0) {
    MtxCopy_00671d10(m1, ((f32 *)&vumtx_identity));
    m1[0] = scale;
    m1[5] = scale;
    m1[10] = scale;
    m1[15] = 1.0f;
    MtxMul_00671e10(m3, m1, cam);
    MtxCopy_00671d10(m1, m3);
    NuMtxSetTransInline(m1, (f32 *)pos);
    NuSpecialDrawAtAlpha(&h, (numtx_s *)m1, 1.0f);
    return;
  }
  AddGameMessage(MenuGetItemName((MenuItemType)type), pos, 0.15f, 0, 0.0f, 255,
                 255, 255, 0x87, 0.0f);
}

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);
struct GameObject_s;
char *GameObj_GetName(i32 model, GameObject_s *object, char *buffer,
                      i32 use_file_name);
extern f32 ICONX;
extern f32 STATSPOSY;
extern f32 MissionPlayerIconSize;
extern char *g_unk00936e6c[5];
extern i32 g_unk009631a8;
extern i32 menu_flash;
struct WORLDINFO_s;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

// FUNCTION: LEGOBATMAN 0x00673610
void CustomiserInternal::MenuDrawNames() {
  static f32 sx = ICONX - 0.1f;
  static f32 sy = -STATSPOSY;
  static f32 sx2 = ICONX;
  static f32 sy2 = -STATSPOSY;
  f32 scale = 0.5f;
  static f32 sc = scale * 0.75f;
  i32 red[2] = {0, 0x7f};
  i32 green[2] = {0xbf, 0xff};
  i32 blue[2] = {0xff, 0};
  if (data == 0 || f28 <= 0.0f) {
    return;
  }
  i32 pl;
  i32 count;
  GetActiveWeirdoIndex(&pl, &count);
  if (count == 1 && swapped != 0) {
    pl = (pl == 0);
  }
  f32 step = 0.05f;
  if (NuVideoGetAspect() != 0) {
    step *= 0.8f;
  }
  for (i32 n = 0; n < count; n++) {
    f32 tx, px;
    if (pl == 0) {
      tx = -sx;
      px = -sx2;
    } else {
      tx = sx;
      px = sx2;
    }
    f32 cx = tx;
    u32 align = (pl != 0 ? 6 : 0) + 2;
    if (Customiser_GetSlotState_00610300(pl) == 1) {
      char c[2] = {0, 0};
      i32 last = 12;
      do {
        if (((char *)Unk_0060ff90(pl, 0))[0x17 + last] != ' ') {
          break;
        }
        last--;
      } while (last > 0);
      i32 rev = 12;
      while (rev != 0) {
        i32 ci = pl != 0 ? rev - 1 : 12 - rev;
        c[0] = ((char *)Unk_0060ff90(pl, 0))[0x18 + ci];
        if (ci == f2c[pl]) {
          u32 sh = menu_flash != 0 ? 0xff - 0x40 : 0xff;
          SmartTextEx(g_unk00936e6c[0], cx, sy + 0.075f, 1.0f, sc, sc, sc,
                      align, sh, sh, sh, 1.0f, 1, 0, 0, 0x80);
          SmartTextEx(g_unk00936e6c[1], cx, sy - 0.075f, 1.0f, sc, sc, sc,
                      align, sh, sh, sh, 1.0f, 1, 0, 0, 0x80);
        } else if (ci > f2c[pl] && ci >= last && c[0] == ' ') {
          c[0] = '.';
        }
        f32 sz = (c[0] == 'W' ? 0.7f : 1.0f) * 0.5;
        sz *= c[0] == 'M' ? 0.9f : 1.0f;
        SmartTextEx(c, cx, sy, 1.0f, sz, 0.5f, 0.5f, align, (u8)red[pl],
                    (u8)green[pl], (u8)blue[pl], 0.75f, 2, 0, 0,
                    (i32)(f28 * 128.0));
        rev--;
        cx += pl != 0 ? -step : step;
      }
    } else {
      char name[16];
      GameObj_GetName(data->ids[pl], 0, name, 0);
      SmartTextEx(name, tx, sy, 1.0f, 0.5f, 0.5f, 0.5f, align, (u8)red[pl],
                  (u8)green[pl], (u8)blue[pl], 0.75f, 2, 0, 0,
                  (i32)(f28 * 128.0));
      if (fc0[pl] != 0 || fc8[pl] != 0) {
        SmartTextEx("waiting...", tx, sy + 0.07f, 1.0f, 0.25f, 0.25f, 0.25f,
                    align, (u8)red[pl], (u8)green[pl], (u8)blue[pl], 0.75f, 2,
                    0, 0, (i32)(f28 * 128.0));
      }
    }
    f32 alpha = (1.0f - f18[pl]) * f28;
    DrawPanel3DObject(
        px, sy2, 1.0f, MissionPlayerIconSize, MissionPlayerIconSize,
        MissionPlayerIconSize, 0, 0, 0,
        (nuhspecial_s *)(g_unk009631a8 * 0x10 +
                         *(i32 *)(((char *)((char *)WORLD)) + 0x2b04)),
        0, alpha);
    i32 sel = GetCharacterIcon(pl);
    if (sel != -1) {
      if (sel != g_unk009631b8) {
        sel++;
      }
      DrawPanel3DObject(
          px, sy2, 1.0f, MissionPlayerIconSize, MissionPlayerIconSize,
          MissionPlayerIconSize, 0, 0, 0,
          (nuhspecial_s *)(sel * 0x10 +
                           *(i32 *)(((char *)((char *)WORLD)) + 0x2b04)),
          0, alpha);
    }
    pl++;
  }
}

f32 NuAtan2(f32 x, f32 y);

// FUNCTION: LEGOBATMAN 0x00673be0
void CustomiserInternal::MenuDrawTurntable(i32 a) {
  if (menu_active == 0) {
    return;
  }
  MenuUpdateTurntable(a);
  i32 n = MenuVisibleItemCount();
  Unk672870Al p0;
  Unk672870Al pos;
  f32 *src = &g_customiserInternal.mtx[a][12];
  f32 *dst = &p0.x;
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  pos.x = *(f32 *)(((char *)GameCam) + 0x11c);
  pos.z = *(f32 *)(((char *)GameCam) + 0x124);
  Unk672870Al dir;
  dir.x = pos.x - p0.x;
  dir.z = pos.z - p0.z;
  f32 ang = (f32)(NuAtan2(dir.x, dir.z) * 180.0 / 3.1415927410125732);
  f32 base = (f32)(ang + menu_position[a] * 360.0 / n);
  for (i32 j = 0; j < n; j++) {
    i32 ang1 = (i32)(base * 182.04444885253906) - j * 0x10000 / n;
    pos.x = NuSinApprox(ang1) * 0.225f;
    pos.z = NuSinApprox(ang1 + 0x4000) * 0.225f;
    pos.x = p0.x + pos.x;
    pos.y = p0.y + 0.2f;
    pos.z = p0.z + pos.z;
    i32 idx = MenuVisibleItemType(j);
    i32 d = -((i32)(ang * -182.04444885253906) + ang1) & 0xffff;
    if (d >= 0x8000) {
      d -= 0x10000;
    }
    f32 t = d * (1.0f / 65536.0f);
    t = t * 8.0f;
    t = t + 0.5f;
    t = !(t > 0.0f) ? 0.0f : t < 1.0f ? t : 1.0f;
    f32 w = NuFabs(NuSinApprox(0x4000 - (i32)(t * -32768.0f)));
    f32 s = 1.0f - w;
    s = s * 0.7f + 0.8f;
    MenuDrawItem((nuvec_s *)&pos, s * 0.16f, idx, a);
    if (MenuGetCurrentItemType(a) == idx &&
        Customiser_GetSlotState_00610300(a) == 0) {
      MenuDrawCurrentItemWidget((Unk672870Vec *)&pos, s * 0.034f, idx);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00673ef0
void CustomiserInternal::RandomizeCharacter(i32 i) {
  PlaySfx("ToggleChar", (nuvec_s *)&g_customiserInternal.mtx[i][12]);
  i32 j;
  if (swapped != 0) {
    j = (i + 1) % 2;
  } else {
    j = i;
  }
  NewBuzzFrames(GamePad[j].bound_pad, 1, 0);
  i32 k = 0;
  do {
    i32 n = data->counts[k];
    if (n >= 1) {
      i32 steps = qrand() / (0xffff / n + 1);
      i32 cur = 0;
      while (steps > 0) {
        cur = NextPiece(cur, k, 1);
        steps--;
      }
      ((i16 *)Unk_0060ff90(i, 0))[k] = (i16)cur;
    }
    k++;
  } while (k < 11);
  i32 b;
  if (qrand() / 0x8000 == 0 && data->counts[1] != 0) {
    b = 0;
  } else {
    b = 1;
  }
  ((Ent00673ef0 *)Unk_0060ff90(i, 0))->b3a = (u8)b;
  FUN_00611850(i, 1);
  f188[i] = 4.0f;
}

// FUNCTION: LEGOBATMAN 0x00674010
void CustomiserInternal::SignalSelectMenu(i32 i) {
  if (Customiser_GetSlotState_00610300(i) != 0) {
    return;
  }
  if (f6c[i] != 0.0f) {
    return;
  }
  switch (GetOption(i)) {
  case 11:
    RandomizeCharacter(i);
    break;
  case 12:
    Unk_0060ff20(i, 1);
    break;
  case 13:
    swapped = (swapped + 1) % 2;
    MenuSetCurrentItemType(0, 0xd);
    MenuSetCurrentItemType(1, 0xd);
    GameCam_Blend((GAMECAMERA_s *)((char *)GameCam), 1.0f, 0.0f, 1);
    NewBuzzFrames(
        **(nupad_s ***)((char *)((Unk6723e0Player *)Player[i]) + 0x112c), 1, 0);
    break;
  case 14:
    fc8[i] = 1;
    break;
  case 15:
    fc0[i] = 1;
    break;
  default:
    return;
  }
  GameAudio_PlaySfx(0x43, (nuvec_s *)&g_customiserInternal.mtx[i][12], 0, 0);
}

// FUNCTION: LEGOBATMAN 0x00674140
void CustomiserInternal::SignalCycleMenu(i32 i, i32 d) {
  if (Customiser_GetSlotState_00610300(i) == 0) {
    f74[i] = 0.0f;
    if (abs(d) < 11 && d != 0) {
      fc8[i] = 0;
      fc0[i] = 0;
      f74[i] = d > 0 ? g_unk009686c0 : -g_unk009686c0;
      if (menu_target[i] != f5c[i]) {
        f5c[i] = menu_target[i];
        goto sfx;
      }
    }
    return;
  }
  if (d == 0) {
    return;
  }
  if (g_unk00a95ff0.time_elapsed - g_unk00ad2a20[i] < g_unk0086ede8[i]) {
    return;
  }
  g_unk00ad2a20[i] = g_unk00a95ff0.time_elapsed;
  f2c[i] += d;
  while (f2c[i] < 0) {
    f2c[i] += 12;
  }
  f2c[i] %= 12;
sfx:
  GameAudio_PlaySfx(0x6c, (nuvec_s *)&g_customiserInternal.mtx[i][12], 0, 0);
}

// FUNCTION: LEGOBATMAN 0x00674230
void CustomiserInternal::SignalCyclePart(i32 i, i32 d) {
  if (d == 0) {
    return;
  }
  if (g_unk00a95ff0.time_elapsed - g_unk00ad2a20[i] < g_unk0086ede8[i]) {
    return;
  }
  g_unk00ad2a20[i] = g_unk00a95ff0.time_elapsed;
  if (Customiser_GetSlotState_00610300(i) == 0) {
    if (f6c[i] != 0.0f) {
      return;
    }
    if (f4c[i] >= 11) {
      return;
    }
    if (f6c[i] != 0.0f) {
      return;
    }
    Unk_0060ff90(i, 0);
    i32 c = f40[i];
    if (data->counts[c] == 0) {
      return;
    }
    i32 st = ((u16 *)Unk_0060ff90(i, 0))[c];
    i32 r = NextPiece(st, c, d);
    if (c == 0) {
      ((Ent00673ef0 *)Unk_0060ff90(i, 0))->b3a = 1;
    } else if (c == 1) {
      ((Ent00673ef0 *)Unk_0060ff90(i, 0))->b3a = 0;
    }
    i16 *e = (i16 *)Unk_0060ff90(i, 0);
    e[c] = (i16)r;
    f188[i] = 4.0f;
  } else {
    i32 n;
    for (n = 0; n < f2c[i]; n++) {
      if (((char *)Unk_0060ff90(i, 0))[n + 0x18] == 0) {
        ((char *)Unk_0060ff90(i, 0))[n + 0x18] = ' ';
      }
    }
    char *p = (char *)Unk_0060ff90(i, 0) + f2c[i] + 0x18;
    char ch = *p;
    i32 j;
    for (j = 0; j < 0x26; j++) {
      if ("- ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"[j] == ch) {
        break;
      }
    }
    i32 k;
    if (j < 0x26) {
      k = j;
    } else {
      k = 0;
    }
    k += d;
    while (k < 0) {
      k += 0x26;
    }
    k %= 0x26;
    *p = "- ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"[k];
  }
  GameAudio_PlaySfx(0x42, (nuvec_s *)&g_customiserInternal.mtx[i][12], 0, 0);
}

// GLOBAL: LEGOBATMAN 0x00ad29f4
HubBlipL_vars HubBlipL;
extern i32 GAMEPAD_ACTION;
extern i32 GAMEPAD_DUP;
extern i32 GAMEPAD_DDOWN;
extern i32 GAMEPAD_DLEFT;
extern i32 GAMEPAD_DRIGHT;
extern i32 g_unk0095f778;
extern i32 g_unk0095f77c;

static __inline i32 Unk_Slot00674420(i32 k, i32 solo) {
  if ((!HubFreePlayModel.active[0] || !HubFreePlayModel.active[1]) &&
      solo != 0) {
    return (k + 1) % 2;
  }
  return k;
}

// FUNCTION: LEGOBATMAN 0x00674420
void CustomiserInternal::MenuProcessInput() {
  u32 held = ((u32)GAMEPAD_ACTION);
  HubBlipL.f_0[7] = 0.0f;
  HubBlipL.f_0[6] = 0.0f;
  HubBlipL.f_0[5] = 0.0f;
  HubBlipL.f_0[4] = 0.0f;
  HubBlipL.f_0[3] = 0.0f;
  HubBlipL.f_0[2] = 0.0f;
  HubBlipL.f_0[1] = 0.0f;
  HubBlipL.f_0[0] = 0.0f;
  for (i32 k = 0; k < 2; k++) {
    u32 b = GamePad[k].left_held | GamePad[k].buttons_held;
    u32 a = GamePad[k].left_pressed | GamePad[k].buttons_pressed;
    i32 sl = Unk_Slot00674420(k, swapped);
    if (Customiser_GetSlotState_00610300(sl) == 0) {
      f74[sl] = 0.0f;
    }
    if (HubFreePlayModel.active[k] != 0) {
      if ((a & GAMEPAD_DUP) != 0 || (b & GAMEPAD_DUP) != 0) {
        SignalCyclePart(sl, 1);
      } else if ((a & GAMEPAD_DDOWN) != 0 || (b & GAMEPAD_DDOWN) != 0) {
        SignalCyclePart(sl, -1);
      } else if ((a & GAMEPAD_DLEFT) != 0 || (b & GAMEPAD_DLEFT) != 0) {
        SignalCycleMenu(sl, -1);
      } else if ((a & GAMEPAD_DRIGHT) != 0 || (b & GAMEPAD_DRIGHT) != 0) {
        SignalCycleMenu(sl, 1);
      } else if ((((u32)g_unk0095f778) & GamePad[k].buttons_pressed) != 0) {
        SignalSelectMenu(sl);
      } else if ((held & GamePad[k].buttons_pressed) != 0 &&
                 Customiser_GetSlotState_00610300(sl) == 0 && f6c[sl] == 0.0f) {
        fc8[sl] = 1;
      } else if ((GamePad[k].buttons_pressed & ((u32)g_unk0095f77c)) != 0) {
        if (Customiser_GetSlotState_00610300(sl) == 1) {
          Unk_0060ff20(sl, 0);
        } else {
          fc0[sl] = 1;
        }
        GameAudio_PlaySfx(0x44, (nuvec_s *)&g_customiserInternal.mtx[sl][12], 0,
                          0);
      }
    }
  }
}

struct Pl00674610 {
  char pad0[8];
  char anim[0x58 - 8];
  u16 a58;
  u16 a5a;
  f32 pos[3];
  f32 vel[3];
  char pad74[0x98c - 0x74];
  f32 f98c;
  char pad990[0x9d0 - 0x990];
  i16 f9d0;
  char pad9d2[0x15b0 - 0x9d2];
  i16 f15b0;
};

struct Slot00674610 {
  char pad0[0x190];
  i32 f190;
  char pad194[0x1a0 - 0x194];
  f32 v1a0[4];
  i32 f1b0;
  i32 f1b4;
  f32 f1b8;
};

void FUN_00612090();

#include "../nu2api/numath/nuvec.h"

// FUNCTION: LEGOBATMAN 0x00674610
void CustomiserInternal::TestDriveModeEnter(i32 a) {
  i32 idx = GetCharacterPlayerId(a);
  if (idx < 0) {
    return;
  }
  Unk_0060ff20(a, 2);
  Slot00674610 *s = (Slot00674610 *)((char *)this + a * 0x60);
  s->f190 = ((Pl00674610 *)Player[idx])->f15b0;
  f32 *from = ((Pl00674610 *)Player[idx])->pos;
  NuVec4Set(s->v1a0, from[0], from[1], from[2], 1.0f);
  s->f1b0 = ((Pl00674610 *)Player[idx])->a5a;
  s->f1b8 = 0.0f;
  s->f1b4 = 0;
  FUN_00612090();
  i16 cur = ((Pl00674610 *)Player[idx])->f15b0;
  if (((i16 *)(((char *)data) + 0x84))[a] != cur) {
    i16 *temp17 = (i16 *)(((char *)data) + 0x84);

    if (NewPlayerCharacter((char *)Player[idx], (temp17)[a],
                           ((Pl00674610 *)Player[idx])->f15b0, 0) == 0) {
      TestDriveModeLeave(a, 0);
      return;
    }
  }
  __declspec(align(16)) f32 t[4];
  f32 *g = &g_customiserInternal.mtx[a][12];
  t[0] = g[0];
  t[1] = g[1];
  t[2] = g[2];
  NuVecAddInline(t, &f150[a].x, t);
  *(nuvec_s *)((Pl00674610 *)Player[idx])->pos = *(nuvec_s *)t;
  ((Pl00674610 *)Player[idx])->a5a =
      (u16)(g_customiserInternal.angles[a][1] + 0x8000);
  ((Pl00674610 *)Player[idx])->a58 = ((Pl00674610 *)Player[idx])->a5a;
  *(nuvec_s *)((Pl00674610 *)Player[idx])->vel = *(nuvec_s *)&VuVec_Zero;
  fc0[idx] = 1;
  u16 anim = *(u16 *)(((char *)data) + 0xc2 + a * 0x48);
  ResetAnimPacket((ANIMPACKET_s *)(((Pl00674610 *)Player[idx])->anim),
                  (i16)anim);
  ((Pl00674610 *)Player[idx])->f9d0 = anim;
  ((Pl00674610 *)Player[idx])->f98c = AnimDuration(
      ((Pl00674610 *)Player[idx])->f15b0, (i16)anim, 0.0f, 0.0f, 1);
}
