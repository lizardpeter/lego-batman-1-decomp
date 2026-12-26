#pragma once

#include "../gameapi/area_unk.h"
#include "../nu2api/numath/nufloat.h"
#include "interactivedisplay.h"

struct nufpar_s;
class WorldMapBase;

// Mac: class VuVec.
struct __declspec(align(16)) VuVec : _vuv_s {
  VuVec() {}
  VuVec(f32 a, f32 b, f32 c) {
    x = a;
    y = b;
    z = c;
  }
  VuVec &operator=(const VuVec &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
  }
  VuVec &operator+=(const VuVec &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  VuVec &operator*=(f32 s) {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  f32 LengthSq() const { return x * x + y * y + z * z; }
  f32 Length() const { return NuFsqrt(LengthSq()); }
  VuVec &operator-=(const VuVec &v);
  VuVec operator/(f32 s) const;
  void SetOrigin();
  void Min(const VuVec &v);
  void Max(const VuVec &v);
};

// VC8 schedules the pointer geometry differently with LengthSq inlined.
static inline f32 PointerLength(const VuVec &v) {
  return NuFsqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// Mac: WorldMapLocation (0x50 bytes, 16 of them in WorldMapInfo).
struct WorldMapLocation {
  WorldMapLocation &operator=(const WorldMapLocation &o);

  // Local names for the accessors emitted at 0x518530 and 0x678d30.
  bool HasArea() const;
  i32 IsOpen() const;
  i32 IsComplete() const;
  const VuVec &GetPosition() const;
  AREADATA_s *GetArea() const;
  i32 GetId() const;
  i32 *GetType();

  VuVec pos;           // 0x00
  VuVec v10;           // 0x10
  AREADATA_s *area;    // 0x20
  f32 f24;             // 0x24
  i32 type;            // 0x28, 2 = not on the path
  i32 i2c;             // 0x2c
  i32 open;            // 0x30
  i32 complete;        // 0x34
  i32 id;              // 0x38
  f32 scale;           // 0x3c
  i32 scaling;         // 0x40
  WorldMapBase *owner; // 0x44
};

struct WMCOLOUR_s {
  f32 r, g, b;
};

struct WorldMapInfo {
  WorldMapInfo();

  i32 current_location; // 0x00
  u8 pad4[0x10 - 4];
  WorldMapLocation locations[16]; // 0x10
  i32 location_count;             // 0x510
  f32 map_aspect_ratio;           // 0x514
  f32 zoom_playback_min;          // 0x518
  f32 zoom_playback_max;          // 0x51c
  f32 zoom_interactive_min;       // 0x520
  f32 zoom_interactive_max;       // 0x524
  f32 pointer_radius;             // 0x528
  f32 magnification;              // 0x52c
  WMCOLOUR_s colour_mainline;     // 0x530
  WMCOLOUR_s colour_nextlocation; // 0x53c
  u8 pad548[8];
};

// vtable 0x0085d7e4: adds slots 22..24.
class WorldMapBase : public InteractiveDisplay {
public:
  WorldMapBase();
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 IsInteractiveMode() const;
  virtual char *GetPointerSpecialName(WORLDINFO_s *world, i32 pointer) const;
  virtual f32 GetPointerRadiusWithMaxScale() const;
  virtual f32 GetPointerRadiusWithScale() const;

  f32 Unk004f6fb0() const;
  i32 Unk004f7070() const;

  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  virtual void InitializeLevel(WORLDINFO_s *world);
  virtual void DumpLevel(WORLDINFO_s *world);
  virtual void Update(f32 dt);
  void RenderPointerSprite(f32 scale, f32 alpha);

  static void parse_worldmap_end(nufpar_s *fp);
  static void parse_levelpath(nufpar_s *fp);
  static void parse_location(nufpar_s *fp);
  static void parse_reversedirection(nufpar_s *fp);
  static void parse_zoomplaybackminmax(nufpar_s *fp);
  static void parse_zoominteractiveminmax(nufpar_s *fp);
  static void parse_pointerradius(nufpar_s *fp);
  static void parse_magnificationfactor(nufpar_s *fp);
  static void parse_colour_mainline(nufpar_s *fp);
  static void parse_colour_nextlocationnode(nufpar_s *fp);
  static void parse_mapimagefilename(nufpar_s *fp);
  static void parse_overlayimagefilename(nufpar_s *fp);
  static void parse_episodeid(nufpar_s *fp);
  static void parse_specialobjectname(nufpar_s *fp);
  static void parse_mapimageaspectratio(nufpar_s *fp);
  virtual void LoadSettings(char *name);
  static void parse_worldmap_start(nufpar_s *fp);
  i32 GetLocationId(int id) const;
  i32 GetLocationId(char *name) const;
  WorldMapLocation *GetLocation(AREADATA_s const *area);
  i32 GetLastCompletedLocationId() const;
  void GetMaxMinDestinationPosition(VuVec &mn, VuVec &mx) const;
  void SetAreaOpenComplete(i32 area_id, i32 open, i32 complete);
  void FadeIn(f32 duration, f32 target);
  void FadeOut(f32 duration);
  void UpdateAlpha(f32 dt);
  void UpdateLocationNodesScale(f32 dt, i32 reset);
  void FUN_00679c90();
  f32 GetTotalDistance(int from, int to);
  VuVec GetDefaultCameraPosition() const;
  void ZoomFull(f32 duration);
  void UpdatePointer(f32 dt);
  void UpdateDisplayCamera(f32 dt);
  void ToggleInteractive(int a, int b);
  void ZoomTo(i32 id, f32 duration, f32 scale);
  f32 GetPointerRadius() const { return info.pointer_radius; }
  i32 IsFading() const;
  i32 IsZooming() const;

  // Local names for the remaining inline accessors.
  const VuVec &GetPointerPos() const;
  i32 GetLocationCount() const;
  i32 GetCurrentLocationId() const;
  WorldMapLocation *GetLocationAt(i32 i);
  const WorldMapLocation *GetLocationAt(i32 i) const;
  f32 GetMaxInteractiveZoom() const;
  i32 IsFadingIn() const;
  i32 IsFadingOut() const;
  i32 IsZoomingToLocation() const;
  i32 IsZoomingFull() const;
  void Unk00678d20(f32 value);
  numtl_s *GetWhiteNoiseMaterial() const;
  void StepDepth();
  void ClearTransition();

  i32 active;     // 0x340
  i32 episode_id; // 0x344
  i32 mode;       // 0x348, 1 = interactive, 2 = playback
  f32 f34c;       // 0x34c
  f32 f350;       // 0x350
  u8 pad354[0x360 - 0x354];
  WorldMapInfo info; // 0x360
  i32 fade_mode;     // 0x8b0, 1/2 = fade in/out, 3/4 = zoom to location/full
  f32 f8b4;          // 0x8b4
  f32 fade_from;     // 0x8b8
  f32 alpha;         // 0x8bc
  f32 fade_end;      // 0x8c0
  f32 zoom_rate;     // 0x8c4
  f32 zoom_scale;    // 0x8c8
  VuVec zoom_from;   // 0x8d0
  VuVec zoom_to;     // 0x8e0
  f32 fade_target;   // 0x8f0
  f32 fade_duration; // 0x8f4
  u8 pad8f8[0x900 - 0x8f8];
  VuVec v900;       // 0x900
  VuVec camera_pos; // 0x910
  f32 f920;         // 0x920
  i32 i924;         // 0x924
  i32 location_idx; // 0x928
  u8 pad92c[0x930 - 0x92c];
  VuVec pointer_pos;        // 0x930
  VuVec v940;               // 0x940
  i32 i950;                 // 0x950, hovered location index
  AREADATA_s *hover_area;   // 0x954
  nugscn_s *pointer_scene;  // 0x958
  numtl_s *pointer_mtls[3]; // 0x95c
  i32 angles[3];            // 0x968
  numtl_s *mtl974;          // 0x974
  u8 pad978[8];
};

struct WMBEACON_s;

// vtable 0x0085d874.
class WorldMap : public WorldMapBase {
public:
  WorldMap();
  virtual i32 GetDoesLevelLoadRender() const;
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 GetUsesOverlayTexture() const;
  virtual i32 GetUsesWhiteNoise() const;
  virtual i32 IsCameraTransitioning() const;
  virtual i32 IsCameraTarget() const;
  virtual f32 GetPointerRadiusWithMaxScale() const;
  virtual f32 GetPointerRadiusWithScale() const;
  virtual f32 GetTextScaleMultiplier() const;
  virtual i32 IsVisible() const;

  virtual char *GetPointerSpecialName(WORLDINFO_s *world, i32 pointer) const;
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  virtual void InitializeLevel(WORLDINFO_s *world);
  virtual void ActivateLevel(WORLDINFO_s *world);
  virtual void Update(f32 dt);
  virtual void DumpLevel(WORLDINFO_s *world);
  virtual void Render();
  void RenderLocations();
  void RenderFadeLayer();
  void RenderSelectedLocationInfo();
  void RenderPointer();
  void UpdateOverallMode();
  void UpdateSelectedLocationInfo(f32 dt);
  i32 IsBeaconVisible(int index) const;
  void RenderMinikitInfo(const VuVec &pos, i32 count, f32 alpha);
  void RenderRedBrickInfo(const VuVec &pos, i32 alt, f32 alpha);
  void RenderTrueHeroInfo(const VuVec &pos, i32 a, i32 b, f32 alpha);

  // Local names for the colour helpers at 0x00518630 and 0x005186c0.
  u32 PackMainlineColour(u8 a) const;
  u32 PackNextLocationColour(u8 a) const;

  WMBEACON_s *beacons;                 // 0x980
  f32 pointer_scale;                   // 0x984
  f32 f988;                            // 0x988
  f32 location_depth;                  // 0x98c
  i32 i990;                            // 0x990
  numtl_s *mtl994;                     // 0x994, circle_a
  numtl_s *mtl998;                     // 0x998
  numtl_s *mtl99c;                     // 0x99c
  numtl_s *mtl9a0;                     // 0x9a0
  numtl_s *mtl9a4;                     // 0x9a4
  f32 f9a8;                            // 0x9a8
  f32 f9ac;                            // 0x9ac
  WorldMapLocation *loc9b0;            // 0x9b0
  WorldMapLocation *previous_location; // 0x9b4
  f32 f9b8;                            // 0x9b8
  char *obj9bc;                        // 0x9bc
  nugscn_s *scene;                     // 0x9c0
  numtl_s *icons[8];                   // 0x9c4
};
