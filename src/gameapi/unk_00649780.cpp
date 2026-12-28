// gameapi/unk_00649780.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_00649780_api.h"

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/numath_includes_vars.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

#include "../batman/players_unk_api.h"
#include "../batman/unk_005be5b0_api.h"
#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nu3d/nu3d_pc_includes_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "../nu2api/nusound/nusound3_include_unk_api.h"
#include "apiobject_unk_api.h"
#include "edtools/edfile_unk_api.h"
#include "gamepads_unk_api.h"
#include "gameliball_api.h"
#include "terrain_unk_api.h"
#include "unk_005cf5c0_api.h"
#include "unk_005cf5c0_vars.h"
#include "utilities_unk_api.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00649850
static void NuVecZeroInline(f32 *v);

// FUNCTION: LEGOBATMAN 0x00649780
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006497a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00649840
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00649860
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00649780(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's TightRope file (TightRopes_Load ..
// TightRopes_RegisterGizmo 0x64ac10); callbacks named by their
// RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "utilities_unk_vars.h"
#include "nurnd_vertex3d.h"
#include <stddef.h>
#include <stdlib.h>

typedef struct TIGHTROPE_s {
  nuvec_s position; // 0x00
  nuvec_s end;      // 0x0c
  nuvec_s v18;      // 0x18
  nuvec_s v24;      // 0x24
  nuvec_s dir;      // 0x30
  char name[0x10];  // 0x3c
  u16 s4c;          // 0x4c
  u16 s4e;          // 0x4e
  u16 s50;          // 0x50
  u16 s52;          // 0x52
  u8 b54;           // 0x54
  u8 b55;           // 0x55
  i8 b56;           // 0x56
  u8 pad57;
  f32 length;     // 0x58
  u16 angle;      // 0x5c
  u8 visible : 1; // 0x5e
  u8 active : 1;  // 0x5e bit 1
  u8 steep : 1;   // 0x5e bit 2
  u8 users;       // 0x5f
  f32 appear;     // 0x60
} TIGHTROPE;

typedef struct TIGHTROPEPROGRESS_s {
  u32 active[1];  // 0x00
  u32 visible[1]; // 0x04
} TIGHTROPEPROGRESS;

// GLOBAL: LEGOBATMAN 0x009604ec
extern i32 g_unk009604ec; // tightrope special moves
// GLOBAL: LEGOBATMAN 0x009604f0
extern i32 g_unk009604f0;
// GLOBAL: LEGOBATMAN 0x009604f4
extern i32 g_unk009604f4;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void PlaySfx(char *name, nuvec_s *position);
void AddLevelSfxFromName(char *sfx_name, i32 *sfx_ids, i32 *sfx_count,
                         i32 max_sfx);
extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" void EdFileRead(void *buf, i32 len);

// FUNCTION: LEGOBATMAN 0x00649880
i32 TightRopes_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->tightrope_count == 0) {
    i32 version = EdFileReadInt();
    world->tightrope_count = EdFileReadInt();
    for (i32 i = 0; i < world->tightrope_count; i++) {
      EdFileRead(world->tightropes[i].name, 0x10);
      EdFileReadNuVec(&world->tightropes[i].position);
      EdFileReadNuVec(&world->tightropes[i].end);
      if (version >= 4) {
        EdFileReadNuVec(&world->tightropes[i].v18);
        EdFileReadNuVec(&world->tightropes[i].v24);
      } else {
        NuVecZeroInline((f32 *)&world->tightropes[i].v18);
        NuVecZeroInline((f32 *)&world->tightropes[i].v24);
      }
      if (version >= 2) {
        world->tightropes[i].s4c = EdFileReadUnsignedShort();
        world->tightropes[i].s4e = EdFileReadUnsignedShort();
        world->tightropes[i].s50 = EdFileReadUnsignedShort();
        world->tightropes[i].s52 = EdFileReadUnsignedShort();
        world->tightropes[i].b54 = EdFileReadUnsignedChar();
        world->tightropes[i].b55 = EdFileReadUnsignedChar();
        if (version >= 3)
          world->tightropes[i].b56 = EdFileReadChar();
      }
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006499d0
void *TightRopes_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->tightropes = NULL;
  world->tightrope_count = 0;
  if (world->current_level->max_tightropes > 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->tightropes = (TIGHTROPE *)world->buf104.void_ptr;
    world->buf104.addr +=
        world->current_level->max_tightropes * sizeof(TIGHTROPE);
  }
  return world->tightropes;
}

// FUNCTION: LEGOBATMAN 0x00649a20
static void TightRope_Reset(TIGHTROPE *rope) {
  NuVecSub(&rope->dir, &rope->end, &rope->position);
  rope->angle = NuAtan2D(rope->dir.x, rope->dir.z);
  f32 len = NuVecMag(&rope->dir);
  rope->length = len;
  NuVecScale(&rope->dir, &rope->dir, 1.0f / len);
  rope->visible = 1;
  rope->active = 1;
  rope->appear = 0.0f;
  rope->users = 0;
  if (NuFabs(rope->dir.y) > 0.3f)
    rope->steep = 1;
  else
    rope->steep = 0;
}

// FUNCTION: LEGOBATMAN 0x00649ac0
void TightRope_Release(GameObject_s *obj) {
  if (obj->b9db != -1 &&
      (obj->b9db == g_unk009604ec || obj->b9db == g_unk009604f0 ||
       obj->b9db == g_unk009604f4)) {
    if (obj->techno != NULL && ((TIGHTROPE *)obj->techno)->users > 0)
      ((TIGHTROPE *)obj->techno)->users--;
  }
}

// FUNCTION: LEGOBATMAN 0x00649b00
void TightRopes_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL)
    return;
  TIGHTROPE *rope = world->tightropes;
  if (rope == NULL)
    return;
  TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
  for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
    TightRope_Reset(rope);
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      rope->visible = (progress->visible[word] & bit) != 0;
      rope->active = (progress->active[word] & bit) != 0;
    }
  }
}

struct Unk649b90World {
  char pad0[0x51cc];
  char *ropes;
  i32 rope_count;
};

