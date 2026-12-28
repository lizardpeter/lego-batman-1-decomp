// batman/, file unknown: WorldMapBase's settings parser (Mac order:
// parse_worldmap_end .. parse_mapimageaspectratio, LoadSettings),
// 0x679840..0x679c6c.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "displaymaterials.h"
#include "interactivedisplaymanager.h"
#include "unk_00679840_vars.h"
#include "worldinfo_unk.h"
#include "worldmap.h"
#include <string.h>

#include "../gameapi/area_unk_api.h"
#include "../gameapi/unk_006763d0_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/nufile/nufpar_com_unk_api.h"
#include "../nu2api/numath/numath_includes_api.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00678c80
static f32 NuVecMagInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00678cb0
static void NuVecMinInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00678cc0
static void NuVecMaxInline(f32 *out, f32 *a, f32 *b);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00678ba0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00678bc0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00678be0
static void NuVec4ZeroW1Inline(f32 *v);
// FUNCTION: LEGOBATMAN 0x00678bf0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00678c10
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00678c30
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x00678c50
static f32 NuVecMagSqrInline(f32 *v);

static inline VuVec operator*(const VuVec &a, f32 s) {
  return VuVec(a.x * s, a.y * s, a.z * s);
}

// GLOBAL: LEGOBATMAN 0x00ad2af4
static WorldMapBase *pCurrentLoadDataMap; // Mac: local bss
// GLOBAL: LEGOBATMAN 0x00968b38
static nufpcomjmp_s WorldMap_ConfigKeywords[17] = {
    {"worldmap_start", (void (*)(NUFPAR *))WorldMapBase::parse_worldmap_start},
    {"worldmap_end", (void (*)(NUFPAR *))WorldMapBase::parse_worldmap_end},
    {"episodeid", (void (*)(NUFPAR *))WorldMapBase::parse_episodeid},
    {"specialobjectname",
     (void (*)(NUFPAR *))WorldMapBase::parse_specialobjectname},
    {"levelpath", (void (*)(NUFPAR *))WorldMapBase::parse_levelpath},
    {"reversedirection",
     (void (*)(NUFPAR *))WorldMapBase::parse_reversedirection},
    {"mapimagefilename",
     (void (*)(NUFPAR *))WorldMapBase::parse_mapimagefilename},
    {"overlayimagefilename",
     (void (*)(NUFPAR *))WorldMapBase::parse_overlayimagefilename},
    {"mapimageaspectratio",
     (void (*)(NUFPAR *))WorldMapBase::parse_mapimageaspectratio},
    {"zoomplaybackminmax",
     (void (*)(NUFPAR *))WorldMapBase::parse_zoomplaybackminmax},
    {"zoominteractiveminmax",
     (void (*)(NUFPAR *))WorldMapBase::parse_zoominteractiveminmax},
    {"pointerradius", (void (*)(NUFPAR *))WorldMapBase::parse_pointerradius},
    {"magnificationfactor",
     (void (*)(NUFPAR *))WorldMapBase::parse_magnificationfactor},
    {"colour_mainline",
     (void (*)(NUFPAR *))WorldMapBase::parse_colour_mainline},
    {"colour_nextlocationnode",
     (void (*)(NUFPAR *))WorldMapBase::parse_colour_nextlocationnode},
    {"location", (void (*)(NUFPAR *))WorldMapBase::parse_location}};
// GLOBAL: LEGOBATMAN 0x009c5870
extern i32 g_unk009c5870;
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;

