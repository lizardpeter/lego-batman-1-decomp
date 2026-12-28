// gameapi/unk_005f8a40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_005f8a40_api.h"

#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/numath_includes_vars.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"

#include "../batman/players_unk_api.h"
#include "../nu2api/nucore/numem_unk_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "apiobject_unk_api.h"
#include "gamepads_unk_api.h"
#include "terrain_unk_api.h"
#include "terrsurface.h"
#include "unk_005cf5c0_vars.h"
#include "utilities_unk_api.h"
#include "../nu2api/nufile/nufpar.h"
#include "../batman/worldinfo_unk.h"
#include "../batman/leveldata_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// GLOBAL: LEGOBATMAN 0x009623b8
TERRSURFACE_s TerSurface[32] = {{"default", 1.0f, 0x0, -1},
                                {"kill", 1.0f, 0x41, -1},
                                {"reflect", 1.0f, 0x2, -1},
                                {"unused1", 1.0f, 0x0, -1},
                                {"climb", 1.0f, 0x10000, -1},
                                {"magnet", 1.0f, 0x10400, -1},
                                {"hack", 1.0f, 0x0, -1},
                                {"deflecto", 1.0f, 0x800, -1},
                                {"alwaysterrain", 1.0f, 0x0, -1},
                                {"trampoline", 1.0f, 0x40000, -1},
                                {"misc2", 1.0f, 0x0, -1},
                                {"killreflect", 1.0f, 0x43, -1},
                                {"spark", 1.0f, 0x10, -1},
                                {"hot", 1.0f, 0x60, -1},
                                {"misc1", 1.0f, 0x0, -1},
                                {"phobiakill", 1.0f, 0x80040, -1},
                                {"slippy", 0.1f, 0x440, -1},
                                {"pushslippy", 0.2f, 0x20002, -1},
                                {"shield", 1.0f, 0x51, -1},
                                {"grabber", 1.0f, 0x200, -1},
                                {"nowallshuffle", 1.0f, 0x800000, -1},
                                {"grabberreflect", 1.0f, 0x202, -1},
                                {"unsafe", 1.0f, 0x40, -1},
                                {"damage", 1.0f, 0xc0, -1},
                                {"misc3", 1.0f, 0x0, -1},
                                {"detonator", 1.0f, 0x1040, -1},
                                {"endhover", 1.0f, 0x0, -1},
                                {"detonatorslippy", 1.0f, 0x1440, -1},
                                {"conveyor", 1.0f, 0x100, -1},
                                {"unsafeconveyor", 1.0f, 0x140, -1},
                                {"spinforwards", 1.0f, 0x40, -1},
                                {"spinbackwards", 1.0f, 0x40, -1}};
// GLOBAL: LEGOBATMAN 0x00962738
TERRSURFACE_s TerLayer[17] = {
    {"default", 1.0f, 0x0, -1},       {"water", 2.0f, 0x8, -1},
    {"ignoreweapons", 2.0f, 0x0, -1}, {"kill", 1.0f, 0x1, -1},
    {"snow", 1.0f, 0x0, -1},          {"upkill", 1.0f, 0x0, -1},
    {"mudkill", 1.0f, 0x1, -1},       {"hover", 1.0f, 0x0, -1},
    {"push", 1.0f, 0x20000, -1},      {"swamp", 1.0f, 0x0, -1},
    {"misc1", 1.0f, 0x0, -1},         {"misc2", 1.0f, 0x0, -1},
    {"misc3", 1.0f, 0x0, -1},         {"phobia1", 1.0f, 0x100000, -1},
    {"phobia2", 1.0f, 0x200000, -1},  {"phobia3", 1.0f, 0x400000, -1},
    {"hover2", 1.0f, 0x0, -1}};

// FUNCTION: LEGOBATMAN 0x005f8a20
static f32 NuFabs(f32 f);