// FUNCTION: LEGOBATMAN 0x00649b90
char *FUN_00649b90(void *pos, Unk649b90World *world, i32 *out_j, f32 *out_d) {
  f32 best_d = 1e9f;
  char *rope = world->ropes;
  char *best = 0;
  i32 best_j = -1;
  for (i32 i = 0; i < world->rope_count; i++, rope += 0x64) {
    for (i32 j = 0; j < 2; j++) {
      f32 d = NuVecDistSqr((nuvec_s *)pos, (nuvec_s *)(rope + j * 0xc), 0);
      if (d < best_d) {
        best_d = d;
        best = rope;
        best_j = j;
      }
    }
  }
  if (out_j != 0) {
    *out_j = best_j;
  }
  if (out_d != 0) {
    *out_d = best_d;
  }
  return best;
}

// FUNCTION: LEGOBATMAN 0x00649c50
TIGHTROPE *FUN_00649c50(char *o, WORLDINFO_s *world, nuvec_s *position) {
  TIGHTROPE *rope = world->tightropes;
  f32 width = (f32)(((GameObject_s *)o)->radius * 3.0);
  nuvec_s origin = ((GameObject_s *)o)->v80;
  nuvec_s offset;
  for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
    if (!rope->visible || !rope->active)
      continue;
    if (rope->appear > 0.0f)
      continue;
    offset.x = origin.x - rope->position.x;
    offset.z = origin.z - rope->position.z;
    NuVecRotateY(&offset, &offset, -rope->angle);
    if (offset.z >= -0.04f && offset.z <= rope->length + (f64)0.04f &&
        offset.x >= -width && width >= offset.x) {
      offset.x = 0.0f;
      offset.y = (rope->end.y - rope->position.y) * (offset.z / rope->length) +
                 rope->position.y;
      f32 delta = offset.y - origin.y;
      f32 distance;
      *(i32 *)&distance = *(i32 *)&delta & 0x7fffffff;
      if (distance < ((GameObject_s *)o)->height) {
        if (position != NULL) {
          f32 margin =
              (*(u32 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x13c) &
               0x10000000) != 0
                  ? ((GameObject_s *)o)->height
                  : ((GameObject_s *)o)->radius;
          if (offset.z > rope->length - margin)
            offset.z = rope->length - margin;
          else if (margin > offset.z)
            offset.z = margin;
          NuVecRotateY(position, &offset, rope->angle);
          position->x += rope->position.x;
          position->z += rope->position.z;
        }
        return rope;
      }
    }
  }
  return NULL;
}

static NUMTL *g_unk00ad11d4;

// FUNCTION: LEGOBATMAN 0x00649e40
void FUN_00649e40(void *a, u32 *cursor, i32 *c) {
  g_unk00ad11d4 = 0;
  if (a != 0) {
    *cursor = (*cursor + 15) & ~15;
    i32 tex = NuTexRead((char *)a, (variptr_u *)cursor, *(variptr_u *)c);
    if (tex == 0) {
      g_unk00ad11d4 = 0;
      return;
    }
    g_unk00ad11d4 = NuMtlCreate3D(1);
    g_unk00ad11d4->opacity = 1.0f;
    g_unk00ad11d4->attribs.word =
        (g_unk00ad11d4->attribs.word & 0xfffe20d0) | 0x22010;
    g_unk00ad11d4->tex_id = (i16)tex;
    NuMtlUpdate(g_unk00ad11d4);
  }
}

struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

