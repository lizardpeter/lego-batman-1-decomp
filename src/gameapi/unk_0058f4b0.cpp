// gameapi/unk_0058f4b0.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "gameapi_types.h"
#include "rtlhelper.h"
#include "gameliball_vars.h"
#include "unk_0058b6d0_api.h"
#include <stddef.h>

#include "../nu2api/numath/numath_includes_api.h"

struct RTL_LIGHT;
struct Unk0058b970Owner;
struct Unk58f350Light;
void FUN_0058ba30(Unk0058b970Owner *set, VARIPTR *buffer, void *buffer_end);
void rtlFree(RTL_LIGHT *light);

struct Unk0058b970Owner;
extern Unk0058b970Owner *curr_set;

struct ChainOwnerB;
extern GMemPool *g_unk02a125cc;
extern char Placeable_CurrentLedFile;
extern f32 g_unk0095e228;
struct Unk58f350IV3 {
  i32 a, b, c;
};
// GLOBAL: LEGOBATMAN 0x00ad3b60
struct nuvec_s;
struct nuvec_s;
Unk58f350IV3 g_unk00969610 = {0, 0, 1065353216};
i32 g_unk00a37464;

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "rtlhelper.h"

// GLOBAL: LEGOBATMAN 0x0095e22c
f32 g_unk0095e22c = 1.0f;

struct Unk58f350Light {
  Unk58f350IV3 pos;
  Unk58f350IV3 dir;
  char pad18[0xc];
  nuvec_s colour;
  nuvec_s colour2;
  f32 f3c, f40;
  f32 params[4];
  f32 f54;
  u8 type;
  u8 flags;
  i16 w5a;
  i16 w5c;
  i16 w5e;
  i16 w60;
  char pad62[2];
  f32 f64;
  char pad68[0x79 - 0x68];
  signed char b79, b7a;
  u8 b7b;
  void *chain;
  u8 slot;
  char pad81[0x8c - 0x81 - 0xb + 0xb];
};

struct Unk58f350Set {
  char pad0[4];
  Unk58f350Light lights[128];
};