// FUNCTION: LEGOBATMAN 0x005f8a40
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f8ae0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005f8af0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005f8a40(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_005f8a40(f32 *v, f32 a, i32 i) { v[2] = NuFabs(a); }

// from saga-pc legoapi/surfaces.cpp
// FUNCTION: LEGOBATMAN 0x005f8b10
void SurfaceMaskOn(u32 *surface_mask) { *surface_mask = 0x20; }

// FUNCTION: LEGOBATMAN 0x005f8b20
void FUN_005f8b20(int *p) { *p = 0; }

extern u32 LAYER_HOVERIGNORE;
extern u32 g_unkaca1e8;
extern u32 g_unkaca1ec;

// FUNCTION: LEGOBATMAN 0x005f8b30
void FUN_005f8b30() {
  u32 i;
  LAYER_HOVERIGNORE = 0x10;
  g_unkaca1e8 = 0;
  g_unkaca1ec = 0;
  for (i = 0; i < 32; ++i) {
    i32 surface_bit = 1 << i;
    if (TerSurface[i].flags & 4) {
      g_unkaca1e8 |= surface_bit;
    } else {
      g_unkaca1ec |= surface_bit;
    }
  }
}

struct GameObject_s;

extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
extern "C" i32 ShadowRoofInfo(void);
extern "C" i32 NewShadowOnPlatform(void);
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)
extern "C" f32 EShadY;       // C data in terrain.c (Mac: _EShadY)
extern "C" f32 ShadRoofY;
extern "C" nuvec_s EShadNorm;
extern nuvec_s v010;
extern u32 g_unk009623b4;
extern u32 g_unk00aca1f0;
extern i32 BonusArea;
extern iptr VehicleArea;
extern i16 temp_zrot;
extern u16 temp_xrot;
// GLOBAL: LEGOBATMAN 0x00aca1fc
extern void (*g_unk00aca1fc)(GameObject_s *obj);

// from saga-pc legoapi/surfaces.cpp (GetSurfaceInfo)
// FUNCTION: LEGOBATMAN 0x005f8be0
void GetSurfaceInfo(GameObject_s *game_object, i32 update_fields,
                    f32 floor_height) {
  GameObject_s *object = (GameObject_s *)game_object;
  i32 raw_surface;
  i32 surface_index;

  if (floor_height != 2000000.0) {
    surface_index = ShadowInfo();
    raw_surface = surface_index;
    if (surface_index < 0 || surface_index >= 32) {
      surface_index = 0;
    }
    object->reflection_enabled = 2;
    if ((object->p54->p24->flags13c & 0x8000) == 0 &&
        (TerSurface[surface_index].flags & 2) != 0) {
      object->f1548 = floor_height;
    } else {
      object->f1548 = 2000000.0f;
    }
    object->s15b8 = (i16)NewShadowOnPlatform();
  } else {
    surface_index = 0;
    raw_surface = 0;
    object->f1548 = 2000000.0f;
    object->reflection_enabled = 0;
    object->s15b8 = -1;
  }

  if (update_fields != 0) {
    object->raw_surface_id = (u8)raw_surface;
    if (object->f21c == 2000000.0) {
      object->f251 = (u8)surface_index;
      object->surface_normal = v010;
    } else {
      object->f251 = (u8)surface_index;
      object->surface_normal = ShadNorm;
    }
  }

  object->f220 = EShadY;
  if (object->f220 != 2000000.0) {
    object->b24f = (i8)EShadowInfo();
    if (VehicleArea != 0 && BonusArea != 0 &&
        (object->b24f == 7 || object->b24f == 16)) {
      object->f220 = 2000000.0f;
      object->b24f = -1;
      object->water_normal = v010;
      object->tilt_target_pitch = 0;
      object->tilt_target_roll = 0;
    } else {
      if (object->b24f < 0 || object->b24f >= 17) {
        object->b24f = 0;
      }
      object->b24f &= ~((u8)g_unk00aca1f0 | (u8)g_unk009623b4 | 0x40);
      FindAnglesZX(&EShadNorm, 0, 0);
      object->water_normal = EShadNorm;
      FindAnglesZX(&object->water_normal, 0, 0);
      object->tilt_target_pitch = temp_xrot;
      object->tilt_target_roll = temp_zrot;
    }
  } else {
    object->b24f = -1;
    object->water_normal = v010;
    object->tilt_target_pitch = 0;
    object->tilt_target_roll = 0;
  }

  object->f224 = ShadRoofY;
  if (object->f224 != 2000000.0) {
    object->b250 = (i8)ShadowRoofInfo();
    if (object->b250 < 0 || object->b250 >= 32) {
      object->b250 = 0;
    }
  } else {
    object->b250 = -1;
  }

  if (g_unk00aca1fc != 0) {
    g_unk00aca1fc(game_object);
  }
}

