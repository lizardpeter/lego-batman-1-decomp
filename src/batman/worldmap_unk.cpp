// batman/worldmap_unk.cpp: WorldMap (Mac WorldMap::*); file name unproven.

#include "../gameapi/characters_unk_vars.h"
#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "displaymaterials.h"
#include "worldinfo_unk.h"
#include "worldmap.h"

#include "../gameapi/gamepads_unk_api.h"
#include "../gameapi/supercounter_unk_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "aiconditions_unk_api.h"
#include "hub_unk_api.h"
#include "levels_unk_api.h"
#include "worldmap_unk_vars.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00518430
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00518250
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00518270
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00518330
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00518350
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00518380
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005183b0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005183e0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00518410
static void NuVec4NormInline(f32 *out, f32 *v);

// Local names from the beacon loop in WorldMap::Update and the
// corresponding out-of-line helpers at 0x518750..0x518850.
struct WMBEACON_s {
  void Update(i32 unused);
  void Init(WorldMapLocation *loc, f32 position);
  WorldMapLocation *GetLocation() const;
  f32 ScaleRadius(f32 scale) const;
  f32 GetRadius() const;
  f32 GetProgress() const;

  WorldMapLocation *location; // 0x00
  f32 radius;                 // 0x04
  f32 elapsed;                // 0x08
  f32 duration;               // 0x0c
  i32 cycles;                 // 0x10
};

// Raw views for UpdatePlayerCharacterIcons.
struct WMCHARMODEL_s {
  u8 pad00[0xc];
  char *file; // 0x0c
  u8 pad10[0x16 - 0x10];
  i16 icon; // 0x16
};

struct WMPLAYER_s {
  u8 pad00[0x54];
  WMCHARMODEL_s *p54; // 0x54
};

struct WMCDATA_s {
  u8 pad00[0x16];
  i16 icon; // 0x16
  u8 pad18[0x48 - 0x18];
};

// GLOBAL: LEGOBATMAN 0x00ab3960
struct GameObject_s;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x0096067c
extern i32 PlayerID[2];
struct CHARACTERDATA_s;
// GLOBAL: LEGOBATMAN 0x009c5870
extern i32 g_unk009c5870;
struct HUBEPISODEINFO_s;
// GLOBAL: LEGOBATMAN 0x00acb6c8
extern HUBEPISODEINFO_s *g_unk00acb6c8;
// GLOBAL: LEGOBATMAN 0x00945e54
char *g_unk00945e54[7] = {"batmobile",  "batboat",    "batwing",
                          "twofacevan", "penguinsub", "jokercopter"};

i32 GetMenuID();
i32 MenuHasParentWithId(i32 id);

// Mac: tmpWorldMapName at 0x497820, next symbol at 0x497840.
// GLOBAL: LEGOBATMAN 0x009cf69c
static char tmpWorldMapName[0x20];

// FUNCTION: LEGOBATMAN 0x00518470
VuVec VuVec::operator/(f32 s) const {
  VuVec r;
  f32 inv = 1.0f / s;
  r.x = x * inv;
  r.y = y * inv;
  r.z = z * inv;
  return r;
}

// FUNCTION: LEGOBATMAN 0x005184c0
VuVec &VuVec::operator-=(const VuVec &v) {
  x -= v.x;
  y -= v.y;
  z -= v.z;
  return *this;
}

static inline VuVec operator+(const VuVec &a, const VuVec &b) {
  VuVec r;
  r.x = a.x + b.x;
  r.y = a.y + b.y;
  r.z = a.z + b.z;
  return r;
}

// operator- with a named result, which VC8 orders differently.
static inline VuVec Difference(const VuVec &a, const VuVec &b) {
  VuVec r;
  r.x = a.x - b.x;
  r.y = a.y - b.y;
  r.z = a.z - b.z;
  return r;
}

static inline VuVec operator*(const VuVec &a, f32 s) {
  VuVec r;
  r.x = a.x * s;
  r.y = a.y * s;
  r.z = a.z * s;
  return r;
}

static inline VuVec operator*(f32 s, const VuVec &v) {
  VuVec r;
  r.x = s * v.x;
  r.y = s * v.y;
  r.z = s * v.z;
  return r;
}

// FUNCTION: LEGOBATMAN 0x005184f0
numtl_s *WorldMapBase::GetWhiteNoiseMaterial() const { return white_noise_mtl; }

// FUNCTION: LEGOBATMAN 0x00518500
void WorldMapBase::StepDepth() { depth = (f32)(depth - (f64)0.05f); }

// FUNCTION: LEGOBATMAN 0x00518520
void WorldMapBase::ClearTransition() { transition = 0.0f; }

// FUNCTION: LEGOBATMAN 0x00518530
bool WorldMapLocation::HasArea() const { return area != 0; }

// FUNCTION: LEGOBATMAN 0x00518540
i32 WorldMapLocation::IsOpen() const { return open; }

// FUNCTION: LEGOBATMAN 0x00518550
i32 WorldMapLocation::IsComplete() const { return complete; }