// FUNCTION: LEGOBATMAN 0x00649ec0
i32 FUN_00649ec0(void) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  TIGHTROPE *rope = world->tightropes;
  if (rope == 0)
    return 0;
  i32 i;
  for (i = 0; i < 2; i++) {
    GameObject_s *obj = Player[i];
    if (obj != 0 && (obj->flags1fc & 0x1000) && (obj->flags1fc & 0x80) &&
        (obj->b9db == g_unk009604ec || obj->b9db == g_unk009604f0 ||
         obj->b9db == g_unk009604f4))
      return 1;
  }
  for (i = 0; i < world->tightrope_count; i++, rope++) {
    for (i32 j = 0; j < 2; j++) {
      if (rope->active) {
        if (Player[j] != 0 && (Player[j]->flags1fc & 0x1000) &&
            (Player[j]->flags1fc & 0x80) && Player[j]->b257 == 0 &&
            (NuVecDistSqr(&rope->position, &Player[j]->v80, 0) < 2.25f ||
             NuVecDistSqr(&rope->end, &Player[j]->v80, 0) < 2.25f))
          return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0064a000
void TightRopes_EarlyUpdate(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TIGHTROPE *rope = world->tightropes;
  if (rope == NULL)
    return;
  for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
    if (rope->active && rope->appear > 0.0f) {
      rope->appear = rope->appear - FRAMETIME * 1.5;
      if (rope->appear < 0.0f)
        rope->appear = 0.0f;
    }
  }
}

struct Unk64a130Char {
  char pad0[0x13c];
  u32 flags13c; // 0x13c
};
struct Unk64a130CharData {
  char pad0[0x24];
  Unk64a130Char *character; // 0x24
};
struct Unk64a070Obj {
  char pad0[0x54];
  Unk64a130CharData *cdata; // 0x54
  char pad58[0x190 - 0x58];
  nuvec_s upper_position; // 0x190
  nuvec_s lower_position; // 0x19c
  char pad1a8[0x1fc - 0x1a8];
  u32 f1fc;
  char pad1[0x257 - 0x200];
  u8 b257;
  char pad2[0x9bc - 0x258];
  TIGHTROPE *rope; // 0x9bc
  char pad3[0x9d0 - 0x9c0];
  i16 s9d0; // 0x9d0
  char pad9d2[0x9db - 0x9d2];
  char b9db;
  char pad4[0x1648 - 0x9dc];
};
struct Unk64a070World {
  char pad0[0x51cc];
  TIGHTROPE *ropes;
  i32 count;
};
extern i32 HIGHGAMEOBJECT;

// FUNCTION: LEGOBATMAN 0x0064a070
void TightRopes_LateUpdate(Unk64a070World *w, void *, f32) {
  TIGHTROPE *rope = w->ropes;
  if (rope == NULL)
    return;
  for (i32 i = 0; i < w->count; i++, rope++) {
    rope->users = 0;
    if (rope->active) {
      Unk64a070Obj *o = (Unk64a070Obj *)Obj;
      for (i32 j = 0; j < HIGHGAMEOBJECT; j++, o++) {
        if ((o->f1fc & 1) && (o->f1fc & 0x1000) && o->b257 == 0 &&
            o->b9db != -1 &&
            (o->b9db == g_unk009604ec || o->b9db == g_unk009604f0 ||
             o->b9db == g_unk009604f4) &&
            o->rope == rope) {
          rope->users += 1;
        }
      }
    }
  }
}

// Tightrope drawing (TightRopes_Draw): endpoint models, a camera-facing ribbon
// through the characters hanging on each rope.
struct nuhspecial_s;
struct numtx_s;
#include "../nu2api/numath/numtx.h"
struct Unk64a130World {
  char pad0[0x51cc];
  TIGHTROPE *ropes;
  i32 count;
};
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00966a74
unsigned short g_unk00966a78_Default = 65535;
// GLOBAL: LEGOBATMAN 0x00966a78
u16 *g_unk00966a78 = (u16 *)&g_unk00966a78_Default;
// GLOBAL: LEGOBATMAN 0x00966a7c
f32 g_unk00966a7c = 0.004f;
// GLOBAL: LEGOBATMAN 0x0096661c
i32 g_unk0096661c = -1;
// GLOBAL: LEGOBATMAN 0x00969604
nuvec_s g_unk00969604 = {0.0f, 1.0f, 0.0f};
// GLOBAL: LEGOBATMAN 0x009696f0
extern numtx_s numtx_identity;
// GLOBAL: LEGOBATMAN 0x00961a88
extern i16 g_unk00961a88;
void MtxCalcCheapFaceY(f32 *m, f32 *pos);

// FUNCTION: LEGOBATMAN 0x0064a130
void TightRopes_Draw(Unk64a130World *world, void *, f32) {
  NURND_VERTEX3D strip[132];
  NURND_VERTEX3D line[66];
  nuvec_s *pos[64];
  f32 dist[64];
  numtx_s mtx;

  nuvec_s d, h;
  i32 k;
  i32 idx;
  TIGHTROPE *rope = world->ropes;
  if (rope == NULL)
    return;
  for (idx = 0; idx < 66; idx++)
    line[idx].colour = 0xffffffff;
  for (i32 i = 0; i < world->count; i++, rope++) {
    for (k = 0; k < 2; k++) {
      if (rope->visible || (rope->b56 != 0 && k < 1)) {
        i32 id =
            (i16)((&rope->b54)[k] != 0 ? g_unk00966a78[1] : g_unk00966a78[0]);
        if (id != -1) {
          if (*((char *)WORLD->lev_objs + id * 16 + 0xe) != 0) {
            NuMtxSetRotationX((numtx_s *)&mtx, (&rope->s4c)[k]);
            NuMtxRotateY((numtx_s *)&mtx, (&rope->s50)[k]);
            NuMtxTranslate((numtx_s *)&mtx, &(&rope->position)[k]);
            NuSpecialDrawAt((nuhspecial_s *)((char *)WORLD->lev_objs + id * 16),
                            (numtx_s *)&mtx);
          }
        }
      }
    }
    if (!(rope->active && rope->visible))
      continue;
    i32 n = 0;
    if (g_unk009604ec != -1) {
      Unk64a070Obj *o = (Unk64a070Obj *)Obj;
      for (idx = 0; idx < HIGHGAMEOBJECT; idx++, o++) {
        if ((o->f1fc & 1) && (o->f1fc & 0x1000) &&
            (o->b9db == g_unk009604ec ||
             (g_unk009604f0 != -1 && o->b9db == g_unk009604f0) ||
             (g_unk009604f4 != -1 && o->b9db == g_unk009604f4)) &&
            (g_unk00961a88 == -1 || o->s9d0 != g_unk00961a88) &&
            (LEGOACT_FALL == -1 || o->s9d0 != LEGOACT_FALL) &&
            o->rope == rope) {
          pos[n] = (o->cdata->character->flags13c & 0x80000) || o->rope->steep
                       ? &o->lower_position
                       : &o->upper_position;
          dist[n] = NuVecDist(pos[n], &rope->position, NULL);
          n++;
          if (n == 64)
            break;
        }
      }
    }
    if (n > 1) {
      for (i32 pass = 0; pass < n - 1; pass++) {
        for (i32 k = 0; k < n - 1; k++) {
          if (dist[k] > dist[k + 1]) {
            nuvec_s *tp = pos[k];
            f32 td = dist[k];
            pos[k] = pos[k + 1];
            pos[k + 1] = tp;
            dist[k] = dist[k + 1];
            dist[k + 1] = td;
          }
        }
      }
    }
    NuVecSub(&d, &rope->end, &rope->position);
    f32 u = 0.0f;
    f32 step = NuVecMag(&d) / 0.1f;
    NuVecScale(&h, &d, 0.5f);
    NuVecNorm(&h, &h);
    MtxCalcCheapFaceY(&mtx.m00, (f32 *)&h);
    NuVecMtxTransform(&h, &g_unk00969604, (numtx_s *)&mtx);
    NuVecNorm(&h, &h);
    NuVecScale(&d, &h, g_unk00966a7c);

    NuVecAdd(&strip[0].position, &(&rope->position)[rope->appear > 0.0 ? 1 : 0], &d);
    strip[0].normal.x = 0.0f;
    strip[0].normal.y = 0.0f;
    strip[0].normal.z = -1.0f;
    strip[0].colour = 0xffffffff;
    strip[0].u = strip[0].v = 0.0f;
    NuVecSub(&strip[1].position, &(&rope->position)[rope->appear > 0.0 ? 1 : 0], &d);
    strip[1].normal.x = 0.0f;
    strip[1].normal.y = 0.0f;
    strip[1].normal.z = -1.0f;
    strip[1].colour = 0xffffffff;
    strip[1].u = 0.0f;
    strip[1].v = 1.0f;
    idx = 2;
    for (k = 0; k < n; k++) {
      u += step;
      NuVecAdd(&strip[idx].position, pos[k], &d);
      strip[idx].normal.x = 0.0f;
      strip[idx].normal.y = 0.0f;
      strip[idx].normal.z = -1.0f;
      strip[idx].u = u;
      strip[idx].v = 0.0f;
      strip[idx].colour = 0xffffffff;
      idx++;
      NuVecSub(&strip[idx].position, pos[k], &d);
      strip[idx].normal.x = 0.0f;
      strip[idx].normal.y = 0.0f;
      strip[idx].normal.z = -1.0f;
      strip[idx].u = u;
      strip[idx].v = 1.0f;
      strip[idx].colour = 0xffffffff;
      idx++;
    }
    u += step;
    if (rope->appear > 0.0) {
      NuVecSub(&h, &rope->position, &rope->end);
      step = 1.0f - rope->appear;
      NuVecAddScale(&h, &rope->end, &h, step);

      NuVecAdd(&strip[idx].position, &h, &d);
      NuVecSub(&strip[idx + 1].position, &h, &d);
      AddVariableShotDebrisEffect(
          *(i32 *)(*(char **)&WORLD->game_debris_sys_138->entries + g_unk0096661c * 0x14),
          (nuvec_s *)&h, 8, 0, 0);
    } else {
      NuVecAdd(&strip[idx].position, &rope->end, &d);
      NuVecSub(&strip[idx + 1].position, &rope->end, &d);
    }
    strip[idx].normal.x = 0.0f;
    strip[idx].normal.y = 0.0f;
    strip[idx].normal.z = -1.0f;
    strip[idx].colour = 0xffffffff;
    strip[idx].u = u;
    strip[idx].v = 0.0f;
    idx++;
    strip[idx].normal.x = 0.0f;
    strip[idx].normal.y = 0.0f;
    strip[idx].normal.z = -1.0f;
    strip[idx].colour = 0xffffffff;
    strip[idx].u = u;
    strip[idx].v = 1.0f;
    // The line rope of LEGO Star Wars TCS, compiled out here: only its colour
    // loop above and the stack space of `line` are left in the original.
    if (0) {
      line[0].position = rope->position;
      for (k = 0; k < n; k++)
        line[k + 1].position = *pos[k];
      line[n + 1].position = rope->end;
      for (k = 0; k <= n; k++)
        NuRndrLine3d((RndrVtx3d_s *)&line[k], (numtl_s *)g_unk00ad11d4, NULL);
    }
    NuRndrTriStrip3dClip((NURND_VERTEX3D *)strip, n * 2 + 4, &numtx_identity,
                         g_unk00ad11d4);
  }
}

// FUNCTION: LEGOBATMAN 0x0064a9d0
void TightRope_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL && gizmo->object != NULL) {
    TIGHTROPE *rope = (TIGHTROPE *)gizmo->object;
    rope->active = active != 0;
    if (active) {
      rope->appear = 1.0f;
      PlaySfx("TightRope_App", &rope->position);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0064aa10
void TightRope_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((TIGHTROPE *)gizmo->object)->visible = visible != 0;
}

// FUNCTION: LEGOBATMAN 0x0064aa30
i32 TightRopes_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_tightropes;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0064aa50
void TightRopes_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                          void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->tightrope_count; i++) {
    if (NuStrLen(world->tightropes[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->tightropes[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0064aac0
char *TightRope_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((TIGHTROPE *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x0064aae0
i32 TightRope_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  TIGHTROPE *rope = (TIGHTROPE *)gizmo->object;
  if (rope->visible && rope->active)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0064ab00
char *TightRope_GetOutputName(GIZMO *gizmo, i32 output) { return "Active"; }

// FUNCTION: LEGOBATMAN 0x0064ab10
i32 TightRope_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x0064ab20
void *TightRopes_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(TIGHTROPEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x0064ab40
void TightRopes_ClearProgress(void *world, void *progress_ptr) {
  TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x0064ab60
void TightRopes_StoreProgress(void *world_ptr, void *unused,
                              void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  TightRopes_ClearProgress(NULL, progress);
  if (world != NULL && world->tightropes != NULL) {
    TIGHTROPE *rope = world->tightropes;
    for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!rope->visible)
        progress->visible[word] &= ~bit;
      if (!rope->active)
        progress->active[word] &= ~bit;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0064abe0
void TightRopes_AddLevelSfx(void *world_ptr, void *unused, i32 *sfx_ids,
                            i32 *sfx_count, i32 max_sfx) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->tightrope_count != 0)
    AddLevelSfxFromName("TightRope_App", sfx_ids, sfx_count, max_sfx);
}

// FUNCTION: LEGOBATMAN 0x0064ac10
ADDGIZMOTYPE *TightRopes_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00966b30
  static char *name = "TightRope";
  // GLOBAL: LEGOBATMAN 0x00ad11d8
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(TIGHTROPEPROGRESS);
  addtype.fns.get_max_gizmos_fn = TightRopes_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = TightRopes_AddGizmos;
  addtype.fns.early_update_fn = TightRopes_EarlyUpdate;
  addtype.fns.late_update_fn =
      (void (*)(void *, void *, f32))TightRopes_LateUpdate;
  addtype.fns.draw_fn = (void (*)(void *, void *, f32))TightRopes_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = TightRope_GetGizmoName;
  addtype.fns.get_output_fn = TightRope_GetOutput;
  addtype.fns.get_output_name_fn = TightRope_GetOutputName;
  addtype.fns.get_num_outputs_fn = TightRope_GetNumOutputs;
  addtype.fns.activate_fn = TightRope_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = TightRope_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = TightRopes_AllocateProgressData;
  addtype.fns.clear_progress_fn = TightRopes_ClearProgress;
  addtype.fns.store_progress_fn = TightRopes_StoreProgress;
  addtype.fns.reset_fn = TightRopes_Reset;
  addtype.fns.reserve_buffer_space_fn = TightRopes_ReserveBufferSpace;
  addtype.fns.load_fn = TightRopes_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = TightRopes_AddLevelSfx;
  return &addtype;
}

// FUNCTION: LEGOBATMAN 0x0064ad30
// Keeps the player's position on the rope: moves pos onto the rope line, clamps
// the distance along it to [lim, length - lim] (a is the walk direction) and
// reports whether the clamped position is out of range. The original takes pos
// in esi and the rope in edi (registers the caller sets up).
static i32 FUN_0064ad30(nuvec_s *origin, f32 a, char *obj, nuvec_s *pos,
                        TIGHTROPE *rope) {
  nuvec_s tmp;
  f32 d;
  f32 lim;

  NuVecSub(pos, pos, &rope->position);
  d = NuVecDot(pos, &rope->dir);
  if (obj != NULL) {
    if ((*(u32 *)(*(char **)(((GameObject_s *)obj)->character_data_54_ + 0x24) + 0x13c) &
         0x10080000) == 0x10000000)
      lim = ((GameObject_s *)obj)->height;
    else
      lim = ((GameObject_s *)obj)->radius;
  } else {
    lim = 0.1f;
  }
  if (a > 0.0f && d > rope->length - lim)
    d = (f32)((rope->length - lim) + 0.1f);
  else if (a < 0.0f && lim > d)
    d = (f32)(lim - 0.1f);
  NuVecScale(pos, &rope->dir, d);
  NuVecAdd(pos, pos, &rope->position);
  NuVecSub(&tmp, origin, &rope->position);
  d = NuVecDot(&tmp, &rope->dir);
  if (a < 0.0f && lim >= d || a > 0.0f && rope->length - lim <= d)
    return 0;
  return 1;
}

struct SfxObj_s {
  u8 pad0[0x80];
  f32 pos[3]; // 0x80
  u8 pad8c[0x19c - 0x8c];
  f32 pos19c[3]; // 0x19c
  u8 pad1a8[0x1fc - 0x1a8];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x254 - 0x200];
  u8 b254; // 0x254
};

// FUNCTION: LEGOBATMAN 0x0064ae80
static void TightRope_PlaySfx(SfxObj_s *obj) {
  if (obj->flags1fc & 0x80) {
    GameAudio_PlaySfx(0x1d, (nuvec_s *)obj->pos, 0, 0);
    return;
  }
  if (obj->b254 != 0)
    GameAudio_PlaySfxAndSetVolume(0x1d, (nuvec_s *)obj->pos19c, 0.5f);
}

struct GAMEPAD_s;
struct CHARACTERMODEL_s;
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
void Unk005cf920(char *obj);
// GLOBAL: LEGOBATMAN 0x00961a7c
extern i16 g_unk00961a7c;
// GLOBAL: LEGOBATMAN 0x00961a80
i16 g_unk00961a80 = -1;
// GLOBAL: LEGOBATMAN 0x00961a84
i16 g_unk00961a84 = -1;
// GLOBAL: LEGOBATMAN 0x00966a80
i32 g_unk00966a80 = 60;
// GLOBAL: LEGOBATMAN 0x00851120
extern f32 g_unk00851120;

// FUNCTION: LEGOBATMAN 0x0064aed0
// Walks the player along a tightrope for one frame; flag != 0 is the
// non-input (auto-walk) variant that releases the rope when blocked.
static i32 FUN_0064aed0(char *o, i32 flag) {
  i32 ret = 1;
  if ((!(*(f32 *)(*(char **)&((GameObject_s *)o)->aux + 0x28) > 0.0f) &&
       !(*(TIGHTROPE **)&((GameObject_s *)o)->det)->steep) ||
      (g_unk00961a7c != -1 && ((GameObject_s *)o)->s9d0 == g_unk00961a7c)) {
    if (flag == 0 && !(*(TIGHTROPE **)&((GameObject_s *)o)->det)->steep) {
      ((GameObject_s *)o)->s9d0 = g_unk00961a80;
    }
  } else {

    nuvec_s old = ((GameObject_s *)o)->rows[1];
    f32 *pos = &((GameObject_s *)o)->rows[1].min[0];
    f32 input;
    if ((*(TIGHTROPE **)&((GameObject_s *)o)->det)->steep) {
      nuvec_s dir = (*(TIGHTROPE **)&((GameObject_s *)o)->det)->dir;
      if (dir.y > 0.0f) {
        input = -1.0f;
      } else {
        input = 1.0f;
      }
    } else {
      input = PushingTowardsAngle(
          GamePad_InputAngle((GameObject_s *)o, ((GameObject_s *)o)->aux),
          (*(TIGHTROPE **)&((GameObject_s *)o)->det)->angle);
    }
    f32 sine = NuSinApprox(g_unk00966a80 * 0x10000 / 0x168 + 0x4000);
    f32 speed;
    i32 moving = 0;
    if (input > sine && g_unk00961a84 != -1) {
      ((GameObject_s *)o)->move_angle = (*(TIGHTROPE **)&((GameObject_s *)o)->det)->angle;
      input = 1.0f;
      if (flag == 0) {
        if (!(*(TIGHTROPE **)&((GameObject_s *)o)->det)->steep) {
          ((GameObject_s *)o)->s9d0 = g_unk00961a84;
          speed =
              AnimSpeedZ(((GameObject_s *)o)->model, ((GameObject_s *)o)->s9d0);
        } else {
          speed = 2.0f;
        }
      } else {
        speed = *(f32 *)(*(char **)&((GameObject_s *)o)->p54->p24 + 0xb0);
      }
      moving = 1;
    } else if (input < -sine && g_unk00961a84 != -1) {
      ((GameObject_s *)o)->move_angle = (*(TIGHTROPE **)&((GameObject_s *)o)->det)->angle + 0x8000;
      input = -1.0f;
      if (flag == 0) {
        if (!(*(TIGHTROPE **)&((GameObject_s *)o)->det)->steep) {
          ((GameObject_s *)o)->s9d0 = g_unk00961a84;
          speed =
              AnimSpeedZ(((GameObject_s *)o)->model, ((GameObject_s *)o)->s9d0);
        } else {
          speed = 2.0f;
        }
      } else {
        speed = *(f32 *)(*(char **)&((GameObject_s *)o)->p54->p24 + 0xb0);
      }
      moving = 1;
    }
    if (!moving) {
      if (flag == 0 && !(*(TIGHTROPE **)&((GameObject_s *)o)->det)->steep) {
        ((GameObject_s *)o)->s9d0 = g_unk00961a80;
      }
    } else {
      nuvec_s step;
      NuVecScale(&step, &(*(TIGHTROPE **)&((GameObject_s *)o)->det)->dir,
                 speed * input * FRAMETIME);
      NuVecAdd((nuvec_s *)pos, (nuvec_s *)pos, &step);
      ret = FUN_0064ad30(&((GameObject_s *)o)->v80, input, o, (nuvec_s *)pos,
                         (*(TIGHTROPE **)&((GameObject_s *)o)->det));
      if (flag == 0) {
        if (!(*(TIGHTROPE **)&((GameObject_s *)o)->det)->steep && pos[0] == old.x &&
            ((GameObject_s *)o)->rows[1].min[1] == old.y && ((GameObject_s *)o)->rows[1].min[2] == old.z) {
          ((GameObject_s *)o)->s9d0 = g_unk00961a80;
        }
      } else if (ret == 0) {
        TightRope_Release((GameObject_s *)o);
        ((GameObject_s *)o)->flags1310 |= 0x1000000;
        i32 saved = ((GameObject_s *)o)->s9d0;
        ((GameObject_s *)o)->character_context = 0xff;
        Unk005cf920(o);
        ((GameObject_s *)o)->flags9e4 &= 0xffff7fff;
        ((GameObject_s *)o)->flags1310 |= 0x8000;
        ((GameObject_s *)o)->s9d0 = saved;
      }
    }
  }
  return ret;
}

i32 RotDiff(u16 current, u16 target);
void Hint_SetComplete(i32 id);
extern i16 g_unk00961a7c;
extern i16 g_unk00961a80;
extern i16 g_unk00961ad4;
extern i16 g_unk00961b1c;
extern nuvec_s v010;
extern i32 g_unk00960dac;
extern i32 g_unk009604ec;
extern i32 g_unk009604f0;

struct Flags9e4_64b1f0 {
  u32 low : 11;
  u32 b11 : 1;
};

// FUNCTION: LEGOBATMAN 0x0064b1f0
static i32 FUN_0064b1f0(char *o, void *world, i32 check) {
  nuvec_s pos;
  TIGHTROPE *rope = FUN_00649c50(o, (WORLDINFO_s *)world, &pos);
  if (rope != 0) {
    if (check && (*(u8 *)(o + 0x1313) & 1))
      return 0;
    ((GameObject_s *)o)->character_context = (u8)g_unk009604ec;
    *(TIGHTROPE **)&((GameObject_s *)o)->det = rope;
    ((Flags9e4_64b1f0 *)&((GameObject_s *)o)->v9e4)->b11 =
        ((*(u32 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x13c) &
          0x80000) != 0 ||
         rope->steep)
            ? 1
            : 0;
    if (rope->steep) {
      ((GameObject_s *)o)->s9d0 = g_unk00961ad4;
    } else if (g_unk00961a7c != -1 &&
               (*(void ***)(((GameObject_s *)o)->f50 + 0xc))[g_unk00961a7c] != 0 &&
               ((*(u32 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x13c) &
                 0x80000) == 0 ||
                (((GameObject_s *)o)->upper_position.min[1] - ((GameObject_s *)o)->lower_position.min[1]) * 0.25 +
                        ((GameObject_s *)o)->lower_position.min[1] <
                    pos.y)) {
      ((GameObject_s *)o)->s9d0 = g_unk00961a7c;
      ((GameObject_s *)o)->f98c = AnimDuration(((GameObject_s *)o)->type15b0,
                                         ((GameObject_s *)o)->s9d0, 0.0f, 0.0f, 1);
    } else {
      ((GameObject_s *)o)->s9d0 = g_unk00961a80;
    }
    if ((i8) ((GameObject_s *)o)->character_context == g_unk009604f0 &&
        (*(void ***)(((GameObject_s *)o)->f50 + 0xc))[g_unk00961b1c] != 0) {
      ((GameObject_s *)o)->s9d0 = g_unk00961b1c;
    }
    ((GameObject_s *)o)->rows[1] = pos;
    TIGHTROPE *current;
    if (abs(RotDiff((*(TIGHTROPE **)&((GameObject_s *)o)->det)->angle, ((GameObject_s *)o)->move_angle)) <=
        0x4000) {
      current = *(TIGHTROPE **)&((GameObject_s *)o)->det;
      ((GameObject_s *)o)->move_angle = current->angle;
    } else {
      current = *(TIGHTROPE **)&((GameObject_s *)o)->det;
      ((GameObject_s *)o)->move_angle = current->angle + 0x8000;
    }
    ((GameObject_s *)o)->f988 = NuVecXZDist(&pos, &current->position, 0);
    current = *(TIGHTROPE **)&((GameObject_s *)o)->det;
    f32 square =
        current->dir.x * current->dir.x + current->dir.z * current->dir.z;
    i32 slope = NuAtan2D((*(TIGHTROPE **)&((GameObject_s *)o)->det)->dir.y, NuFsqrt(square));
    NuVecRotateX(&pos, &v010, -slope);
    current = *(TIGHTROPE **)&((GameObject_s *)o)->det;
    NuVecRotateY(&pos, &pos, current->angle);
    FindAnglesZX(&pos, &((GameObject_s *)o)->a9c8, &((GameObject_s *)o)->h9cc);
    if ((*(u32 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x13c) &
         0x10000000) != 0 &&
        !(*(TIGHTROPE **)&((GameObject_s *)o)->det)->steep) {
      pos.x = pos.z = 0.0f;
      pos.y = ((GameObject_s *)o)->upper_position.min[1] - ((GameObject_s *)o)->lower_position.min[1];
      NuVecRotateZ(&((GameObject_s *)o)->rows[2], &pos, ((GameObject_s *)o)->h9cc);
      NuVecRotateX(&((GameObject_s *)o)->rows[2], &((GameObject_s *)o)->rows[2],
                   ((GameObject_s *)o)->a9c8);
      NuVecSub(&((GameObject_s *)o)->rows[2], &pos, &((GameObject_s *)o)->rows[2]);
    } else {
      ((GameObject_s *)o)->rows[2] = g_unk00ab056c.v000_2;
    }
    rope->users++;
    if (g_unk00960dac != -1 && (((GameObject_s *)o)->b1fc & 0x80))
      Hint_SetComplete(g_unk00960dac);
    return 1;
  }
  return 0;
}

struct Flags64b500 {
  u32 low : 5;
  u32 skip : 1;
};
// FUNCTION: LEGOBATMAN 0x0064b500
i32 FUN_0064b500(GameObject_s *object, nuvec_s *position) {
  object->lower_position = *position;
  object->upper_position = *position;
  object->v80 = *position;
  object->upper_position.y += object->height;
  object->lower_position.y -= object->height;
  if (FUN_0064b1f0((char *)object, (void *)WORLD, 0) != 0) {
    object->position.x = object->v80.x;
    object->position.z = object->v80.z;
    if ((object->p54->p24->flags13c & 0x80000) != 0 ||
        ((TIGHTROPE *)object->techno)->steep) {
      object->position.y = object->v958.y - object->bottom1524 * object->scale;
    } else {
      object->position.y = object->v958.y - object->top1528 * object->scale;
    }
    u32 origin_flag = (object->flags1310 >> 5) & 1;
    object->flags1310 &= ~0x20;
    GameObjectOrigin(object);
    ((Flags64b500 *)&object->flags1310)->skip = origin_flag;
    return 1;
  }
  return 0;
}

struct Unk64b630Cam;
i32 RotDiff(u16 current, u16 target);
void Hint_SetComplete(i32 id);
TIGHTROPE *FUN_00649c50(char *o, void *world, nuvec_s *pos);
i32 FUN_005cfdc0(char *obj);
void FUN_005cf890(char *obj, f32 y, i32 a);
// GLOBAL: LEGOBATMAN 0x0096049c
extern i32 g_unk0096049c;
// GLOBAL: LEGOBATMAN 0x00961a80
extern i16 g_unk00961a80;
// GLOBAL: LEGOBATMAN 0x00961ad4
extern i16 g_unk00961ad4;
// GLOBAL: LEGOBATMAN 0x00961b1c
extern i16 g_unk00961b1c;
// GLOBAL: LEGOBATMAN 0x00960dac
extern i32 g_unk00960dac;
// GLOBAL: LEGOBATMAN 0x0095f730
extern i32 GAMEPAD_SPECIAL;
// GLOBAL: LEGOBATMAN 0x00ab08a4
extern i32 (*g_unk00ab08a4)(char *);
// GLOBAL: LEGOBATMAN 0x00ab08a8
extern i32 (*g_unk00ab08a8)(char *);

struct Flags1414_64b630 {
  u32 low : 17;
  u32 attach_ropes : 1; // 0x20000
};
// FUNCTION: LEGOBATMAN 0x0064b630
// TightRope_MoveCode: attach to a rope when airborne over one, walk it,
// jump off or fall off it.
void FUN_0064b630(char *o, i32 jump) {
  if (g_unk009604ec == -1)
    return;
  u8 cl = ((GameObject_s *)o)->character_context;
  i32 who = (i8)cl;
  if (who != g_unk009604ec &&
      (cl == 0xff || (who != g_unk009604f0 && who != g_unk009604f4))) {
    if (((GameObject_s *)o)->ground_flags != 0) {
      ((GameObject_s *)o)->flags1310 &= 0xfeffffff;
      return;
    }
    f32 velocity_y = ((GameObject_s *)o)->vel[1];
    if (!(velocity_y <= 0.0f))
      return;
    if (g_unk00961a80 == -1 ||
        (((GameObject_s *)o)->model->model_data_b)[g_unk00961a80] == 0)
      return;
    if (cl != 0xff) {
      if (g_unk0096049c == -1 || who != g_unk0096049c)
        return;
      if (!(((GameObject_s *)o)->f98c >= 0.1f))
        return;
      u8 b = ((GameObject_s *)o)->b9df;
      if (b == 3 || b == 4 || b == 8)
        return;
    }
    if (!(((GameObject_s *)o)->b1fc & 0x80) &&
        !((Flags1414_64b630 *)&((GameObject_s *)o)->flags1414)->attach_ropes)
      return;
    if (FUN_0064b1f0(o, (void *)WORLD, 1) == 0)
      return;
    ((GameObject_s *)o)->rows[0].min[2] = 0.0f;
    ((GameObject_s *)o)->b9da = 0;
    ((GameObject_s *)o)->rows[0].min[1] = 0.0f;
    TightRope_PlaySfx((SfxObj_s *)o);
    return;
  }
  ((GameObject_s *)o)->b15c2 = 2;
  i16 walk = g_unk00961a7c;
  if (walk == 0 || ((GameObject_s *)o)->s9d0 != walk)
    ((GameObject_s *)o)->rows[0].min[1] = FRAMETIME + ((GameObject_s *)o)->rows[0].min[1];
  if (who == g_unk009604ec && !(*(TIGHTROPE **)&((GameObject_s *)o)->det)->steep &&
      ((GameObject_s *)o)->loc[27].m12 >= 0.25f && g_unk00ab08a4 && g_unk00ab08a4(o) &&
      g_unk00ab08a8 && g_unk00ab08a8(o))
    ((GameObject_s *)o)->flags130c |= 0x1000000;
  if ((*(u32 *)(*(char **)&((GameObject_s *)o)->aux + 8) & ((u32)GAMEPAD_SPECIAL)) &&
      !((i8) ((GameObject_s *)o)->character_context == g_unk009604ec &&
        ((g_unk00961a88 != -1 && ((GameObject_s *)o)->s9d0 == g_unk00961a88) ||
         (LEGOACT_FALL != -1 && ((GameObject_s *)o)->s9d0 == LEGOACT_FALL)))) {
    TightRope_Release((GameObject_s *)o);
    ((GameObject_s *)o)->flags1310 |= 0x1000000;
    ((GameObject_s *)o)->character_context = 0xff;
    GameCam_Blend(0, 0.5f, 0.0f, 1);
  } else if ((i8) ((GameObject_s *)o)->character_context == g_unk009604ec) {
    if ((g_unk00961a88 != -1 && ((GameObject_s *)o)->s9d0 == g_unk00961a88) ||
        (LEGOACT_FALL != -1 && ((GameObject_s *)o)->s9d0 == LEGOACT_FALL)) {
      TIGHTROPE *rope = *(TIGHTROPE **)&((GameObject_s *)o)->det;
      ((GameObject_s *)o)->f98c = FRAMETIME + ((GameObject_s *)o)->f98c;
      if (((GameObject_s *)o)->vel[1] <= 0.0f) {
        if (FUN_0064b1f0(o, (void *)WORLD, 0) != 0) {
          TightRope_PlaySfx((SfxObj_s *)o);
        } else if (((GameObject_s *)o)->ground_flags != 0) {
          TightRope_Release((GameObject_s *)o);
          ((GameObject_s *)o)->flags1310 |= 0x2000;
          if (!(LEGOACT_FALL != -1 && ((GameObject_s *)o)->s9d0 == LEGOACT_FALL) ||
              FUN_005cfe60(o, -1) == 0)
            FUN_005cfdc0(o);
          ((GameObject_s *)o)->flags1310 &= 0xffffdfff;
        }
      }
      if ((i8) ((GameObject_s *)o)->character_context == g_unk009604ec &&
          *(TIGHTROPE **)&((GameObject_s *)o)->det == rope) {
        FUN_0064aed0(o, 1);
        ((GameObject_s *)o)->f988 = NuVecXZDist(
            &((GameObject_s *)o)->v80, (nuvec_s *)*(TIGHTROPE **)&((GameObject_s *)o)->det, 0);
      }
    } else if (jump && !(*(TIGHTROPE **)&((GameObject_s *)o)->det)->steep &&
               (*(u32 *)(*(char **)&((GameObject_s *)o)->p54->p24 + 0x13c) &
                0x80000)) {
      TightRope_Release((GameObject_s *)o);
      if ((((GameObject_s *)o)->b1fc & 0x80) && g_unk00961a88 != -1) {
        ((GameObject_s *)o)->s9d0 = g_unk00961a88;
        ((GameObject_s *)o)->vel[1] =
            *(f32 *)(*(char **)&((GameObject_s *)o)->p54->p24 + 0xc0);
        ((GameObject_s *)o)->f98c = 0.0f;
        f32 dur = AnimDuration(((GameObject_s *)o)->type15b0, ((GameObject_s *)o)->s9d0, 0.0f,
                               0.0f, 0);
        ((GameObject_s *)o)->f998 = dur;
        if (dur <= 0.0f)
          ((GameObject_s *)o)->f998 = 1.0f;
        ResetAnimPacket(&((GameObject_s *)o)->anim_packet, -1);
        PlayJumpSfx((GameObject_s *)o, 0);
      } else {
        FUN_005cf760(o, 0, -1);
        ((GameObject_s *)o)->flags1310 |= 0x8000;
      }
    } else if (!((*(TIGHTROPE **)&((GameObject_s *)o)->det)->active)) {
      TightRope_Release((GameObject_s *)o);
      FUN_005cf760(o, 0, -1);
      ((GameObject_s *)o)->flags1310 |= 0x1000000;
    } else {
      if (g_unk00961a7c != -1 && ((GameObject_s *)o)->s9d0 == g_unk00961a7c) {
        f32 *pl =
            AnimPlaying(&((GameObject_s *)o)->anim_packet, ((GameObject_s *)o)->s9d0, 1, 0);
        if (pl) {
          f32 frame = AnimListFrame((CHARACTERMODEL_s *)(((GameObject_s *)o)->model_50),
                                    ((GameObject_s *)o)->s9d0, 0);
          GAMEPAD_s *pad = ((GameObject_s *)o)->aux;
          if (frame >= 1.0f && *pl >= frame &&
              *(f32 *)((char *)pad + 0x28) > 0.0f &&
              NuFabs(PushingTowardsAngle(
                  GamePad_InputAngle((GameObject_s *)o,
                                     ((GameObject_s *)o)->aux),
                  (*(TIGHTROPE **)&((GameObject_s *)o)->det)->angle)) >
                  NuSinApprox((i32)(g_unk00966a80 << 16) / 360 + 0x4000)) {
            FUN_0064aed0(o, 0);
          } else {
            f32 t = ((GameObject_s *)o)->f98c - FRAMETIME;
            ((GameObject_s *)o)->f98c = t;
            if (t <= 0.0f)
              ((GameObject_s *)o)->s9d0 = g_unk00961a80;
          }
        }
      } else if (FUN_0064aed0(o, 0) == 0 &&
                 (g_unk00961a7c == -1 ||
                  ((GameObject_s *)o)->s9d0 != g_unk00961a7c) &&
                 ((GameObject_s *)o)->rows[0].min[1] >= 0.5f) {
        ((GameObject_s *)o)->flags1310 |= 0x1000000;
        GameCam_Blend(0, 0.5f, 0.0f, 1);
        TightRope_Release((GameObject_s *)o);
        FUN_005cf760(o, 0, -1);
        f32 y = (((GameObject_s *)o)->f988 < 0.5f)
                    ? (*(TIGHTROPE **)&((GameObject_s *)o)->det)->position.y
                    : (*(TIGHTROPE **)&((GameObject_s *)o)->det)->end.y;
        FUN_005cf890(o,
                     (y + (f64)0.2f) -
                         (((GameObject_s *)o)->bottom1524 * ((GameObject_s *)o)->scale +
                          ((GameObject_s *)o)->position.min[1]),
                     0);
      }
      if (*(TIGHTROPE **)&((GameObject_s *)o)->det)
        ((GameObject_s *)o)->f988 = NuVecXZDist(
            &((GameObject_s *)o)->v80, (nuvec_s *)*(TIGHTROPE **)&((GameObject_s *)o)->det, 0);
    }
  }
  u8 al = ((GameObject_s *)o)->character_context;
  if (al != 0xff && ((i8)al == g_unk009604f0 || (i8)al == g_unk009604f4))
    ((GameObject_s *)o)->flags130c |= 0x1000000;
}

// FUNCTION: LEGOBATMAN 0x0064bfd0
i32 FUN_0064bfd0(char *o) {
  nuvec_s a;
  if ((*(u32 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0x13c) & 0x80000) ==
          0 &&
      (*(u8 *)(*(char **)&((GameObject_s *)o)->det + 0x5e) & 4) == 0) {
    a = ((GameObject_s *)o)->upper_position;
  } else {
    a = ((GameObject_s *)o)->lower_position;
  }
  TIGHTROPE *rope = *(TIGHTROPE **)&((GameObject_s *)o)->det;
  ((GameObject_s *)o)->target_velocity_x = (((GameObject_s *)o)->rows[1].min[0] - a.x) * 6.0;
  ((GameObject_s *)o)->p1440.min[1] = (((GameObject_s *)o)->rows[1].min[1] - a.y) * 6.0;
  ((GameObject_s *)o)->target_velocity_z = (((GameObject_s *)o)->rows[1].min[2] - a.z) * 6.0;
  u16 ang = rope->angle + 0x4000;
  f32 t = ((GameObject_s *)o)->f988 / rope->length;
  if (t > 1.0f)
    t = 1.0f;
  t = NuFabs(t - 0.5);
  f32 &d = t;
  ((GameObject_s *)o)->target_velocity_x +=
      NuSinApprox(ang) * (((f64)qrand() * 1.5259021893143654e-05 - 0.5) * 0.5);
  ((GameObject_s *)o)->p1440.min[1] -= (f64)qrand() * 1.5259021893143654e-05 * 0.5;
  ((GameObject_s *)o)->target_velocity_z +=
      NuCosApprox(ang) * (((f64)qrand() * 1.5259021893143654e-05 - 0.5) * 0.5);
  ((GameObject_s *)o)->p1440.min[1] -=
      (f32)((f32)((f32)((f32)(0.5 - d) * 2.0f) * (f64)0.1f) *
            (f32)(*(TIGHTROPE **)&((GameObject_s *)o)->det)->users);
  if ((g_unk00961a88 != -1 && ((GameObject_s *)o)->s9d0 == g_unk00961a88) ||
      (LEGOACT_FALL != -1 && ((GameObject_s *)o)->s9d0 == LEGOACT_FALL)) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0064c1f0
void Unk_0064c1f0(void) {}