// FUNCTION: LEGOBATMAN 0x005f8e80
i32 SetObjOnSurface(GameObject_s *o_, i32 mode) {
  GameObject_s *o = (GameObject_s *)o_;
  i32 r = 0;
  if (o->f21c != 2000000.0) {
    char *w = (char *)WorldInfo_CurrentlyActive();
    if (!(((WORLDINFO_s *)w)->current_level->flags & 0x40000)) {
      f64 d = (f64)0.1f;
      if (mode == 2) {
        f32 v = o->collision_min.y - o->bottom1524 * o->scale + d;
        o->position.y = v;
        o->v98.y = v;
        o->v80.y = v;
      }
      if (mode == 0 ||
          !(o->bottom1524 * o->scale + o->position.y > o->f21c + d)) {
        r = 1;
        f32 v = o->f21c - o->bottom1524 * o->scale + d;
        o->position.y = v;
        o->v98.y = v;
        o->v80.y = v;
      }
      o->velocity.y = -1.0f;
    }
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x005f8f70
i32 WorldApplyOffset(f32 *pos) {
  WORLDINFO_s *w = (WORLDINFO_s *)WorldInfo_CurrentlyActive();
  if (w != 0 && w->enabled != 0) {
    pos[0] = w->current_level->conveyor_x_speed + pos[0];
    pos[2] = w->current_level->conveyor_z_speed + pos[2];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f8fb0
i32 Obj_CheckSurfaceHeight(GameObject_s *obj) {
  char s = obj->f24f;
  if (s != 9) {
    if (s < 0) {
      return 0;
    }
    if (s >= 0x11) {
      return 0;
    }
    if (!(TerLayer[s].flags & 8)) {
      return 0;
    }
  }
  if (obj->v80.y <= obj->f220) {
    return 1;
  }
  return 0;
}

extern char g_unk00962738[];
// GLOBAL: LEGOBATMAN 0x00aca200
static u8 *g_unk00aca200 = 0;
// GLOBAL: LEGOBATMAN 0x00aca204
static u8 *g_unk00aca204 = 0;

// Flag 8 marks a water-like ground layer (saga-pc twin: IntersectWater).
static inline bool Unk_GroundLayerIsLiquid(char layer) {
  if (layer < 0) {
    return false;
  }
  if (layer >= 0x11) {
    return false;
  }
  if (TerLayer[layer].flags & 8) {
    return true;
  }
  return false;
}

// FUNCTION: LEGOBATMAN 0x005f9000
i32 Unk_005f9000(GameObject_s *o) {
  if (o->f24f == 9 || Unk_GroundLayerIsLiquid(o->f24f)) {
    if (o->collision_max.y < o->f220) {
      return 0;
    }
    if (o->collision_min.y > o->f220) {
      return 0;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f9060
i32 FUN_005f9060(GameObject_s *o) {
  if (o->f24f == 6 && o->position.y < o->f220)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f9090
void FUN_005f9090(GameObject_s *o, i32 flag) {
  f32 d = o->f220 - o->f21c;
  i32 r;
  if (d >= 0.0f && o->height * 0.6666667f > d) {
    r = 1;
  } else {
    r = 0;
  }
  GameAudio_PlaySfx(flag == 0 ? (r ? 0x67 : 0x65) : (r ? 0x68 : 0x66),
                    (nuvec_s *)o->v80_80, 0, 0);
}

extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x005f9110
void FUN_005f9110(nuvec_s *normal, nuvec_s *movement, nuvec_s *result,
                  i32 mode) {
  f32 correction;
  correction = (-movement->x * normal->x) + (-movement->y * normal->y) +
               (-movement->z * normal->z);
  if (mode == 2) {
    correction = correction + FRAMETIME * (f64)0.015f;
  } else if (mode == 1) {
    correction = correction - FRAMETIME * (f64)0.006f;
  } else if (mode == 3) {
    correction = correction - FRAMETIME * (f64)0.05f;
  }
  result->x = movement->x + normal->x * correction;
  result->y = movement->y + normal->y * correction;
  result->z = movement->z + normal->z * correction;
}

// FUNCTION: LEGOBATMAN 0x005f91b0
i32 FindNameInTable(const char *name) {
  for (i32 i = 0; i < 32; i++) {
    if (NuStrICmp(TerSurface[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005f91f0
i32 FindNameInTable2(const char *name) {
  for (i32 i = 0; i < 17; i++) {
    if (NuStrICmp(TerLayer[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005f9230
u32 SurfaceBit_FindByName(char *name) {
  if (NuStrICmp(name, "kill") == 0) {
    return 1;
  }
  if (NuStrICmp(name, "water") == 0) {
    return 8;
  }
  if (NuStrICmp(name, "reflect") == 0) {
    return 2;
  }
  if (NuStrICmp(name, "dust") == 0) {
    return 4;
  }
  if (NuStrICmp(name, "ripple") == 0) {
    return 0x10;
  }
  if (NuStrICmp(name, "hot") == 0) {
    return 0x20;
  }
  if (NuStrICmp(name, "unsafe") == 0) {
    return 0x40;
  }
  if (NuStrICmp(name, "damage") == 0) {
    return 0x80;
  }
  if (NuStrICmp(name, "conveyor") == 0) {
    return 0x100;
  }
  if (NuStrICmp(name, "grabber") == 0) {
    return 0x200;
  }
  if (NuStrICmp(name, "slippy") == 0) {
    return 0x400;
  }
  if (NuStrICmp(name, "deflecto") == 0) {
    return 0x800;
  }
  if (NuStrICmp(name, "detonator") == 0) {
    return 0x1000;
  }
  if (NuStrICmp(name, "instantpush") == 0) {
    return 0x2000;
  }
  if (NuStrICmp(name, "killnondroids") == 0) {
    return 0x4000;
  }
  if (NuStrICmp(name, "killnonparty") == 0) {
    return 0x8000;
  }
  if (NuStrICmp(name, "climb") == 0) {
    return 0x10000;
  }
  if (NuStrICmp(name, "push") == 0 || NuStrICmp(name, "pushslippy") == 0) {
    return 0x20000;
  }
  if (NuStrICmp(name, "trampoline") == 0) {
    return 0x40000;
  }
  if (NuStrICmp(name, "phobiakill") == 0) {
    return 0x80000;
  }
  if (NuStrICmp(name, "phobia1") == 0) {
    return 0x100000;
  }
  if (NuStrICmp(name, "phobia2") == 0) {
    return 0x200000;
  }
  if (NuStrICmp(name, "phobia3") == 0) {
    return 0x400000;
  }
  if (NuStrICmp(name, "nowallshuffle") == 0) {
    return 0x800000;
  }
  if (NuStrICmp(name, "shop") == 0) {
    return 0x1000000;
  }
  if (NuStrICmp(name, "customiser") == 0) {
    return 0x2000000;
  }
  if (NuStrICmp(name, "missions") == 0) {
    return 0x4000000;
  }
  if (NuStrICmp(name, "levels") == 0) {
    return 0x8000000;
  }
  if (NuStrICmp(name, "characters") == 0) {
    return 0x10000000;
  }
  if (NuStrICmp(name, "cutscenes") == 0) {
    return 0x20000000;
  }
  if (NuStrICmp(name, "extras") == 0) {
    return 0x40000000;
  }
  return NuStrICmp(name, "codes") == 0 ? 0x80000000 : 0;
}

// FUNCTION: LEGOBATMAN 0x005f9580
void CopyTables_005f9580(u8 **cursor) {
  u8 *p = (u8 *)(((uptr)*cursor + 3) & ~3);
  *cursor = p;
  g_unk00aca200 = p;
  NuMemCpy(p, TerSurface, sizeof(TerSurface));
  p = (u8 *)(((uptr)*cursor + 0x383) & ~3);
  *cursor = p;
  g_unk00aca204 = p;
  NuMemCpy(p, TerLayer, sizeof(TerLayer));
  *cursor += 0x1dc;
}

u32 SurfaceBit_FindByName(char *name);
extern "C" double fabs(double);
#pragma intrinsic(fabs)

// NuFabs through an f32 result: a frame slot of its own.
static __inline f32 Abs5f95d0(f32 f) {
  f32 rv;
  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}
// FUNCTION: LEGOBATMAN 0x005f95d0
void Surfaces_ConfigureOverrides(char *world, char *buffer) {
  bool have_tables = g_unk00aca200 != 0;
  ((WORLDINFO_s *)world)->f_5390 = 0;
  ((WORLDINFO_s *)world)->f_5394 = 0;
  if (!have_tables || g_unk00aca204 == 0) {
    return;
  }
  nufpar_s *fp = (nufpar_s *)NuFParCreateMem("terrain", buffer, 0xffff);
  if (fp == 0) {
    return;
  }
  for (i32 line = NuFParGetLine((nufpar_s *)fp); line != 0;
       line = NuFParGetLine((nufpar_s *)fp)) {
    if (NuFParGetWord((nufpar_s *)fp) == 0) {
      continue;
    }
    char *ent = 0;
    if (NuStrICmp(fp->word_buf, "surface") == 0) {
      if (NuFParGetWord((nufpar_s *)fp) == 0) {
        continue;
      }
      i32 idx = FindNameInTable(fp->word_buf);
      u8 *tbl = g_unk00aca200;
      if (idx == -1) {
        continue;
      }
      if (((WORLDINFO_s *)world)->f_5390 == 0) {
        uptr p = (((WORLDINFO_s *)world)->buf104.addr + 3) & ~3;
        ((WORLDINFO_s *)world)->buf104.addr = p;
        *(uptr *)&((WORLDINFO_s *)world)->f_5390 = p;
        NuMemCpy((void *)p, tbl, 0x380);
        *(i32 *)&((WORLDINFO_s *)world)->buf104.addr += 0x380;
      }
      ent = ((WORLDINFO_s *)world)->f_5390 + idx * 0x1c;
    } else {
      if (NuStrICmp(fp->word_buf, "layer") != 0 ||
          NuFParGetWord((nufpar_s *)fp) == 0) {
        continue;
      }
      i32 idx = FindNameInTable2(fp->word_buf);
      u8 *tbl = g_unk00aca204;
      if (idx == -1) {
        continue;
      }
      if (((WORLDINFO_s *)world)->f_5394 == 0) {
        uptr p = (((WORLDINFO_s *)world)->buf104.addr + 3) & ~3;
        ((WORLDINFO_s *)world)->buf104.addr = p;
        *(uptr *)&((WORLDINFO_s *)world)->f_5394 = p;
        NuMemCpy((void *)p, tbl, 0x1dc);
        *(i32 *)&((WORLDINFO_s *)world)->buf104.addr += 0x1dc;
      }
      ent = ((WORLDINFO_s *)world)->f_5394 + idx * 0x1c;
    }
    if (ent == 0) {
      continue;
    }
    for (i32 more = NuFParGetWord((nufpar_s *)fp); more != 0;
         more = NuFParGetWord((nufpar_s *)fp)) {
      if (NuStrICmp(fp->word_buf, "turn_on") == 0) {
        if (NuFParGetWord((nufpar_s *)fp) != 0) {
          u32 bit = SurfaceBit_FindByName(fp->word_buf);
          if (bit != 0) {
            *(u32 *)(ent + 0x14) |= bit;
          }
        }
      } else if (NuStrICmp(fp->word_buf, "turn_off") == 0) {
        if (NuFParGetWord((nufpar_s *)fp) != 0) {
          u32 bit = SurfaceBit_FindByName(fp->word_buf);
          if (bit != 0) {
            *(u32 *)(ent + 0x14) &= ~bit;
          }
        }
      } else if (NuStrICmp(fp->word_buf, "friction") == 0) {
        *(f32 *)(ent + 0x10) = Abs5f95d0(NuFParGetFloat((nufpar_s *)fp));
      } else if (NuStrICmp(fp->word_buf, "debris") == 0) {
        if (NuFParGetWord((nufpar_s *)fp) != 0) {
          *(i16 *)(ent + 0x18) = FindGameDebris(
              (APIDEBRISSYS_s *)((WORLDINFO_s *)world)->p138, fp->word_buf);
        }
      }
    }
  }
  NuFParDestroy((NuPadUnk006dd5b0 *)fp);
}

extern i32 (*ClimbCheckFn)(char *);

// FUNCTION: LEGOBATMAN 0x005f98d0
void FUN_005f98d0(char *obj) {
  if (g_unk00aca200 != 0 && g_unk00aca204 != 0) {
    NuMemCpy(TerSurface, g_unk00aca200, sizeof(TerSurface));
    if (((WORLDINFO_s *)obj)->f_5390 != 0) {
      NuMemCpy(TerSurface, ((WORLDINFO_s *)obj)->f_5390, sizeof(TerSurface));
    }
    NuMemCpy(TerLayer, g_unk00aca204, sizeof(TerLayer));
    if (((WORLDINFO_s *)obj)->f_5394 != 0) {
      NuMemCpy(TerLayer, ((WORLDINFO_s *)obj)->f_5394, sizeof(TerLayer));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f9950
static i32 ClimbTypeAllowed(u32 type, void *obj) {
  if (type <= 0x1f && (TerSurface[type].flags & 0x400)) {
    if (type == 5 && (*(i32(**)(void *obj)) & ClimbCheckFn) != 0 &&
        (*(i32(**)(void *obj)) & ClimbCheckFn)(obj) != 0) {
      return 0;
    }
    return 1;
  }
  return 0;
}

extern f32 g_unk00960afc;
extern iptr VehicleArea;
extern u64 Cheats_CheckFlags(u64 flags);

// GLOBAL: LEGOBATMAN 0x009604f8
extern i32 g_unk009604f8;
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
// GLOBAL: LEGOBATMAN 0x009604a0
extern i32 g_unk009604a0;
// GLOBAL: LEGOBATMAN 0x00961ad4
extern i16 g_unk00961ad4;
struct GameObject_s;
void FUN_004b63e0(GameObject_s *p);
struct GameObject_s;

// FUNCTION: LEGOBATMAN 0x005f9990
i32 FUN_005f9990(char *obj, i32 flag) {
  u32 vx, vy, vz;
  if (g_unk009604f8 == -1) {
    return 0;
  }
  if ((VehicleArea != 0 && g_unk00aca588 == 0) ||
      (((GameObject_s *)obj)->flags1414 & 0x2000) != 0 ||
      (g_unk00960488 != -1 &&
       ((GameObject_s *)obj)->context_id == g_unk00960488) ||
      (g_unk009604a0 != -1 &&
       ((GameObject_s *)obj)->context_id == g_unk009604a0)) {
    return 0;
  }
  f32 lim = (((GameObject_s *)obj)->collision_max.min[1] -
             ((GameObject_s *)obj)->collision_min.min[1]) *
            0.3330000042915344;
  f32 base = ((GameObject_s *)obj)->bottom1524 * ((GameObject_s *)obj)->scale +
             ((GameObject_s *)obj)->position.min[1];
  f32 sum = base + lim;
  i32 ret = 0;
  if ((flag == 0 || (((GameObject_s *)obj)->ground_flags & 2)) &&
      ClimbTypeAllowed(((GameObject_s *)obj)->surface, obj)) {
    vx = ((GameObject_s *)obj)->surface_normal.x_0;
    vy = ((GameObject_s *)obj)->surface_normal.y_4;
    vz = ((GameObject_s *)obj)->surface_normal.z_8;
    ret = 1;
  } else if (*(i8 *)&((GameObject_s *)obj)->contact_count != 0 &&
             sum > ((GameObject_s *)obj)->v8a8.min[1] &&
             ClimbTypeAllowed(((GameObject_s *)obj)->b8c0_8c0, obj) &&
             (!((((GameObject_s *)obj)->ground_flags & 2) ||
                (((GameObject_s *)obj)->f21c != 2000000.0 &&
                 base - ((GameObject_s *)obj)->f21c < lim)) ||
              ClimbTypeAllowed(((GameObject_s *)obj)->surface, obj))) {
    vx = ((GameObject_s *)obj)->v8b4.x_0;
    vy = ((GameObject_s *)obj)->v8b4.y_4;
    vz = ((GameObject_s *)obj)->v8b4.z_8;
    ret = 1;
  }
  if (ret) {
    FUN_004b63e0((GameObject_s *)obj);
    Player_ClearContext((GameObject_s *)obj, 0);
    ((GameObject_s *)obj)->character_context = (u8)g_unk009604f8;
    i16 s = g_unk00961ad4;
    if (s == -1 ||
        *(i32 *)(*(char **)&((GameObject_s *)obj)->model->tab + s * 4) == 0) {
      s = LEGOACT_FALL;
    }
    ((GameObject_s *)obj)->v94c[0] = vx;
    ((GameObject_s *)obj)->f998 = 0.25f;
    ((GameObject_s *)obj)->v94c[1] = vy;
    ((GameObject_s *)obj)->s9d0 = s;
    ((GameObject_s *)obj)->v94c[2] = vz;
    ((GameObject_s *)obj)->b131c = 0;
  }
  return ret;
}

// Per-frame climb/ledge grab update for a player object.
// FUNCTION: LEGOBATMAN 0x005f9b90
void FUN_005f9b90(char *obj) {
  if (g_unk009604f8 == -1 ||
      ((GameObject_s *)obj)->context_id != g_unk009604f8) {
    FUN_005f9990(obj, 1);
    return;
  }
  if (((GameObject_s *)obj)->ground_flags != 0 &&
      ClimbTypeAllowed(((GameObject_s *)obj)->surface, obj)) {
    u32 vx = ((GameObject_s *)obj)->surface_normal.x_0;
    u32 vy = ((GameObject_s *)obj)->surface_normal.y_4;
    u32 vz = ((GameObject_s *)obj)->surface_normal.z_8;
    ((GameObject_s *)obj)->v94c[0] = vx;
    ((GameObject_s *)obj)->f998 = 0.25f;
    ((GameObject_s *)obj)->v94c[1] = vy;
    ((GameObject_s *)obj)->v94c[2] = vz;
  } else if (((GameObject_s *)obj)->contact_count != 0 &&
             ((GameObject_s *)obj)->pos_80[1] >
                 ((GameObject_s *)obj)->v8a8.min[1] &&
             ClimbTypeAllowed(((GameObject_s *)obj)->b8c0_8c0, obj)) {
    u32 vx = ((GameObject_s *)obj)->v8b4.x_0;
    u32 vy = ((GameObject_s *)obj)->v8b4.y_4;
    u32 vz = ((GameObject_s *)obj)->v8b4.z_8;
    ((GameObject_s *)obj)->v94c[0] = vx;
    ((GameObject_s *)obj)->f998 = 0.25f;
    ((GameObject_s *)obj)->v94c[1] = vy;
    ((GameObject_s *)obj)->v94c[2] = vz;
  } else if (((GameObject_s *)obj)->f998 > 0.0f) {
    f32 t = ((GameObject_s *)obj)->f998 - FRAMETIME;
    ((GameObject_s *)obj)->f998 = t;
    if (t <= 0.0f) {
      ((GameObject_s *)obj)->context_id = -1;
    }
  }
  if (((GameObject_s *)obj)->ground_flags != 0) {
    GameAudio_PlaySfx(0x98, &((GameObject_s *)obj)->lower_position, 0, 0);
  }
}

struct GameObject_s;
i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);

// FUNCTION: LEGOBATMAN 0x005f9ce0
i32 FUN_005f9ce0(GameObject_s *o, u16 a2, f32 a3, f32 a4, f32 a5) {
  u16 ang = o->move_angle;
  f32 dist;
  nuvec_s v;
  if (NuFabs(o->ledge_attach.x) > 0.001f ||
      NuFabs(o->ledge_attach.z) > 0.001f) {
    if (o->ground_flags != 0) {
      dist = 0.0f;
    } else {
      GameObjectNearFloor((GameObject_s *)o, 1.0f, &dist);
    }
    if (dist < o->height) {
      ang = (u16)NuAtan2D(o->ledge_attach.x, o->ledge_attach.z);
    }
  }
  o->target_velocity_x = NuSinApprox(ang) * a4;
  o->target_velocity_z = NuSinApprox(ang + 0x4000) * a4;
  if (a3 > 0.0f) {
    dist = a4 * a5;
    v.x = NuSinApprox(a2) * dist;
    v.z = NuSinApprox(a2 + 0x4000) * dist;
    NuVecRotateY(&v, &v, -ang);
    v.z = 0.0f;
    NuVecRotateY(&v, &v, ang);
    o->target_velocity_x = o->target_velocity_x + v.x;
    o->target_velocity_z = v.z + o->target_velocity_z;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f9e70
void FUN_005f9e70(char *obj, f32 *vec) {
  if (((GameObject_s *)obj)->ground_flags != 0 &&
      ((GameObject_s *)obj)->f251 != 0xff &&
      (((GameObject_s *)obj)->flags1414 & 0x2000) == 0) {
    f32 s;
    if (VehicleArea == 0 && Cheats_CheckFlags(0x20000000ULL) != 0 &&
        (((GameObject_s *)obj)->flags140c & 0x80000000) == 0) {
      s = g_unk00960afc;
    } else {
      s = TerSurface[((GameObject_s *)obj)->surface].movement_scale;
    }
    if (s != 1.0f) {
      vec[0] *= s;
      vec[2] *= s;
    }
  }
}

f32 FindReflectionNoPlatforms(nuvec_s *position);
void GetSurfaceInfo(GameObject_s *game_object, i32 update_fields,
                    f32 floor_height);
extern f32 g_unk009ca98c;

// GLOBAL: LEGOBATMAN 0x00aca208
extern i32 g_unk00aca208;

// FUNCTION: LEGOBATMAN 0x005f9f10
i32 Unk_005f9f10(void) { return g_unk00aca208 != 0; }

// from saga-pc legoapi/surfaces.cpp (InitSurfaceInfo)
// FUNCTION: LEGOBATMAN 0x005f9f20
void InitSurfaceInfo(GameObject_s *game_object) {
  GameObject_s *object = (GameObject_s *)game_object;

  object->f21c = GameShadow(game_object, &object->position, g_unk009ca98c, -1);
  if (object->f21c != 2000000.0) {
    GetSurfaceInfo(game_object, 1, object->f21c);
    FindAnglesZX(&object->surface_normal, 0, 0);
    object->surface_pitch = temp_xrot;
    object->shadow_pitch = temp_xrot;
    object->surface_roll = temp_zrot;
    object->shadow_roll = temp_zrot;
  } else {
    GetSurfaceInfo(game_object, 0, object->f21c);
    object->f251 = 0;
    object->raw_surface_id = 0;
    object->surface_normal = v010;
  }

  object->flag_surface6 = FUN_005f9060((GameObject_s *)object);
  object->in_water = Obj_CheckSurfaceHeight((GameObject_s *)object);
  object->water_intersects = Unk_005f9000((GameObject_s *)object);

  object->f220 = 2000000.0f;
  object->f224 = 2000000.0f;
  object->b24f = -1;
  object->b250 = -1;
  GetSurfaceInfo(game_object, 1, object->f21c);

  if ((object->p54->p24->flags13c & 0x8000) == 0 &&
      object->f1548 == 2000000.0 && object->s15b8 != -1) {
    f32 reflection = FindReflectionNoPlatforms(&object->position);
    if (reflection != 2000000.0) {
      object->f1548 = reflection;
      object->reflection_enabled = 2;
    }
  }

  if (g_unk00aca1fc != 0) {
    g_unk00aca1fc(game_object);
  }
}

// FUNCTION: LEGOBATMAN 0x005fa120
void Unk_005fa120(void) {}

// FUNCTION: LEGOBATMAN 0x005fa130
void Unk_005fa130(char *) {}