// FUNCTION: LEGOBATMAN 0x00518560
const VuVec &WorldMapLocation::GetPosition() const { return pos; }

// FUNCTION: LEGOBATMAN 0x00518570
AREADATA_s *WorldMapLocation::GetArea() const { return area; }

// FUNCTION: LEGOBATMAN 0x00518580
const VuVec &WorldMapBase::GetPointerPos() const { return pointer_pos; }

// FUNCTION: LEGOBATMAN 0x00518590
const WorldMapLocation *WorldMapBase::GetLocationAt(i32 index) const {
  return &info.locations[index];
}

// FUNCTION: LEGOBATMAN 0x005185b0
i32 WorldMapBase::GetLocationCount() const { return info.location_count; }

// GLOBAL: LEGOBATMAN 0x00945ec0
Unk_00945ec0_s g_unk00945ec0 = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 128, 63}};

// FUNCTION: LEGOBATMAN 0x005185c0
i32 WorldMapBase::GetCurrentLocationId() const { return info.current_location; }

static __forceinline u32 Unk_Pack(i32 r, i32 g, i32 b, i32 a) {
  return ((((a & 0xff) << 8 | (b & 0xff)) << 8 | (g & 0xff)) << 8) | (r & 0xff);
}

// FUNCTION: LEGOBATMAN 0x005185d0
u32 __stdcall Unk_005185d0(f32 r, f32 g, f32 b, u8 a) {
  return Unk_Pack((i32)(r * 255.0), (i32)(g * 255.0), (i32)(b * 255.0), a);
}

// FUNCTION: LEGOBATMAN 0x00518630
u32 WorldMap::PackMainlineColour(u8 a) const {
  WMCOLOUR_s c = info.colour_mainline;
  return Unk_Pack((i32)(c.r * 255.0), (i32)(c.g * 255.0), (i32)(c.b * 255.0),
                  a);
}

// FUNCTION: LEGOBATMAN 0x005186c0
u32 WorldMap::PackNextLocationColour(u8 a) const {
  WMCOLOUR_s c = info.colour_nextlocation;
  return Unk_Pack((i32)(c.r * 255.0), (i32)(c.g * 255.0), (i32)(c.b * 255.0),
                  a);
}

extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00518750
void WMBEACON_s::Update(i32 unused) {
  f32 rest = (f32)(1.0 - radius * (1.0 - (f64)0.15f));
  radius += rest * FRAMETIME;
  elapsed += FRAMETIME;
  if (radius > 1.0f) {
    radius = 0.0f;
    if (cycles < 2) {
      f32 t = cycles == 1 ? elapsed : duration;
      cycles++;
      duration = t;
    }
    elapsed = 0.0f;
  }
}

f32 SeekValF(f32 current, f32 target, f32 rate);
i32 GetMenuID();

// FUNCTION: LEGOBATMAN 0x005187e0
void WMBEACON_s::Init(WorldMapLocation *loc, f32 position) {
  elapsed = duration = 0.0f;
  cycles = 0;
  location = loc;
  radius = position;
}

// FUNCTION: LEGOBATMAN 0x00518810
WorldMapLocation *WMBEACON_s::GetLocation() const { return location; }

// FUNCTION: LEGOBATMAN 0x00518820
f32 WMBEACON_s::ScaleRadius(f32 scale) const {
  scale *= radius;
  return scale;
}

// FUNCTION: LEGOBATMAN 0x00518840
f32 WMBEACON_s::GetRadius() const { return radius; }

// FUNCTION: LEGOBATMAN 0x00518850
f32 WMBEACON_s::GetProgress() const {
  f32 r = duration > 0.0f ? elapsed / duration : 0.0f;
  return r;
}

// FUNCTION: LEGOBATMAN 0x00519f60
void WorldMap::UpdateSelectedLocationInfo(f32 dt) {
  VuVec pos;
  f32 target;
  AREADATA_s *area = hover_area;
  WorldMapLocation *loc = GetLocation(area);
  if (loc != previous_location) {
    if (loc != 0) {
      TransformDisplayToWorld(pos, loc->pos);
      GameAudio_PlaySfx(0xbf, (nuvec_s *)&pos, 0, 0);
    } else if (loc9b0 != 0) {
      TransformDisplayToWorld(pos, loc9b0->pos);
      GameAudio_PlaySfx(0xc0, (nuvec_s *)&pos, 0, 0);
    }
    previous_location = loc;
  }
  loc9b0 = loc != 0 ? loc : loc9b0;
  if (loc != 0 && GetMenuID() != 0x13) {
    target = 1.0f;
  } else {
    target = 0.0f;
  }
  f9ac = SeekValF(f9ac, target, (f32)(dt * 500.0));
  if (loc != 0) {
    target = 0.3f;
  } else {
    target = 1.0f;
  }
  f9b8 = SeekValF(f9b8, target, (f32)(dt * 250.0));
}

