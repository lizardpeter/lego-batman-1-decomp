// gameapi/unk_00663840.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_00663840_api.h"

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numath_includes_vars.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gamemsg_unk.h"
#include "timer_unk.h"

#include "../batman/players_unk_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/numath/nufloat_unk_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "ai/aisys/AIBugPit_api.h"
#include "apiobject_unk_api.h"
#include "gamemessages_unk_api.h"
#include "gamepads_unk_api.h"
#include "unk_005b6c50_api.h"
#include "utilities_unk_api.h"

// FUNCTION: LEGOBATMAN 0x00663840
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006638e0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006638f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00663840(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk663d70Obj;
struct Unk663e30Ref;
struct Unk663db0Entry {
  union {
    void *key; // 0x0
    Unk663e30Ref *ref; // 0x0
  };
  union {
    char pad[0x34]; // 0x4
    struct {
      u8 pad_4[0x8 - 0x4];
      void *owner; // 0x8
      f32 fc; // 0xc
      f32 radius; // 0x10
      void *special; // 0x14
      u8 pad_18[0x24 - 0x18];
      u8 b24; // 0x24
      char f25; // 0x25
      u8 pad_26[0x2c - 0x26];
      nuvec_s off; // 0x2c
    };
    struct {
      u8 pad_4_[0x8 - 0x4];
      Unk663d70Obj *owner_8; // 0x8
      u8 pad_c[0x24 - 0xc];
      char f24; // 0x24
    };
    struct {
      u8 pad_4__[0x8 - 0x4];
      int f8; // 0x8
    };
  };
};
Unk663db0Entry lbl_00ad2198[4];

#include <string.h>

// FUNCTION: LEGOBATMAN 0x00663910
void FUN_00663910(void) { memset(lbl_00ad2198, 0, 0xe0); }

#include "../nu2api/numath/nufloat.h"

struct nuhspecial_s;
int NuStrCmp(const char *a, const char *b);

struct Unk663930Elem {
  char pad0[4];
  char special[0x1c]; // 0x04
  u16 flags;          // 0x20
  char pad22[6];
};
struct Unk663930Scene {
  char pad0[8];
  u8 count; // 0x08
  char pad9[0x24 - 9];
  Unk663930Elem *elems; // 0x24
};
struct Unk663930Ref {
  char pad0[0x34];
  Unk663930Scene *scene;
};
struct Unk663930Vec {
  u32 x, y, z;
};
struct Unk663930Entry {
  Unk663930Ref *key;   // 0x00
  Unk663930Ref *other; // 0x04
  char pad8[8];
  f32 rangeSqr;     // 0x10
  void *special;    // 0x14
  i32 action0;      // 0x18
  i32 action1;      // 0x1c
  i32 action2;      // 0x20
  u8 b24;           // 0x24
  u8 b25;           // 0x25
  u16 w26;          // 0x26
  u8 b28;           // 0x28
  char pad29[3];    //
  Unk663930Vec off; // 0x2c
};

// FUNCTION: LEGOBATMAN 0x00663930
void Unk_00663930(Unk663930Ref *key, Unk663930Ref *other, const char *name,
                  const char *a0, const char *a1, const char *a2,
                  Unk663930Vec *off, u16 w, f32 range, u8 b) {
#define T ((Unk663930Entry *)lbl_00ad2198)
  for (i32 i = 0; i < 4; i++) {
    if (T[i].key == 0) {
      T[i].key = key;
      if (other != 0) {
        T[i].other = other;
        for (i32 j = 0; j < T[i].other->scene->count; j++)
          T[i].other->scene->elems[j].flags |= 8;
      }
      T[i].b24 = 1;
      T[i].b25 = 0;
      T[i].b28 = b;
      T[i].action0 = ActionFromName(a0);
      T[i].action1 = ActionFromName(a1);
      T[i].action2 = ActionFromName(a2);
      T[i].w26 = w;
      T[i].off = *off;
      T[i].rangeSqr = range * range;
      Unk663930Scene *scene = T[i].key->scene;
      if (NuStrCmp(name, "") != 0) {
        for (i32 j = 0; j < scene->count; j++) {
          if (NuSpecialExistsFn((nuhspecial_s *)scene->elems[j].special) &&
              NuStrCmp(
                  NuSpecialGetName((nuhspecial_s *)scene->elems[j].special),
                  name) == 0) {
            T[i].special = scene->elems[j].special;
            break;
          }
        }
      }
      if (T[i].special == 0)
        T[i].special = scene->elems[0].special;
      return;
    }
  }
#undef T
}

#include "../nu2api/numath/nuvec.h"
#include "../batman/worldinfo_unk.h"
#include "gizobstacle_unk.h"
struct Unk663ad0Obj {
  char pad0[0x5c];
  nuvec_s pos;
  char pad68[0xa8 - 0x68];
  f32 fa8;
  char padac[0x17c - 0xac];
  f32 f17c;
  char pad180[0x188 - 0x180];
  f32 f188;
  char pad18c[0x1dc - 0x18c];
  f32 f1dc;
  char pad1e0[0x259 - 0x1e0];
  u8 b259;
  char pad25a[0x1524 - 0x25a];
  f32 f1524;
};

// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x00a95800
extern char *g_unk00a95800;

// FUNCTION: LEGOBATMAN 0x00663ad0
void FUN_00663ad0(Unk663ad0Obj *obj, f32 scale, f32 intensity) {
  nuvec_s v;
  f32 s;
  u16 a;
  ADDGAMEMSG msg;
  char buf[128];
  v = obj->pos;
  u8 b = obj->b259;
  v.y = obj->f1524 * obj->fa8 + obj->pos.y + (obj->f188 - obj->f17c);
  s = obj->f1dc * 0.05f;
  b &= 7;
  a = (u16)(b << 13);
  v.x = NuSinApprox(
            (u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.5f) / 1.5 * 65536.0) +
            a) *
            s +
        v.x;
  v.y = s * 0.75 *
            NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.174f) /
                                   1.174f * 65536.0) +
                        a) +
        v.y;
  v.z = NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.259f) / 1.259f *
                               65536.0) +
                    a) *
            s +
        v.z;
  NuStrCpy(buf, g_unk00a95800);
  msg = AddGameMsg_Default;
  msg.scale = scale;
  msg.text = buf;
  msg.position = &v;
  msg.alpha =
      (u8)(i32)((NuSinApprox(
                     (u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds,
                                       0.5f) *
                                2.0 * 65536.0)) *
                     24.0 +
                 104.0) *
                intensity);
  msg.flags = 0x1083;
  msg.b4f = 4;
  AddGameMsg((ADDGAMEMSG_s *)&msg);
}