// FUNCTION: LEGOBATMAN 0x00678cd0
void VuVec::SetOrigin() {
  x = 0.0f;
  y = 0.0f;
  z = 0.0f;
  w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00678ce0
void VuVec::Min(const VuVec &v) {
  NuVecMin((struct nuvec_s *)this, (struct nuvec_s *)this,
           (struct nuvec_s *)&v);
}

// FUNCTION: LEGOBATMAN 0x00678d00
void VuVec::Max(const VuVec &v) {
  NuVecMax((struct nuvec_s *)this, (struct nuvec_s *)this,
           (struct nuvec_s *)&v);
}

// FUNCTION: LEGOBATMAN 0x00678d20
void WorldMapBase::Unk00678d20(f32 v) { f220 = v; }

// FUNCTION: LEGOBATMAN 0x00678d30
iptr WorldMapLocation::GetId() const { return id; }

// FUNCTION: LEGOBATMAN 0x00678d40
i32 *WorldMapLocation::GetType() { return &type; }

// FUNCTION: LEGOBATMAN 0x00678d50
i32 WorldMapBase::IsFadingIn() const { return fade_mode == 1; }

// FUNCTION: LEGOBATMAN 0x00678d60
i32 WorldMapBase::IsFadingOut() const { return fade_mode == 2; }

// FUNCTION: LEGOBATMAN 0x00678d70
i32 WorldMapBase::IsFading() const { return fade_mode == 1 || fade_mode == 2; }

// FUNCTION: LEGOBATMAN 0x00678d90
i32 WorldMapBase::IsZoomingToLocation() const { return fade_mode == 3; }

// FUNCTION: LEGOBATMAN 0x00678da0
i32 WorldMapBase::IsZoomingFull() const { return fade_mode == 4; }

// FUNCTION: LEGOBATMAN 0x00678db0
i32 WorldMapBase::IsZooming() const { return fade_mode == 3 || fade_mode == 4; }

// FUNCTION: LEGOBATMAN 0x00678dd0
const char *FUN_00678dd0() {
  return "stuff/interactivedisplay/worldmap/map_pointers/map_pointers.gsc";
}

// FUNCTION: LEGOBATMAN 0x00678de0
WorldMapLocation *WorldMapBase::GetLocationAt(i32 i) {
  return &info.locations[i];
}

// FUNCTION: LEGOBATMAN 0x00678df0
f32 WorldMapBase::GetMaxInteractiveZoom() const {
  return info.zoom_interactive_max;
}

// FUNCTION: LEGOBATMAN 0x00678e00
void WorldMapBase::SetAreaOpenComplete(i32 area_id, i32 open, i32 complete) {
  for (i32 i = 0; i < info.location_count; i++) {
    if (info.locations[i].area != 0 &&
        info.locations[i].area->index == area_id) {
      info.locations[i].complete = complete;
      info.locations[i].open = open;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00678e50
f32 WorldMapBase::GetTotalDistance(int from, int to) {
  f32 total = 0.0f;
  int hi = to;
  int lo = from < hi ? from : hi;
  if (from > hi)
    hi = from;
  for (int i = lo; i < hi; i++) {
    if (info.locations[i].type != 2) {
      VuVec d = info.locations[i + 1].pos - info.locations[i].pos;
      d.z = 0.0f;
      total += d.Length();
    }
  }
  return total;
}

// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x00968c74
f32 g_unk00968c74 = 4.0f;

// FUNCTION: LEGOBATMAN 0x00678ef0
void WorldMapBase::InitializeLevel(WORLDINFO_s *world) {
  nuhspecial_s special;
  InteractiveDisplay::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    pointer_scene = NULL;
    memset(pointer_mtls, 0, sizeof(pointer_mtls));
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    pointer_scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff/interactivedisplay/worldmap/map_pointers/map_pointers.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    for (i32 i = 0; i < 3; i++) {
      NuSpecialFind(pointer_scene, &special, GetPointerSpecialName(world, i),
                    0);
      if (NuSpecialExistsFn(&special))
        pointer_mtls[i] = NuSpecialGetMtl(&special, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00678fc0
void WorldMapBase::DumpLevel(WORLDINFO_s *world) {
  InteractiveDisplay::DumpLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    if (pointer_scene != 0) {
      NuGScnRemove((Unk007325c0Obj *)pointer_scene);
      pointer_scene = 0;
      memset(pointer_mtls, 0, sizeof(pointer_mtls));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00679020
void WorldMapBase::ZoomTo(i32 id, f32 duration, f32 scale) {
  fade_mode = 3;
  zoom_rate = 1.0f / f920;
  zoom_scale = scale;
  fade_duration = duration;
  fade_target = 0.0f;
  zoom_from = camera_pos;
  zoom_to = info.locations[id].pos;
}

// FUNCTION: LEGOBATMAN 0x006790c0
void WorldMapBase::FadeIn(f32 duration, f32 target) {
  if (duration == 0.0f) {
    alpha = 1.0f;
  } else {
    fade_duration = duration;
    fade_mode = 1;
    fade_target = -target;
    fade_from = alpha;
  }
}

// FUNCTION: LEGOBATMAN 0x00679110
void WorldMapBase::FadeOut(f32 duration) {
  if (duration == 0.0f) {
    alpha = 0.0f;
    mode = 0;
    fade_mode = 0;
  } else {
    fade_duration = duration;
    fade_mode = 2;
    fade_target = 0.0f;
    fade_from = alpha;
  }
}

struct nuhspecial_s;

// FUNCTION: LEGOBATMAN 0x00679170
void WorldMapBase::UpdateDisplayCamera(f32 dt) {
  VuVec v;
  VuVec out;
  VuVec tmp;
  VuVec *p;
  v = pointer_pos;
  f32 u = (f32)((GetDisplayAspectRatio() - 1.0) * 0.375);
  v.x = (f32)((v.x - 0.5) * u + 0.5);
  v.y = (f32)((v.y - 0.5) * u + 0.5);
  camera_pos = v;
  TransformDisplayToWorld(out, v);
  if (IsCameraTransitioning()) {
    f32 *pos = (f32 *)NuSpecialGetPos(&screen);
    tmp.x = pos[0];
    tmp.y = pos[1];
    tmp.z = pos[2];
    tmp.w = 1.0f;
    p = &tmp;
  } else {
    p = &out;
  }
  out = *p;
  v100.x = out.x;
  v100.y = out.y;
  v100.z = out.z;
  v100.w = out.w;
  f220 = 0.8f;
}

static inline f32 WMLerp(f32 a, f32 b, f32 t) {
  f32 p = (b - a) * t;
  return a + p;
}

// FUNCTION: LEGOBATMAN 0x006792c0
void WorldMapBase::UpdateAlpha(f32 dt) {
  i32 s = fade_mode;
  if (s == 1 || s == 2) {
    f32 a = (fade_mode == 2) ? fade_from : fade_end;
    f32 z = 0.0f;
    f32 b = (s == 1) ? fade_from : z;
    dt = fade_target + dt;
    fade_target = dt;
    f32 t = fade_duration > dt ? dt : fade_duration;
    fade_target = t;
    if (!(t < z)) {
      f32 r = t / fade_duration;
      alpha = r;
      r = WMLerp(b, a, s == 2 ? 1.0f - r : r);
      alpha = r;
      if (r == z && s == 2) {
        mode = 0;
        fade_mode = 0;
      } else if (r == fade_end && s == 1) {
        fade_mode = 0;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00679510
i32 IsBonusArea(AREADATA_s *area) {
  if (area->flags & 4)
    return 1;
  if (area->flags & 0x40)
    return 0;
  return (i8)area->episode_index < 0;
}

// FUNCTION: LEGOBATMAN 0x006793f0
void WorldMapBase::UpdateLocationNodesScale(f32 dt, i32 reset) {
  for (i32 i = 0; i < info.location_count; i++) {
    f32 *s = &info.locations[i].scale;
    if (reset) {
      *s = 0.0f;
      info.locations[i].scaling = 0;
    } else if (info.locations[i].scaling != 0) {
      *s += dt / 0.075f;
      *s = 1.0f < *s ? 1.0f : *s;
      *s = 0.0f > *s ? 0.0f : *s;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006794c0
WorldMapLocation *WorldMapBase::GetLocation(AREADATA_s const *area) {
  if (area == 0)
    return 0;
  for (u32 i = 0; i < (u32)info.location_count; i++) {
    if (info.locations[i].area == area)
      return &info.locations[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00679540
i32 WorldMapBase::GetLocationId(int id) const {
  for (i32 i = 0; i < info.location_count; i++) {
    if (info.locations[i].id == id)
      return i;
  }
  return info.current_location;
}

// FUNCTION: LEGOBATMAN 0x00679580
i32 WorldMapBase::GetLocationId(char *name) const {
  for (i32 i = 0; i < info.location_count; i++) {
    if (info.locations[i].area != 0 &&
        NuStrICmp(name, info.locations[i].area->file) == 0)
      return i;
  }
  return -1;
}

// GLOBAL: LEGOBATMAN 0x00968c60
f32 g_unk00968c60[4] = {1.0f, 1.0f, 0.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00852290
extern const f64 g_unk00852290 = 2.0;

static inline f32 WMBlend(f32 x, f32 t) {
  f32 p = (f32)((1.0 - t * g_unk00852290) * x);
  return p + t;
}

// FUNCTION: LEGOBATMAN 0x006795e0
VuVec WorldMapBase::GetDefaultCameraPosition() const {
  f32 zmax = info.zoom_interactive_max;
  VuVec half;
  VuVec v;
  half.x = (f32)(g_unk00968c60[0] * 0.5);
  half.y = (f32)(g_unk00968c60[1] * 0.5);
  half.z = (f32)(g_unk00968c60[2] * 0.5);
  v.x = half.x * zmax;
  v.y = half.y * zmax;
  v.z = half.z * zmax;
  v.x = (f32)((f64)v.x / GetDisplayAspectRatio());
  VuVec r = pointer_pos;
  r.x = WMBlend(r.x, v.x);
  r.y = WMBlend(r.y, v.y);
  r.z = r.z + v.z;
  return r;
}

// FUNCTION: LEGOBATMAN 0x006796e0
void WorldMapBase::GetMaxMinDestinationPosition(VuVec &mn, VuVec &mx) const {
  i32 n = 0;
  for (i32 i = 0; i < info.location_count; i++) {
    if (info.locations[i].area != 0) {
      VuVec p = info.locations[i].pos;
      if (n == 0) {
        mn = mx = p;
      } else {
        mn.Min(p);
        mx.Max(p);
      }
      n++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006797c0
i32 WorldMapBase::GetLastCompletedLocationId() const {
  i32 current = info.current_location;
  i32 count = info.location_count;
  i32 last = -1;
  for (i32 i = 0; i < count; i++) {
    if (info.locations[i].area == 0 || (info.locations[i].area->flags & 4))
      break;
    if (i != current && info.locations[i].complete == 0)
      break;
    last = i;
  }
  return last;
}

// FUNCTION: LEGOBATMAN 0x00679810
void WorldMapBase::parse_worldmap_start(NUFPAR *fp) {
  WorldMapBase *map = pCurrentLoadDataMap;
  map->info.current_location = 0;
  map->info.location_count = 0;
  NuStrCpy(map->background_name, "");
}

// FUNCTION: LEGOBATMAN 0x00679840
void WorldMapBase::parse_worldmap_end(NUFPAR *fp) {}

// FUNCTION: LEGOBATMAN 0x00679850
void WorldMapBase::parse_levelpath(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(pCurrentLoadDataMap->level_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x006798a0
void WorldMapBase::parse_reversedirection(NUFPAR *fp) {
  pCurrentLoadDataMap->reverse_direction = 1;
}

// FUNCTION: LEGOBATMAN 0x006798b0
void WorldMapBase::parse_zoomplaybackminmax(NUFPAR *fp) {
  pCurrentLoadDataMap->info.zoom_playback_min = NuFParGetFloat(fp);
  pCurrentLoadDataMap->info.zoom_playback_max = NuFParGetFloat(fp);
}

// FUNCTION: LEGOBATMAN 0x006798e0
void WorldMapBase::parse_zoominteractiveminmax(NUFPAR *fp) {
  pCurrentLoadDataMap->info.zoom_interactive_min = NuFParGetFloat(fp);
  pCurrentLoadDataMap->info.zoom_interactive_max = NuFParGetFloat(fp);
}

// FUNCTION: LEGOBATMAN 0x00679910
void WorldMapBase::parse_pointerradius(NUFPAR *fp) {
  pCurrentLoadDataMap->info.pointer_radius = NuFParGetFloat(fp);
}

// FUNCTION: LEGOBATMAN 0x00679930
void WorldMapBase::parse_magnificationfactor(NUFPAR *fp) {
  pCurrentLoadDataMap->info.magnification = NuFParGetFloat(fp);
}

// FUNCTION: LEGOBATMAN 0x00679950
void WorldMapBase::parse_colour_mainline(NUFPAR *fp) {
  WMCOLOUR_s colour;
  colour.r = NuFParGetFloat(fp) / 255.0f;
  colour.g = NuFParGetFloat(fp) / 255.0f;
  colour.b = NuFParGetFloat(fp) / 255.0f;
  pCurrentLoadDataMap->info.colour_mainline = colour;
}

// FUNCTION: LEGOBATMAN 0x006799c0
void WorldMapBase::parse_colour_nextlocationnode(NUFPAR *fp) {
  WMCOLOUR_s colour;
  colour.r = NuFParGetFloat(fp) / 255.0f;
  colour.g = NuFParGetFloat(fp) / 255.0f;
  colour.b = NuFParGetFloat(fp) / 255.0f;
  pCurrentLoadDataMap->info.colour_nextlocation = colour;
}

// FUNCTION: LEGOBATMAN 0x00679a30
void WorldMapBase::parse_mapimagefilename(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(pCurrentLoadDataMap->background_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00679a80
void WorldMapBase::parse_overlayimagefilename(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40)
    NuStrCpy(pCurrentLoadDataMap->overlay_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00679ad0
void WorldMapBase::parse_episodeid(NUFPAR *fp) {
  pCurrentLoadDataMap->episode_id = NuFParGetInt(fp);
}

// FUNCTION: LEGOBATMAN 0x00679af0
void WorldMapBase::parse_specialobjectname(NUFPAR *fp) {
  if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40 &&
      pCurrentLoadDataMap->transition_name[0] == 0)
    NuStrCpy(pCurrentLoadDataMap->transition_name, fp->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00679b40
void WorldMapBase::parse_mapimageaspectratio(NUFPAR *fp) {
  pCurrentLoadDataMap->info.map_aspect_ratio = NuFParGetFloat(fp);
}

// FUNCTION: LEGOBATMAN 0x00679b60
WorldMapLocation &WorldMapLocation::operator=(const WorldMapLocation &o) {
  pos = o.pos;
  v10 = o.v10;
  area = o.area;
  f24 = o.f24;
  type = o.type;
  i2c = o.i2c;
  open = o.open;
  complete = o.complete;
  id = o.id;
  scale = o.scale;
  scaling = o.scaling;
  owner = o.owner;
  return *this;
}

// FUNCTION: LEGOBATMAN 0x00679be0
void WorldMapBase::LoadSettings(char *name) {
  NUFPAR *fp = NuFParCreate(name);
  if (fp == 0) {
    Unk_00678b90(name);
    g_unk009c5870 = 1;
    return;
  }
  pCurrentLoadDataMap = this;
  NuFParPushCom(fp, WorldMap_ConfigKeywords);
  while (NuFParGetLine(fp)) {
    if (NuFParGetWord(fp))
      NuFParInterpretWord(fp);
  }
  NuFParDestroy((NuPadUnk006dd5b0 *)fp);
  pCurrentLoadDataMap = 0;
}

// FUNCTION: LEGOBATMAN 0x00679c70
f32 InteractiveDisplayManager::GetTimeSinceLastInput() {
  return m_oSingleton.time - m_oSingleton.last_input_time;
}

// FUNCTION: LEGOBATMAN 0x00679c90
void WorldMapBase::FUN_00679c90() { UpdateLocationNodesScale(0.0f, 1); }

// FUNCTION: LEGOBATMAN 0x00679ca0
void WorldMapBase::InitializePerm(char *name, variptr_u *buffer,
                                  variptr_u *buffer_end) {
  fade_end = 1.0f;
  alpha = 1.0f;
  fade_duration = 2.0f;
  pointer_pos.y = 0.5f;
  pointer_pos.x = 0.5f;
  pointer_pos.z = 0.0f;
  mode = 0;
  fade_mode = 0;
  LoadSettings(name);
  InteractiveDisplay::InitializePerm(name, buffer, buffer_end);
  mtl974 =
      DynamicMaterialManager::m_oSingleton.GetMaterial_Internal(NULL, NULL, 2);
  f34c = 0.005f;
  if (g_unk009c5a00)
    f350 = g_unk00968c74;
  else
    f350 = g_unk00968c74 * 0.5;
  pointer_scene = NULL;
  memset(pointer_mtls, 0, sizeof(pointer_mtls) + sizeof(angles));
  active = 1;
}

// FUNCTION: LEGOBATMAN 0x00679d90
void WorldMapBase::ZoomFull(f32 duration) {
  fade_duration = duration;
  fade_mode = 4;
  zoom_rate = 1.0f / f920;
  zoom_scale = info.zoom_interactive_max;
  fade_target = 0.0f;
  zoom_from = camera_pos;
  zoom_to = GetDefaultCameraPosition();
}

// GLOBAL: LEGOBATMAN 0x00968c10
Unk_00968c10_s g_unk00968c10 = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 128, 63}};
// GLOBAL: LEGOBATMAN 0x00968c60
extern f32 g_unk00968c60[4];

// FUNCTION: LEGOBATMAN 0x00679e40
void WorldMapBase::UpdatePointer(f32 dt) {
  i950 = -1;
  hover_area = 0;
  if (IsInteractiveMode() != 0 && IsCameraTransitioning() == 0) {
    f32 a = InteractiveDisplayManager::m_oSingleton.input_x;
    f32 b = InteractiveDisplayManager::m_oSingleton.input_y;
    if ((a < 0.0f && pointer_pos.x < (f64)0.1f) ||
        (a > 0.0f && pointer_pos.x > 1.0 - 0.1f))
      a = 0.0f;
    if ((b > 0.0f && pointer_pos.y < (f64)0.1f) ||
        (b < 0.0f && pointer_pos.y > 1.0 - 0.1f))
      b = 0.0f;
    VuVec target;
    target.x = a;
    target.y = -b;
    VuVec step;
    step.x = v940.x;
    step.y = v940.y;
    step.z = v940.z;
    target.x -= step.x;
    target.y -= step.y;
    target.z -= step.z;
    v940 += target * 10.0f * dt;
    v940.z = 0.0f;
    f32 len = PointerLength(v940);
    f32 max = 0.5f;
    if (len > max) {
      f32 s = max / len;
      v940 *= s;
    }
    pointer_pos += v940 * dt;
    VuVec limit = (*(VuVec *)&g_unk00968c10);
    NuVecMax((struct nuvec_s *)&pointer_pos, (struct nuvec_s *)&pointer_pos,
             (struct nuvec_s *)&limit);
    limit = *(VuVec *)g_unk00968c60;
    NuVecMin((struct nuvec_s *)&pointer_pos, (struct nuvec_s *)&pointer_pos,
             (struct nuvec_s *)&limit);
    f32 best = 2.0f;
    for (i32 i = 0; i <= info.location_count; i++) {
      if (info.locations[i].area == 0 || i == info.current_location)
        continue;
      if (info.locations[i].open == 0 && info.locations[i].complete == 0)
        continue;
      VuVec d = info.locations[i].pos - pointer_pos;
      d.z = 0.0f;
      d.x = GetDisplayAspectRatio() * d.x;
      f32 dist2 = d.LengthSq();
      if (dist2 >
          GetPointerRadiusWithMaxScale() * GetPointerRadiusWithMaxScale())
        continue;
      if (dist2 < best)
        best = dist2;
      if (dist2 == best) {
        i950 = i;
        hover_area = info.locations[i].area;
      }
    }
  }
  if (InteractiveDisplayManager::GetTimeSinceLastInput() > 0.0f ||
      fade_mode == 3 || fade_mode == 4) {
    if (i950 >= 0) {
      VuVec p = info.locations[i950].pos;
      VuVec d = p - pointer_pos;
      VuVec step = d * 0.02f;
      pointer_pos += step;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0067a360
void WorldMapBase::Update(f32 dt) {
  if (active == 0)
    return;
  InteractiveDisplay::Update(dt);
  if (Paused && !IsInteractiveMode())
    dt = 0.0f;
  UpdatePointer(dt);
  UpdateLocationNodesScale(dt, 0);
  UpdateDisplayCamera(dt);
  UpdateAlpha(dt);
}

// FUNCTION: LEGOBATMAN 0x0067a3e0
void WorldMapBase::ToggleInteractive(int a, int b) {
  i950 = -1;
  if (IsInteractiveMode() != 0) {
    if (a != 0) {
      FadeOut(0.6f);
      fade_target = fade_target - (f64)0.2f;
      return;
    }
    mode = 0;
    return;
  }
  UpdateLocationNodesScale(0.0f, 1);
  i924 = 0;
  i32 id;
  if (GetLastCompletedLocationId() + 1 < 0)
    id = 0;
  else
    id = GetLastCompletedLocationId() + 1;
  location_idx = id;
  f8b4 = GetTotalDistance(0, location_idx);
  v940.x = 0.0f;
  v940.y = 0.0f;
  v940.z = 0.0f;
  v940.w = 1.0f;
  if (b != 0)
    pointer_pos = info.locations[location_idx].pos;
  camera_pos = GetDefaultCameraPosition();
  f32 *v = &v900.x;
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 1.0f;
  mode = 1;
  fade_mode = 1;
  f920 = 1.0f / info.zoom_interactive_max;
  fade_end = 1.0f;
  fade_duration = 0.6f;
  fade_target = -0.0f;
  fade_from = alpha;
  UpdateDisplayCamera(0.0f);
}

// FUNCTION: LEGOBATMAN 0x0067a590
void WorldMapBase::parse_location(NUFPAR *fp) {
  WorldMapBase *map = pCurrentLoadDataMap;
  WorldMapInfo *info = &map->info;
  WorldMapLocation *loc = &info->locations[info->location_count];
  WorldMapLocation tmp;
  tmp.pos.z = 0.0f;
  tmp.pos.y = 0.0f;
  tmp.pos.x = 0.0f;
  tmp.v10.z = 0.0f;
  tmp.v10.y = 0.0f;
  tmp.v10.x = 0.0f;
  tmp.f24 = 20.0f;
  tmp.scale = 1.0f;
  info->location_count++;
  tmp.area = 0;
  tmp.complete = 0;
  tmp.open = 0;
  tmp.type = 0;
  tmp.open = 0;
  tmp.complete = 0;
  tmp.i2c = -1;
  tmp.id = -1;
  tmp.scaling = 0;
  *loc = tmp;
  loc->owner = map;
  while (NuFParGetWord(fp) != 0) {
    if (NuStrICmp(fp->word_buf, "position") == 0) {
      loc->pos.x = NuFParGetFloat(fp);
      loc->pos.y = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "nameoffset") == 0) {
      loc->v10.x = NuFParGetFloat(fp);
      loc->v10.y = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "levelfilename") == 0 &&
               NuFParGetWord(fp) != 0) {
      loc->area = Area_FindByName(fp->word_buf, 0);
      if (loc->area != 0 && (loc->area->flags & 0x40) != 0)
        info->current_location = info->location_count - 1;
    } else if (NuStrICmp(fp->word_buf, "levelloadtime") == 0) {
      loc->f24 = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "nextleggoby") == 0 &&
               NuFParGetWord(fp) != 0) {
      if (NuStrICmp(fp->word_buf, "GOBY_BIPED") == 0)
        loc->type = 1;
      else
        loc->type = NuStrICmp(fp->word_buf, "GOBY_TELEPORT") == 0 ? 2 : 0;
    } else if (NuStrICmp(fp->word_buf, "arriveatbycutscene") == 0) {
      loc->i2c = NuFParGetInt(fp);
    } else if (NuStrICmp(fp->word_buf, "cutscenelocationid") == 0) {
      loc->id = NuFParGetInt(fp);
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00679840(f32 *v, f32 a, i32 i) {
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_00679840(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00678bf0(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_00678c50(f32 *v) { v[13] = NuVecMagSqrInline(v); }

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_00678cb0(f32 *v) {
  NuVecMinInline(v, v + 4, v + 8);
  NuVecMaxInline(v, v + 4, v + 8);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00678be0(f32 *v, i32 i) { NuVec4ZeroW1Inline(v + 12); }

// FUNCTION: LEGOBATMAN 0x0067a7e0
void Unk_0067a7e0(void) {}