// FUNCTION: LEGOBATMAN 0x0051a0e0
VuVec FUN_0051a0e0(const VuVec &v, f32 s) {
  VuVec r = (*(VuVec *)&g_unk00945ec0);
  f32 q = v.y / v.x;
  f32 t = 1.0f + q * q * s * s;
  f32 u = t / (s * s);
  f32 w = 1.0f / u;
  r.x = NuFsqrt(w);
  if (v.x < 0.0f) {
    r.x = (f32)(r.x * -1.0);
  }
  r.y = r.x * q;
  return r;
}

f32 g_unk00945f28 = 0.08f;

// GLOBAL: LEGOBATMAN 0x0085f90c
extern const f32 g_unk0085f90c = 0.12f;
// GLOBAL: LEGOBATMAN 0x00945e70
Unk_00945e70_s g_unk00945e70 = {
    {0, 0, 128, 63, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 128, 63}};
// GLOBAL: LEGOBATMAN 0x00945e80
Unk_00945e80_s g_unk00945e80 = {
    {0, 0, 0, 0, 0, 0, 128, 63, 0, 0, 0, 0, 0, 0, 128, 63}};
// GLOBAL: LEGOBATMAN 0x00945f2c
f32 g_unk00945f2c = 0.001f;
// GLOBAL: LEGOBATMAN 0x00945f30
f32 g_unk00945f30 = 0.035f;

// The material's colour scaled by k, or r, g, b if it cannot be read.
static __forceinline u32 MtlColour(numtl_s *mtl, u8 r, u8 g, u8 b, u8 a,
                                   f64 k) {
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial(mtl);
  if (mtl && !dyn) {
    r = (u8)(mtl->diffuse_r * k);
    g = (u8)(mtl->diffuse_g * k);
    b = (u8)(mtl->diffuse_b * k);
  }
  return (((a << 8) | b) << 8 | g) << 8 | r;
}

// 2x5 grid of small squares along the pointer frame; count lit squares use the
// bright material.
// FUNCTION: LEGOBATMAN 0x0051a1e0
void WorldMap::RenderMinikitInfo(const VuVec &pos, i32 count, f32 alpha) {
  static f32 width = g_unk0085f90c;
  const VuVec &right = (*(VuVec *)&g_unk00945e70);
  const VuVec &up = (*(VuVec *)&g_unk00945e80);
  u8 a = (u8)(alpha * 128.0);
  f32 size = (f32)(g_unk00945f28 / (f64)GetDisplayAspectRatio());
  f32 step = (width - size) / 5.0f;
  f32 height = g_unk00945f30 * 0.5f;
  VuVec corner =
      pos - right * (width * 0.5f - size) - up * 0.5f * g_unk00945f30;
  for (i32 i = 0; i < 2; i++) {
    for (i32 j = 0; j < 5; j++) {
      VuVec lo = corner + right * (j * step - g_unk00945f2c) +
                 up * (i * height - g_unk00945f2c);
      lo.z = lo.w = 0.0f;
      VuVec hi = lo + right * (step - g_unk00945f2c * 2.0f) +
                 up * (height - g_unk00945f2c * 2.0f);
      hi.z = hi.w = 1.0f;
      numtl_s *mtl = count > 0 ? icons[3] : icons[2];
      u8 al = count > 0 ? a : (u8)(a * 0.4f);
      f32 d = depth;
      RenderRectangle(lo, hi, MtlColour(mtl, 0xff, 0xff, 0xff, al, 255.0), mtl,
                      d, 0);
      count--;
    }
  }
  VuVec p = corner - right * (size + g_unk00945f2c * 2.0f) +
            up * 0.5f * (g_unk00945f30 - g_unk00945f28);
  VuVec q = p + right * size + up * (g_unk00945f28 - g_unk00945f2c * 2.0f);
  VuVec centre = (p + q) * 0.5f;
  numtl_s *mtl = count >= 0 ? icons[1] : icons[0];
  {
    u32 color = MtlColour(mtl, 0xff, 0xff, 0xff, a, 255.0);
    RenderSquare(centre, g_unk00945f28, color, mtl, depth);
  }
}

// FUNCTION: LEGOBATMAN 0x0051ab80
void WorldMap ::RenderTrueHeroInfo(const VuVec &pos, i32 a, i32 b, f32 alpha) {
  u8 al = (u8)(alpha * 128.0);
  i32 sel = (a != 0 || b != 0);
  VuVec p = pos;
  numtl_s *mtl = sel ? icons[5] : icons[4];
  if (mtl != 0) {
    u32 color = MtlColour(mtl, 0xff, 0xff, 0xff, al, 255.0);
    RenderSquare(p, g_unk00945f28, color, mtl, depth);
  }
}

// FUNCTION: LEGOBATMAN 0x0051ad50
void WorldMap ::RenderRedBrickInfo(const VuVec &pos, i32 alt, f32 alpha) {
  u8 a = (u8)(alpha * 128.0);
  VuVec p = pos;
  numtl_s *mtl = alt ? icons[7] : icons[6];
  {
    u32 color = MtlColour(mtl, 0xff, 0xff, 0xff, a, 255.0);
    RenderSquare(p, g_unk00945f28, color, mtl, depth);
  }
}