struct Unk663d70Obj {
  char pad0[0x9db];
  u8 b9db;
};

// FUNCTION: LEGOBATMAN 0x00663d70
void FUN_00663d70(void *key) {
  Unk663db0Entry *entries = (Unk663db0Entry *)lbl_00ad2198;
  for (i32 i = 0; i < 4; i++) {
    if (entries[i].key == key) {
      if (entries[i].owner_8 != 0) {
        entries[i].owner_8->b9db = 0xff;
      }
      entries[i].fc = 0.0f;
      entries[i].owner_8 = 0;
      entries[i].key = 0;
      entries[i].b24 = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00663db0
Unk663db0Entry *FUN_00663db0(void *key) {
  i32 i;
  if (key != 0) {
    for (i = 0; i < 4; i++) {
      if (lbl_00ad2198[i].key == key) {
        return &lbl_00ad2198[i];
      }
    }
  }
  return 0;
}


struct GameObject_s;
// FUNCTION: LEGOBATMAN 0x00663df0
Unk663db0Entry *RideObject_FindByObj(GameObject_s *key) {
  i32 i;
  if (key != 0) {
    for (i = 0; i < 4; i++) {
      if (((Unk663db0Entry *)lbl_00ad2198)[i].owner == key) {
        return &lbl_00ad2198[i];
      }
    }
  }
  return 0;
}

struct Unk663e30Id {
  short pad0;
  unsigned short val;
};
struct Unk663e30Node {
  Unk663e30Node *next;
  char pad4[0x20];
  Unk663e30Id *id;
};
struct Unk663e30Mid {
  char pad0[0x24];
  Unk663e30Node *list;
};
struct Unk663e30Ref {
  char pad0[0x34];
  Unk663e30Mid *mid;
};
struct Unk663e30Obj {
  char pad0[0x24a];
  unsigned short id;
};

// FUNCTION: LEGOBATMAN 0x00663e30
Unk663db0Entry *RideObject_FindAvailable(Unk663e30Obj *obj, int flag) {
  int i;
  for (i = 0; i < 4; i++) {
#define E ((Unk663db0Entry *)lbl_00ad2198)[i]
    if (E.ref && E.f24 == 1 && E.f8 == 0) {
      Unk663e30Node *n = E.ref->mid->list;
      if (n) {
        unsigned short id = obj->id;
        do {
          if ((short)id != -1 && id == n->id->val) {
            if (flag == 0 || E.f25 != 0)
              return &lbl_00ad2198[i];
          }
          n = n->next;
        } while (n);
      }
    }
  }
  return 0;
}

struct Unk664920Obj {
  char pad0[0x80];
  nuvec_s pos;
  char pad8c[0x1fc - 0x8c];
  unsigned int flags;
};
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;

struct Obj00663ec0 {
  char pad0[0x5c];
  nuvec_s p5c;
  char pad68[0x80 - 0x68];
  nuvec_s p80;
  char pad8c[0x98c - 0x8c];
  f32 f98c;
  char pad990[0x9bc - 0x990];
  void *f9bc;
  char pad9c0[0x9d9 - 0x9c0];
  u8 b9d9;
  char pad9da;
  char b9db;
  char pad9dc[0x1608 - 0x9dc];
  nuvec_s p1608;
};
extern i32 g_unk00960594;

// FUNCTION: LEGOBATMAN 0x00663ec0
Unk663db0Entry *FUN_00663ec0(Obj00663ec0 *obj, void *key) {
  i32 i = 0;
  Unk663db0Entry *e = (Unk663db0Entry *)lbl_00ad2198;
#define A ((Unk663db0Entry *)lbl_00ad2198)
  for (; (i32)e < (i32)(A + 4); e++, i++) {
    if (e->key != 0 && e->owner == 0 && key == e->key) {
      numtx_s *m;
      obj->b9db = (*(char *)&g_unk00960594);
      obj->f9bc = A[i].key;
      obj->f98c = 0.0f;
      obj->b9d9 = 2;
      m = (numtx_s *)NuSpecialGetDrawMtx((nuhspecial_s *)A[i].special);
      obj->p1608.x = obj->p5c.x = obj->p80.x = A[i].off.x + m->m30;
      obj->p1608.y = obj->p5c.y = obj->p80.y = A[i].off.y + m->m31;
      obj->p1608.z = obj->p5c.z = obj->p80.z = A[i].off.z + m->m32;
      A[i].owner = obj;
      return &A[i];
#undef A
    }
  }
  return 0;
}

struct GIZOBSTACLE_s;
struct GIZMOSYS_s;
struct GIZMO_s;
struct GAMECAMERA_s;
struct AISYS_s;
struct AIAREA_s;
struct ANIMPACKET_s;
struct numtx_s;
struct nuhspecial_s;

struct Unk663fb0Pad {
  char pad0[4];
  u32 f4;
  u32 f8;
};
struct Unk663fb0Ent {
  Unk663e30Ref *ref;
  GIZOBSTACLE_s *obst;
  struct Unk663fb0Obj *owner;
  char pad0c[4];
  f32 radius;
  void *special;
  i32 anim18;
  i32 anim1c;
  i32 anim20;
  u8 b24;
  u8 b25;
  i16 rot26;
  u8 b28;
  char pad29[3];
  nuvec_s off;
  char pad38[0x38 - 0x38];
};
struct Unk663fb0Obj {
  char pad0[0x5c];
  nuvec_s p5c;
  char pad68[0x80 - 0x68];
  nuvec_s pos;
  char pad8c[0xa8 - 0x8c];
  f32 fa8;
  char padac[0x1fc - 0xac];
  u32 flags1fc;
  char pad200[0x24c - 0x200];
  i8 b24c;
  char pad24d[0x98c - 0x24d];
  f32 f98c;
  char pad990[0x9bc - 0x990];
  void *f9bc;
  char pad9c0[0x9d0 - 0x9c0];
  i16 s9d0;
  char pad9d2[0x9d9 - 0x9d2];
  u8 b9d9;
  char pad9da;
  i8 b9db;
  char pad9dc[0x1098 - 0x9dc];
  char mtx1098[0x30];
  nuvec_s p10c8;
  char pad10d4[0x112c - 0x10d4];
  Unk663fb0Pad *pad;
  char pad1130[0x1418 - 0x1130];
  u32 flags1418;
  char pad141c[0x1524 - 0x141c];
  f32 f1524;
  f32 f1528;
  char pad152c[0x15b0 - 0x152c];
  i16 s15b0;
  char pad15b2[0x15c2 - 0x15b2];
  u8 b15c2;
};

// GLOBAL: LEGOBATMAN 0x00ad2278
f32 g_unk00ad2278[2];
// GLOBAL: LEGOBATMAN 0x00ad2280
i32 g_unk00ad2280;
struct GameObject_s;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x0095f728
extern i32 GAMEPAD_JUMP;
// GLOBAL: LEGOBATMAN 0x0095f734
extern i32 GAMEPAD_TAG;
// GLOBAL: LEGOBATMAN 0x00960e54
extern i32 g_unk00960e54;
// GLOBAL: LEGOBATMAN 0x00967c44
f32 g_unk00967c44 = 0.4f;
// GLOBAL: LEGOBATMAN 0x00967c48
f32 g_unk00967c48 = 0.7f;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
struct WORLDINFO_s;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;

f32 SeekValF(f32 current, f32 target, f32 rate);
f32 SeekLinearF(f32 current, f32 target, f32 rate);
void GizObstacle_StopLooping(GIZOBSTACLE_s *obstacle, i32 flag);
void GizObstacle_JumpToStart(GIZOBSTACLE_s *obstacle);
void GizObstacle_SetTechnoControlled(GIZOBSTACLE_s *obstacle, f32 amount);
void Hint_SetComplete(i32 id);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
void FUN_00663ad0_4(Unk663fb0Obj *obj, f32 scale, f32 intensity,
                    const char *text);

// FUNCTION: LEGOBATMAN 0x00663fb0
void FUN_00663fb0(void *unused, Unk663fb0Obj *obj) {
  Unk663fb0Ent *e;
  nuvec_s tgt;
  numtx_s *dm;
  if (*(i32 *)(char *)&g_unk00960594 == -1) {
    return;
  }
  if (obj->b9db == *(i32 *)(char *)&g_unk00960594) {
    e = (Unk663fb0Ent *)FUN_00663db0(obj->f9bc);
    if (e == 0) {
      return;
    }
    dm = (numtx_s *)NuSpecialGetDrawMtx((nuhspecial_s *)e->special);
    NuVecAdd(&tgt, (nuvec_s *)&dm->m30, &e->off);
    obj->b15c2 = 5;
    EvalAnim((nuhspecial_s *)e->special,
             ((nuinstanim_s *)NuSpecialGetInstAnim((nuhspecial_s *)e->special))
                 ->ltime,
             (numtx_s *)obj->mtx1098, 1);
    NuMtxPreRotateY((numtx_s *)obj->mtx1098, e->rot26);
    if (obj->b9d9 != 1 && obj->b9d9 != 0) {
      SeekVec(&obj->pos, &obj->pos, &tgt, 100.0f);
    } else {
      obj->pos.x = SeekValF(obj->pos.x, tgt.x, 10.0f);
      obj->pos.y = SeekValF(obj->pos.y, tgt.y, 100.0f);
      obj->pos.z = SeekValF(obj->pos.z, tgt.z, 10.0f);
    }
    obj->p10c8 = obj->pos;
    obj->p5c = obj->pos;
    obj->p5c.y = obj->pos.y - (obj->f1528 + obj->f1524) * obj->fa8 * 0.5;
    switch (obj->b9d9) {
    case 0: {
      f32 t;
      ResetAnimPacket((ANIMPACKET_s *)((char *)obj + 8), e->anim1c);
      obj->s9d0 = (i16)e->anim1c;
      t = AnimDuration(obj->s15b0, e->anim1c, 0.0f, 0.0f, 1);
      obj->f98c = t;
      if (t <= 0.0f) {
        obj->f98c = 0.5f;
      }
      obj->b9d9 = 1;
      return;
    }
    case 1: {
      f32 t;
      if (obj->b24c == 0 || obj->b24c == 1) {
        g_unk00ad2278[obj->b24c] = 0.0f;
      }
      t = obj->f98c - FRAMETIME;
      obj->f98c = t;
      if (t <= 0.0f) {
        obj->b9d9 = 2;
      }
      return;
    }
    case 2: {
      GameObject_s *other;
      GameObject_s *pa;
      i32 ang;
      f32 sh;
      Unk663e30Node *n;
      i32 found;
      i32 inArea;
      obj->flags1418 |= 0x1000000;
      if (obj->s9d0 != e->anim18) {
        ResetAnimPacket((ANIMPACKET_s *)((char *)obj + 8), e->anim18);
        obj->s9d0 = (i16)e->anim18;
      }
      if ((obj->flags1fc & 0x80) == 0) {
        return;
      }
      if (e->obst != 0 && e->obst->p34->f18 != 2) {
        GizObstacle_StopLooping((GIZOBSTACLE_s *)e->obst, 1);
        return;
      }
      found = 1;
      inArea = 0;
      pa = ((GameObject_s *)player);
      if (pa != 0 && ((GameObject_s *)player2) != 0) {
        g_unk00ad2280 = 1;
        other = ((GameObject_s *)player2);
        if (e->owner != (Unk663fb0Obj *)pa) {
          other = pa;
        }
        n = e->ref->mid->list;
        if (n != 0) {
          do {
            if ((i16)other->id != -1 && other->id == n->id->val) {
              found = 1;
              g_unk00ad2280 = 0;
              break;
            }
            found = 0;
            n = n->next;
          } while (n != 0);
        }
        {
          char *area = (char *)AISysFindArea(
              ((WORLDINFO_s *)WORLD)->aiSys2bf8, (char *)e->ref);
          if (area != 0 && *(char **)(area + 0x38) != 0) {
            i32 idx = (area - *(char **)(*(char **)(area + 0x38) + 0x244)) >> 6;
            if (((i64)(1 << idx) & other->mask) != 0) {
              inArea = 1;
            }
          }
        }
      }
      if (((obj->pad->f4 & ((u32)GAMEPAD_JUMP)) != 0 && found != 0) ||
          inArea != 0) {
        if (g_unk00ad2278[obj->b24c] < 0.0f) {
          g_unk00ad2278[obj->b24c] = 0.0f;
        }
        Hint_SetComplete(g_unk00960e54);
        PlaySfxById(0x9f, &obj->pos);
        g_unk00ad2278[obj->b24c] =
            SeekLinearF(g_unk00ad2278[obj->b24c], 1.0f, FRAMETIME * 2.5);
        GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->f9bc,
                                        g_unk00ad2278[obj->b24c]);
        ang = (i32)(NuFmax(g_unk00967c44, g_unk00ad2278[obj->b24c]) * 16384.0 +
                    49152.0);
        ConstantRumble((GameObject_s *)obj, NuSinApprox(ang + 0x4000), 0.0f);
        ang = (i32)(NuFmax(g_unk00967c48, g_unk00ad2278[obj->b24c]) * 16384.0 +
                    32768.0);
        sh = NuSinApprox(ang + 0x4000);
        GameCam_NewShake(GameCam, sh + 1.0, 1.0f, 1.0f);
      } else {
        if ((obj->pad->f8 & ((u32)GAMEPAD_TAG)) != 0) {
          obj->b9d9 = 3;
        }
        g_unk00ad2278[obj->b24c] =
            SeekLinearF(g_unk00ad2278[obj->b24c], -1.0f, FRAMETIME * 2.5);
        GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->f9bc,
                                        g_unk00ad2278[obj->b24c]);
        ConstantRumble((GameObject_s *)obj, g_unk00967c44, 0.0f);
        ang = (i32)(NuFmax(g_unk00967c48, g_unk00ad2278[obj->b24c]) * 16384.0 +
                    32768.0);
        sh = NuSinApprox(ang + 0x4000);
        GameCam_NewShake(GameCam, sh + 1.0, 1.0f, 1.0f);
      }
      if (e->b28 != 0 &&
          GizmoGetOutput(
              ((WORLDINFO_s *)WORLD)->gizmoSys2b0c,
              GizmoFindByData(((WORLDINFO_s *)WORLD)->gizmoSys2b0c,
                              obstacle_gizmotype_id, e->ref),
              0, 1) != 0) {
        obj->b9d9 = 3;
      }
      return;
    }
    case 3: {
      f32 t;
      obj->flags1418 &= ~0x1000000;
      if (obj->s9d0 != e->anim20) {
        ResetAnimPacket((ANIMPACKET_s *)((char *)obj + 8), e->anim20);
        t = AnimDuration(obj->s15b0, e->anim20, 0.0f, 0.0f, 1);
        obj->f98c = t;
        if (t <= 0.0f) {
          obj->f98c = 0.5f;
        }
        obj->s9d0 = (i16)e->anim20;
      }
      if ((obj->flags1fc & 0x80) != 0 &&
          GizmoGetOutput(
              ((WORLDINFO_s *)WORLD)->gizmoSys2b0c,
              GizmoFindByData(((WORLDINFO_s *)WORLD)->gizmoSys2b0c,
                              obstacle_gizmotype_id, obj->f9bc),
              0, 1) == 0) {
        g_unk00ad2278[obj->b24c] =
            SeekLinearF(g_unk00ad2278[obj->b24c], -1.0f, FRAMETIME * 2.5);
        GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->f9bc,
                                        g_unk00ad2278[obj->b24c]);
      }
      t = obj->f98c - FRAMETIME;
      obj->f98c = t;
      if (t <= 0.0f) {
        obj->f98c = 0.0f;
        obj->b9db = -1;
        e->owner = 0;
        if ((obj->flags1fc & 0x80) != 0) {
          if (GizmoGetOutput(
                  ((WORLDINFO_s *)WORLD)->gizmoSys2b0c,
                  GizmoFindByData(((WORLDINFO_s *)WORLD)->gizmoSys2b0c,
                                  obstacle_gizmotype_id, obj->f9bc),
                  0, 1) != 0) {
            e->b25 = 0;
          } else if (e->obst != 0) {
            GizObstacle_StopLooping((GIZOBSTACLE_s *)e->obst, 0);
            GizObstacle_JumpToStart((GIZOBSTACLE_s *)e->obst);
            GizObstacle_PlayForwards((GIZOBSTACLE_s *)e->obst);
          }
        }
        obj->p5c = tgt;
        obj->pos = tgt;
      }
      return;
    }
    }
  } else if (obj->b9db == -1) {
    nuvec_s dd;
    f32 d;
    Unk663fb0Ent *e =
        (Unk663fb0Ent *)RideObject_FindAvailable((Unk663e30Obj *)obj, 1);
    if ((obj->flags1fc & 0x80) == 0 || e == 0) {
      return;
    }
    dm = (numtx_s *)NuSpecialGetDrawMtx((nuhspecial_s *)e->special);
    tgt.x = e->off.x + dm->m30;
    tgt.y = e->off.y + dm->m31;
    tgt.z = e->off.z + dm->m32;
    d = NuVecDistSqr(&tgt, &obj->pos, &dd);
    if (!(d < e->radius)) {
      return;
    }
    if ((obj->pad->f8 & ((u32)GAMEPAD_TAG)) != 0) {
      obj->b9db = (*(char *)&g_unk00960594);
      obj->f9bc = e->ref;
      obj->f98c = 0.0f;
      obj->b9d9 = 0;
      e->owner = obj;
      return;
    }
    if (MiniCutCam == 0) {
      ((void (*)(Unk663fb0Obj *, f32, f32, const char *))FUN_00663ad0)(
          obj, 0.75f, 1.0f, "[T]");
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00664920
int FUN_00664920(void *unused, Unk663e30Obj *o) {
  Unk664920Obj *obj = (Unk664920Obj *)o;
  f32 d;
  Unk663db0Entry *e = (Unk663db0Entry *)RideObject_FindAvailable(o, 1);
  if ((obj->flags & 0x80) && e && MiniCutCam == 0) {
    numtx_s *m =
        (numtx_s *)NuSpecialGetDrawMtx((nuhspecial_s *)e->special);
    nuvec_s v;
    nuvec_s dd;
    v.x = m->m30 + e->off.x;
    v.y = m->m31 + e->off.y;
    v.z = m->m32 + e->off.z;
    d = NuVecDistSqr(&v, &obj->pos, &dd);
    if (d < e->radius) {
      return 1;
    }
  }
  return 0;
}