static inline Unk58f350Light *rtlAlloc(void) {
  i32 i;
  if (((RTL_LIGHT *)curr_set) != NULL) {
    for (i = 0; i < 128; ++i) {
      if (((Unk58f350Set *)((RTL_LIGHT *)curr_set))->lights[i].type == 0) {
        return &((Unk58f350Set *)((RTL_LIGHT *)curr_set))->lights[i];
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0058f350
void *RTLHelper::CreateObject(void *data, i32 guid, i32 flags) {
  i32 slot = Placeable_CurrentLedFile;
  if (sets[slot] == 0) {
    sets[slot] =
        g_unk02a125cc->FUN_00589260(0x6fac, 1,
                                    (iptr) "c:\\tt\\legobatman1_clean\\batman_"
                                          "resub2\\gameapi\\rtl\\rtleditor.cpp",
                                    0x16d);
    *(i32 *)((char *)sets[slot] + 0x4f84) = 0;
  }
  curr_set = (Unk0058b970Owner *)sets[slot];
  Unk58f350Light *light = rtlAlloc();
  if (light != NULL) {
    g_unk00a37464 = 0;
    light->pos = (*(Unk58f350IV3 *)(Unk58f350IV3 *)&nuvec_zero);
    light->f3c = g_unk0095e22c;
    light->f40 = g_unk0095e228;
    light->colour.x = 1.0f;
    light->colour.y = 1.0f;
    light->colour.z = 1.0f;
    light->colour2.x = 0.5f;
    light->colour2.y = 0.5f;
    light->colour2.z = 0.5f;
    light->type = 2;
    light->flags &= static_cast<u8>(~1);
    light->w5e = 0;
    light->w60 = 0;
    light->params[0] = 0.1f;
    light->params[1] = 0.1f;
    light->params[2] = 0.1f;
    light->params[3] = 0.1f;
    light->f54 = 0.0f;
    light->w5a = 0;
    light->w5c = 0;
    light->dir = g_unk00969610;
    light->f64 = 0.0f;
    NuVecRotateX((nuvec_s *)&light->dir, (nuvec_s *)&light->dir, light->w5a);
    NuVecRotateY((nuvec_s *)&light->dir, (nuvec_s *)&light->dir, light->w5c);
    light->b79 = -1;
    light->b7a = -1;
    light->b7b = 0;
    light->chain = ((Unk58f350Set *)((RTL_LIGHT *)curr_set))->lights;
    light->slot = Placeable_CurrentLedFile;
  }
  return light;
}

// FUNCTION: LEGOBATMAN 0x0058f4b0
void RTLHelper::DestroyObject(void *object, i32 flags) {
  char *light = (char *)object;
  char c = light[0x80];
  curr_set = (Unk0058b970Owner *)sets[c];
  if (((RTL_LIGHT *)curr_set)) {
    rtlFree((RTL_LIGHT *)light);
  }
}

// FUNCTION: LEGOBATMAN 0x0058f4e0
Unk0058b970Owner *RTLHelper::GetIndexedSet(u32 i) {
  if (i <= 31 && sets[i] != 0) {
    curr_set = (Unk0058b970Owner *)sets[i];
    if (GetNumObjects() > 0) {
      // The lookup grid is taken from the slot array itself, not sets[i].
      u8 *set = (u8 *)sets;
      u8 *index = set + 0x4f84;
      if (*(i32 *)index == 0) {
        VARIPTR buffer;
        buffer.void_ptr = index;
        FUN_0058ba30((Unk0058b970Owner *)set, &buffer, index + 0x2028);
      }
      return (Unk0058b970Owner *)sets[i];
    }
  }
  return 0;
}

struct Unk0058b970Owner;
extern Unk0058b970Owner *curr_set;

extern GMemPool *g_unk02a125cc;
struct nuvec_s;

struct RtlFog0058f540 {
  f32 start;
  f32 end;
  u32 colour;
  i32 low_quality_density;
  i32 low_quality_colour;
  i32 type;
  u8 depth_of_field_fstop;
  char pad19[0x1c - 0x19];
  f32 radius;
  i32 position[3];
  f32 density;
  f32 start_psp;
  f32 end_psp;
  u8 led_file;
  char pad39[0x3c - 0x39];
  f32 density_wii;
  f32 f40;
  f32 f44;
  char pad48[0x4c - 0x48];
};

struct RtlSet0058f540 {
  char pad0[0x4604];
  RtlFog0058f540 fog[32];
};

static __forceinline RtlFog0058f540 *fogAlloc0058f540() {
  i32 slot = Placeable_CurrentLedFile;
  if (theRTLHelper.sets[slot] == 0) {
    theRTLHelper.sets[slot] =
        g_unk02a125cc->FUN_00589260(0x6fac, 1,
                                    (iptr) "c:\\tt\\legobatman1_clean\\batman_"
                                          "resub2\\gameapi\\rtl\\rtleditor.cpp",
                                    0x16d);
    *(i32 *)(theRTLHelper.sets[slot] + 0x4f84) = 0;
  }
  (*(char **)&curr_set) = theRTLHelper.sets[slot];
  if (((char *)curr_set) != 0) {
    for (i32 i = 0; i < 32; ++i) {
      if (((RtlSet0058f540 *)((char *)curr_set))->fog[i].type == 0) {
        return &((RtlSet0058f540 *)((char *)curr_set))->fog[i];
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058f540
void *FogHelper::CreateObject(void *data, i32 guid, i32 flags) {
  RtlFog0058f540 *fog = fogAlloc0058f540();
  if (fog != 0) {
    fog->type = 1;
    fog->position[0] = ((i32 *)&nuvec_zero)[0];
    fog->position[1] = ((i32 *)&nuvec_zero)[1];
    fog->position[2] = ((i32 *)&nuvec_zero)[2];
    fog->radius = g_unk0095e22c;
    fog->start = 10.0f;
    fog->end = 100.0f;
    fog->start_psp = 10.0f;
    fog->end_psp = 100.0f;
    fog->colour = 0x80808080;
    fog->low_quality_density = 0;
    fog->low_quality_colour = 0;
    fog->density = 0.0f;
    fog->density_wii = 0.0f;
    fog->f40 = 0.0f;
    fog->f44 = 1.0f;
    fog->depth_of_field_fstop = 1;
    fog->led_file = Placeable_CurrentLedFile;
  }
  return (char *)fog;
}

// FUNCTION: LEGOBATMAN 0x0058f640
void FogHelper::DestroyObject(void *object, i32 flags) {
  char *light = (char *)object;
  char *p = theRTLHelper.sets[light[0x38]];
  (*(char **)&curr_set) = p;
  if (p) {
    FUN_0058b970((Unk0058b970Elem *)light);
  }
}