// GLOBAL: LEGOBATMAN 0x00945f10
Unk_00945f10_s g_unk00945f10 = {
    {0, 0, 128, 63, 0, 0, 128, 63, 0, 0, 0, 0, 0, 0, 128, 63}};

// FUNCTION: LEGOBATMAN 0x0051af00
void WorldMap::RenderFadeLayer() {
  VuVec pos;
  if (!(f9a8 < 0.001f)) {
    numtl_s *mtl = white_noise_mtl;
    pos.x = (f32)((*(VuVec *)&g_unk00945f10).x * 0.5);
    pos.y = (f32)((*(VuVec *)&g_unk00945f10).y * 0.5);
    pos.z = (f32)((*(VuVec *)&g_unk00945f10).z * 0.5);
    u8 al = (u8)(f9a8 * 128.0);
    u32 color = MtlColour(mtl, 0, 0, 0, al, 0.0);
    numtl_s *m2 = white_noise_mtl;
    f32 depth_ = depth;
    RenderRectangle(pos, GetDisplayAspectRatio(), 1.0f, color, m2, depth_);
  }
}

// FUNCTION: LEGOBATMAN 0x0051b2b0
void WorldMap::InitializeLevel(WORLDINFO_s *world) {
  WorldMapBase::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    nuhspecial_s sp;
    mtl994 = 0;
    NuSpecialFind(pointer_scene, &sp, "circle_a", 0);
    if (NuSpecialExistsFn(&sp))
      mtl994 = NuSpecialGetMtl(&sp, 0);
    if (mtl998 != 0) {
      mtl998->tex_id = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_locations/map_location_outer",
          world);
      NuMtlUpdate(mtl998);
    }
    if (mtl99c != 0) {
      mtl99c->tex_id = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_locations/map_location_inner",
          world);
      NuMtlUpdate(mtl99c);
    }
    if (mtl9a0 != 0) {
      mtl9a0->tex_id = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_icons/rescue_no", world);
      NuMtlUpdate(mtl9a0);
    }
    if (mtl9a4 != 0) {
      mtl9a4->tex_id = HiresTextureManager::m_oSingleton.GetTexture_Internal(
          "stuff/interactivedisplay/worldmap/map_icons/rescue_yes", world);
      NuMtlUpdate(mtl9a4);
    }
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff\\interactivedisplay\\worldmap\\map_icons\\map_icons.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    char *names[8] = {"minkit_OFF",   "minikit_ON",   "bar_OFF",
                      "bar_ON",       "truehero_OFF", "truehero_ON",
                      "redBrick_OFF", "redBrick_ON"};
    if (scene != 0) {
      for (i32 i = 0; i < 8; i++)
        icons[i] = GetFirstSpecialMaterial(scene, names[i]);
    }
    f9ac = 0.0f;
    loc9b0 = &info.locations[1];
    obj9bc = 0;
    f9b8 = 1.0f;
    f9a8 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0051b0e0
void WorldMap::InitializePerm(char *name, variptr_u *buf, variptr_u *end) {
  WorldMapBase::InitializePerm(name, buf, end);
  i32 count = info.location_count;
  beacons = (WMBEACON_s *)buf->void_ptr;
  buf->addr += count * sizeof(WMBEACON_s);
  for (i32 i = 0; i < count; i++) {
    f32 base = (f32)i / (f32)count;
    f32 pos = base + (NuRandFloat() - 0.5f) / (f32)count;
    WMBEACON_s *beacon = &beacons[i];
    beacon->location = &info.locations[i];
    beacon->cycles = 0;
    beacon->duration = 0.0f;
    beacon->elapsed = 0.0f;
    beacon->radius = pos;
  }
  pointer_scale = 1.0f;
  f988 = 0.0f;
  location_depth = 0.0f;
  mtl994 = 0;
  mtl998 = DynamicMaterialManager::m_oSingleton.GetMaterial_Internal(
      "stuff/interactivedisplay/worldmap/map_locations/map_location_outer",
      level_name, 2);
  mtl99c = DynamicMaterialManager::m_oSingleton.GetMaterial_Internal(
      "stuff/interactivedisplay/worldmap/map_locations/map_location_inner",
      level_name, 2);
  mtl9a0 = DynamicMaterialManager::m_oSingleton.GetMaterial_Internal(
      "stuff/interactivedisplay/worldmap/map_icons/rescue_no", level_name, 3);
  mtl9a4 = DynamicMaterialManager::m_oSingleton.GetMaterial_Internal(
      "stuff/interactivedisplay/worldmap/map_icons/rescue_yes", level_name, 3);
  scene = 0;
  previous_location = 0;
  f9ac = 0.0f;
  loc9b0 = &info.locations[1];
  f9b8 = 1.0f;
  f9a8 = 0.0f;
  obj9bc = 0;
}

// FUNCTION: LEGOBATMAN 0x00518880
void WorldMap::ActivateLevel(WORLDINFO_s *world) {
  if (NuStrICmp((char *)world, level_name) == 0)
    obj9bc = 0;
}

// FUNCTION: LEGOBATMAN 0x005188b0
void WorldMap::DumpLevel(WORLDINFO_s *world) {
  WorldMapBase::DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    mode = 0;
    i990 = 0;
    if (mtl994 != 0)
      mtl994 = 0;
    if (mtl998 != 0) {
      mtl998->tex_id = 0;
      NuMtlUpdate(mtl998);
    }
    if (mtl99c != 0) {
      mtl99c->tex_id = 0;
      NuMtlUpdate(mtl99c);
    }
    if (mtl9a0 != 0) {
      mtl9a0->tex_id = 0;
      NuMtlUpdate(mtl9a0);
    }
    if (mtl9a4 != 0) {
      mtl9a4->tex_id = 0;
      NuMtlUpdate(mtl9a4);
    }
    if (scene != 0) {
      NuGScnRemove((Unk007325c0Obj *)scene);
      scene = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005189c0
void WorldMap::UpdateOverallMode() {
  if (g_unk009c5870 == 0 && GetMenuID() == 0x10 &&
      *((i16 *)g_unk00acb6c8) == episode_id) {
    if (!IsInteractiveMode()) {
      Hub_SetLevelSelectedCutscene(g_unk00945e54[episode_id]);
      ToggleInteractive(1, 0);
    }
    return;
  }
  if (MenuHasParentWithId(0x10) && *((i16 *)g_unk00acb6c8) == episode_id) {
    i990 = 1;
    mode = 2;
    return;
  }
  if (mode != 0)
    transition = 0.0f;
  mode = 0;
  i990 = 0;
}

// FUNCTION: LEGOBATMAN 0x00518aa0
void UpdatePlayerCharacterIcons() {
  for (i32 i = 0; i < 2; i++) {
    if (((WMPLAYER_s *)Player[i]) && ((WMPLAYER_s *)Player[i])->p54 &&
        PlayerID[i] >= 0 && ((WMCDATA_s *)CDataList) &&
        NuStrIStr(((WMPLAYER_s *)Player[i])->p54->file, "dummychar"))
      ((WMPLAYER_s *)Player[i])->p54->icon =
          ((WMCDATA_s *)CDataList)[PlayerID[i]].icon;
  }
}

// FUNCTION: LEGOBATMAN 0x00518b20
i32 WorldMap::IsBeaconVisible(int index) const {
  WorldMapLocation *const &loc = beacons[index].location;
  if (loc->area == 0)
    return 0;
  if (index == info.current_location)
    return 0;
  if (loc->open || loc->complete)
    return 1;
  return 0;
}

u8 g_unk00945f61 = 128;
u8 g_unk00945f62 = 32;
char *NuIToA(i32 value, char *buffer, i32 radix);

// Mac: InteractiveDisplay::MakeColour32. The material's colour scales r, g, b;
// a dynamic material's only with force set.
static __forceinline u32 TintColour(u8 r, u8 g, u8 b, u8 a, numtl_s *mtl,
                                    i32 force) {
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial(mtl);
  if (mtl != 0 && (dyn == 0 || force != 0)) {
    r = (u8)(mtl->diffuse_r * r);
    g = (u8)(mtl->diffuse_g * g);
    b = (u8)(mtl->diffuse_b * b);
  }
  return (((a << 8) | b) << 8 | g) << 8 | r;
}

// FUNCTION: LEGOBATMAN 0x00518b70
void WorldMap::RenderLocations() {
  i32 count = info.location_count;
  for (i32 i = 0; i < count; i++) {
    if (!IsBeaconVisible(i)) {
      continue;
    }
    WMBEACON_s *b = &beacons[i];
    WorldMapLocation *loc = b->location;
    u8 s20 = (u8)((1.0 - b->radius) * 16.0);
    u8 s24 = (u8)((1.0 - b->radius) * 95.0);
    u32 col1 =
        TintColour(g_unk00945f62, g_unk00945f62, g_unk00945f62, s20, mtl974, 0);
    u32 col2 =
        TintColour(g_unk00945f61, g_unk00945f61, g_unk00945f61, s24, mtl974, 0);

    f32 r = (f32)(b->radius * 0.35f);
    RenderOutlineCircle(loc->pos, r, 0.005f, 0x40, mtl974, col2);
    f32 r2 = (f32)(b->radius * 0.35f);
    RenderOutlineCircle(loc->pos, (f32)(r2 - 0.005f), 0.005f, 0x40, mtl974,
                        col2);
    f32 d1 = (f32)(depth + 0.05f);
    depth = d1;
    u8 hi;
    if (loc9b0 != 0 && loc9b0->area != b->location->area) {
      hi = (u8)(f9b8 * 128.0);
    } else {
      hi = 0x80;
    }
    u32 colour = b->location->complete == 0 ? PackNextLocationColour(hi)
                                            : PackMainlineColour(hi);
    RenderSquare(loc->pos, 0.06f, colour, mtl998, d1);
    f32 d_pop = (f32)(depth - 0.05f);
    depth = d_pop;

    f32 u = (f32)(1.0 - b->GetProgress());
    f32 sv = 0.0f > NuSinApprox((i32)(b->GetProgress() * 360.0 *
                                      182.04444885253906 * 3.0))
                 ? 0.0f
                 : NuSinApprox((i32)(b->GetProgress() * 360.0 *
                                     182.04444885253906 * 3.0));
    f32 v = sv * u;
    if (b->location->complete == 0) {
      colour = PackNextLocationColour((u8)(i32)(hi * v));
    } else {
      colour = PackMainlineColour((u8)(i32)(hi * v));
    }
    RenderSquare(loc->pos, 0.089999996f, colour, mtl99c, d_pop);

    depth += 0.05f;
    depth += 0.05f;
    RenderSolidCircle(loc->pos, (f32)(b->radius * 0.35f), 0x40, mtl974, col1);
    char buf[3];
    NuIToA(((i32)((i8)((u8 *)b->location->area)[0x8f])) + 1, buf, 10);
    f32 saved = depth;
    depth = f988;
    f32 s = (f32)(v * 0.012f * u + 0.03f);
    RenderText(buf, loc->pos, s, 0, 0xff, 0xff, 0xff, hi, 0, 0);
    depth = (f32)(saved + 0.05f);
  }
  depth = (f32)(depth + 0.05f);
}

// FUNCTION: LEGOBATMAN 0x00519370
char *WorldMap::GetPointerSpecialName(WORLDINFO_s *world, int pointer) const {
  char *suffix = "A";
  if (pointer == 1)
    suffix = "B";
  else if (pointer == 2)
    suffix = "C";
  if (NuStrIStr((char *)world, "batcave_f") != 0)
    NuSPrintf(tmpWorldMapName, "villain_pointer_%s", suffix);
  else
    NuSPrintf(tmpWorldMapName, "hero_pointer_%s", suffix);
  return tmpWorldMapName;
}

struct WMVec2 {
  f32 x, y;
};

static VuVec VuVec_X(1.0f, 0.0f, 0.0f);

// FUNCTION: LEGOBATMAN 0x005193e0
void WorldMap::RenderPointer() {
  {
    f32 size = GetPointerRadius() +
               (GetPointerRadiusWithScale() - GetPointerRadius()) * 1.3f;
    RenderSquare(GetPointerPos(), size * 2.0f,
                 TintColour(0xff, 0xff, 0xff, 0x3c, mtl994, 0), mtl994, depth);
  }
  depth += 0.05f;
  RenderPointerSprite(1.0f, 1.0f);
  i32 count = info.location_count;
  VuVec line[2];
  VuVec axis; // never read, in the Mac build too
  axis = VuVec_X / GetDisplayAspectRatio();
  {
    VuVec placed[10];
    i32 placed_count = 0;
    for (i32 i = 0; i < count; i++) {
      if (IsBeaconVisible(i)) {
        WMBEACON_s *b = &beacons[i];
        WorldMapLocation *loc = b->location;
        VuVec dir;
        dir = Difference(loc->pos, GetPointerPos());
        dir.z = dir.w = 0.0f;
        NuVec4NormInline(&dir.x, &dir.x);
        line[0] = dir * (GetPointerRadius() + 0.0075f);
        line[0].x /= GetDisplayAspectRatio();
        f32 inner_len = PointerLength(line[0]);
        line[0] += GetPointerPos();
        line[1] = (GetPointerRadiusWithScale() - 0.0075f) * dir;
        line[1].x /= GetDisplayAspectRatio();
        f32 outer_len = PointerLength(line[1]);
        line[1] += GetPointerPos();
        if (outer_len > inner_len) {
          u32 color = TintColour(0xff, 0xff, 0xff, 0x5a, mtl974, 0);
          VuVec mid = 0.5f * (line[1] + line[0]);
          f32 r = (GetPointerRadiusWithScale() - GetPointerRadius()) * 0.5f -
                  0.0075f;
          for (i32 k = 0; k < placed_count; k++) {
            if (PointerLength(Difference(mid, placed[k])) < r * 2.0f) {
              depth += 0.05f;
              break;
            }
          }
          RenderSolidCircle(mid, r, 16, mtl974, color);
          placed[placed_count] = mid;
          placed_count++;
        }
      }
    }
  }
  {
    u32 color = TintColour(0xff, 0xff, 0xff, 0x20, mtl974, 0);
    f32 r = GetPointerRadiusWithScale() + 0.01f;
    f32 saved = depth;
    if (hover_area != 0) {
      depth = location_depth;
    }
    line[0] = line[1] = GetPointerPos();
    line[0].y -= r;
    line[1].y = 0.0f;
    RenderCurve(line, 2, 1, 0.0025f, 1.0f, mtl974, color, 0, 0, 0, 0);
    line[0].y += r * 2.0f;
    line[1].y = 1.0f;
    RenderCurve(line, 2, 1, 0.0025f, 1.0f, mtl974, color, 0, 0, 0, 0);
    line[1] = line[0] = GetPointerPos();
    line[0].x -= r / GetDisplayAspectRatio();
    line[1].x = 0.0f;
    RenderCurve(line, 2, 1, 0.0025f, 1.0f, mtl974, color, 0, 0, 0, 0);
    line[0].x += r * 2.0f / GetDisplayAspectRatio();
    line[1].x = 1.0f;
    RenderCurve(line, 2, 1, 0.0025f, 1.0f, mtl974, color, 0, 0, 0, 0);
    if (hover_area != 0) {
      depth = saved;
    }
  }
}

struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;
// GLOBAL: LEGOBATMAN 0x00ab096c
extern struct SUPERCOUNTER *g_unk00ab096c;

// One area's progress in the save block (g_unk009c59cc + 0x77d8).
struct WMAREASAVE_s {
  u8 b0;
  u8 b1;
  u8 pad2[5 - 2];
  u8 b5;
  u8 pad6;
  u8 b7;
  u8 pad8[0xc - 8];
};

// Passes a constant through, so that a static's initialiser is not folded into
// its image and runs on first use.
static inline f32 AtRunTime(f32 v) { return v; }

// FUNCTION: LEGOBATMAN 0x0051b900
void WorldMap::RenderSelectedLocationInfo() {
  static f32 width = AtRunTime(0.7f);
  static f32 height = AtRunTime(0.15f);
  static f32 line = AtRunTime(0.004f);
  static f32 text = AtRunTime(0.045f);
  f988 = depth;
  if (f9ac < 0.001f)
    return;
  WorldMapLocation *loc = loc9b0;
  if (loc == 0)
    return;
  AREADATA_s *area = loc->area;
  if (area == 0 || area->levels[12] < 0)
    return;
  const VuVec &pos = pointer_pos;
  VuVec ref = camera_pos;
  f32 t = 1.0f - pos.y;
  f32 lo = 0.9f;
  f32 hi = 4.2f;
  t = t * t * (hi - lo) + lo;
  ref.y = pos.y;
  ref.y += ((VuVec *)loc)->y < 0.5f ? height * t : -height * t;
  VuVec p = pos;
  VuVec d = ref - p;
  NuVecNorm((nuvec_s *)&d, (nuvec_s *)&d);
  d.w = 1.0f;
  d = FUN_0051a0e0(d, 1.0f / GetDisplayAspectRatio());
  p += d * GetPointerRadiusWithScale();
  depth += 0.05f;
  u8 glow = (u8)(f9ac * 32.0);
  u32 color = MakeColour32(0xff, 0xff, 0xff, glow, mtl974, 0);
  f32 k = height * 0.5f / NuFabs(d.y);
  VuVec end = ref - d * k;
  RenderLine(p, end, line, color, mtl974, 0, &(*(VuVec *)&g_unk00945e70));
  depth -= 0.05f;
  RenderRectangle(ref, width, height, color, mtl974, depth);
  depth += 0.05f;
  depth += 0.05f;
  VuVec half =
      (*(VuVec *)&g_unk00945e70) * width + (*(VuVec *)&g_unk00945e80) * height;
  half -=
      ((*(VuVec *)&g_unk00945e70) + (*(VuVec *)&g_unk00945e80)) * (line * 2.0f);
  half.x = half.x / GetDisplayAspectRatio();
  VuVec v[4];
  v[0] = ref - half * 0.5f;
  v[2] = ref + half * 0.5f;
  v[1] = v[0];
  v[1].x = v[2].x;
  v[3] = v[2];
  v[3].x = v[0].x;
  u8 al = (u8)(f9ac * 64.0);
  RenderCurve(v, 4, 1, line, 1.0f, mtl974,
              loc->complete != 0 ? PackMainlineColour(al)
                                 : PackNextLocationColour(al),
              1, 1, 0, 0);
  depth += 0.05f;
  f988 = depth;
  depth += 0.05f;
  static f32 along = AtRunTime(0.02f);
  static f32 size = AtRunTime(0.035f);
  VuVec icon = p + d * along;
  AREADATA_s *where = loc->area;
  u8 a = (u8)(f9ac * 0.65f * 128.0);
  i32 status = SuperCounter_AreaStatus(where->index, g_unk00ab096c,
                                       (u16 *)(((u8 *)Game_) + 0x7e10));
  if (status & 2) {
    u32 color = MakeColour32(0x80, 0x80, 0x80, a, mtl9a4, 0);
    RenderSquare(icon, size, color, mtl9a4, depth);
  } else if (status & 1) {
    u32 color = MakeColour32(0x80, 0x80, 0x80, a, mtl9a0, 0);
    RenderSquare(icon, size, color, mtl9a0, depth);
  }
  depth += 0.05f;
  VuVec c;
  c.x = ref.x;
  c.y = ref.y - height * 0.5f + text;
  c.z = 0.0f;
  c.w = 1.0f;
  RenderText(TTab[area->levels[12]], c, text, 0, 0x80, 0x80, 0x80,
             (u8)(f9ac * 100.0), 0, 0);
  f32 alpha = (f32)(f9ac * 100.0 * 0.0078125);
  c.y = height * 0.5f + ref.y - text;
  c.x = ref.x - width * 0.2f;
  RenderMinikitInfo(
      c, ((WMAREASAVE_s *)(((u8 *)Game_) + 0x77d8))[area->index].b5, alpha);
  c.x = ref.x;
  RenderTrueHeroInfo(
      c, ((WMAREASAVE_s *)(((u8 *)Game_) + 0x77d8))[area->index].b0,
      ((WMAREASAVE_s *)(((u8 *)Game_) + 0x77d8))[area->index].b1, alpha);
  c.x = width * 0.2f + ref.x;
  RenderRedBrickInfo(
      c, ((WMAREASAVE_s *)(((u8 *)Game_) + 0x77d8))[area->index].b7 & 1, alpha);
}

// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 AREACOUNT;
// GLOBAL: LEGOBATMAN 0x00aca594
struct AREASAVE_s;
extern AREASAVE_s *Game_AreaSave;
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x0085fb04
extern const i32 g_unk0085fb04[3] = {0, 10000, -10000};
// GLOBAL: LEGOBATMAN 0x00945f64
char *g_unk00945f64[7] = {"dummychar_1", "dummychar_3", "dummychar_5",
                          "dummychar_1", "dummychar_2", "dummychar_3"};
i32 Episode_CountOpenAreas(i32 episode, i32 filter);

// FUNCTION: LEGOBATMAN 0x0051b540
void WorldMap::Update(f32 dt) {
  for (i32 i = 0; i < AREACOUNT; i++) {
    SetAreaOpenComplete(i, ((u8 *)Game_AreaSave)[i * 12 + 2],
                        ((u8 *)Game_)[i * 12 + 0x77db]);
  }
  UpdateOverallMode();
  UpdatePlayerCharacterIcons();
  WorldMapBase::Update(dt);
  UpdateSelectedLocationInfo(dt);
  for (i32 j = 0; j < info.location_count; j++) {
    WorldMapLocation *loc = beacons[j].location;
    WMBEACON_s *b = &beacons[j];
    if (loc->area != 0 && j != info.current_location &&
        (loc->open != 0 || loc->complete != 0)) {
      f32 t = 1.0f - b->radius * (1.0 - 0.15f);
      b->radius = t * FRAMETIME + b->radius;
      b->elapsed = b->elapsed + FRAMETIME;
      if (b->radius > 1.0f) {
        i32 k = b->cycles;
        b->radius = 0.0f;
        if (k < 2) {
          f32 v;
          if (k == 1) {
            v = b->elapsed;
          } else {
            v = b->duration;
          }
          b->cycles = k + 1;
          b->duration = v;
        }
        b->elapsed = 0.0f;
      }
      if (IsInteractiveMode() != 0 && beacons[j].radius == 0.0f) {
        VuVec pos;
        TransformDisplayToWorld(pos, beacons[j].location->pos);
        GameAudio_PlaySfx(0xc1, (nuvec_s *)&pos, 0, 0);
      }
    }
  }
  f32 target = hover_area != 0 ? 1.0f : 1.5f;
  f32 rate = (f32)(dt * 250.0);
  pointer_scale = SeekValF(pointer_scale, target, rate);
  for (i32 n = 0; n < 3; n++) {
    angles[n] += (i32)(g_unk0085fb04[n] * dt);
  }
  f32 target2 = mode == 2 ? 0.5f : 0.0f;
  if (IsInteractiveMode() != 0 || mode == 2) {
    f9a8 = SeekValF(f9a8, target2, rate);
  }
  if (((char *)WORLD) != 0) {
    char *obj = obj9bc;
    if (obj == 0) {
      obj = (char *)GetNamedGameObject(
          (AISYS_s *)*(AISYS_s **)(((char *)WORLD) + 0x2bf8),
          g_unk00945f64[episode_id]);
    }
    obj9bc = obj;
    if (obj != 0 && *(char **)(obj + 0x54) != 0 &&
        *(i32 *)(*(char **)(obj + 0x54) + 0x24) != 0) {
      if (Episode_CountOpenAreas(episode_id, -1) != 0) {
        obj9bc[0x9ed] &= 0xfd;
      } else {
        obj9bc[0x9ed] |= 2;
      }
      return;
    }
    obj9bc = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0051c580
void WorldMap::Render() {
  depth = 0.0f;
  depth += 0.05f;
  RenderBackground(0x66, 0x66, 0x66, 0);
  depth += 0.05f;
  RenderLocations();
  location_depth = depth;
  depth += 0.05f;
  RenderSelectedLocationInfo();
  depth += 0.05f;
  RenderPointer();
  depth += 0.05f;
  RenderFadeLayer();
  depth += 0.05f;
  RenderInterlacePattern();
  depth += 0.05f;
  RenderStrobePattern();
  depth += 0.05f;
  RenderOverlay();
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_worldmap_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_worldmap_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00518380(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_00518410(f32 *v) { NuVec4NormInline(v, v + 4); }
