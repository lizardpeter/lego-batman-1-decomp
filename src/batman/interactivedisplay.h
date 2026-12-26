#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "nuvec4class.h"

struct WORLDINFO_s;
struct VuVec;
struct numtl_s;
struct nuvec_s;
struct vufnt_s;

extern vufnt_s *InteractiveDisplayQFont3DZ;

// Four-float vector storage passed to the curve and circle primitives
// (Mac: _vuv_s). VuVec adds operators and 16-byte alignment.
struct _vuv_s {
  f32 x, y, z, w;
};

// Slot order from the PC vtable at 0x0085d75c; names of the inline ones from
// the Mac emission order (ActivateLevel, GetDoesLevelLoadRender,
// GetUsesStrobePattern, GetUsesWhiteNoise, GetUsesInterlacePattern,
// GetUsesOverlayTexture, RenderWhenPaused, IsCameraTarget, IsInteractiveMode,
// LoadSettings, GetTextScaleMultiplier, IsCameraTransitioning), which the PC
// emission order follows.
class InteractiveDisplay {
public:
  InteractiveDisplay();
  char *Unk004f7000();
  i32 Unk004f6d40() const;

  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
  virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
  virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
  virtual void DumpLevel(WORLDINFO_s *world);                              // 3
  virtual i32 GetDoesLevelLoadRender() const;                              // 4
  virtual const char *GetClassNameA() const;                               // 5
  virtual i32 GetUsesStrobePattern() const;                                // 6
  virtual i32 GetUsesWhiteNoise() const;                                   // 7
  virtual i32 GetUsesInterlacePattern() const;                             // 8
  virtual i32 GetUsesOverlayTexture() const;                               // 9
  virtual void Update(f32 dt);                                             // 10
  virtual void Render();                                                   // 11
  virtual i32 ShouldUpdate() const;                                        // 12
  virtual i32 IsVisible() const;                                           // 13
  virtual i32 RenderWhenPaused() const;                                    // 14
  virtual i32 IsCameraTarget() const;                                      // 15
  virtual i32 IsInteractiveMode() const;                                   // 16
  virtual f32 GetDisplayAspectRatio() const;                               // 17
  virtual void LoadSettings(char *name);                                   // 18
  virtual f32 GetTextScaleMultiplier() const;                              // 19
  virtual void UpdateGameCamera(nuvec_s &pos, nuvec_s &target);            // 20
  virtual i32 IsCameraTransitioning() const;                               // 21

  i32 InGameSpecialExists_LevelLoadOnly(WORLDINFO_s *world);
  static numtl_s *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
  numtl_s *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character,
                                    i32 alt) const;
  numtl_s *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
  f32 GetMinPlayerDistance() const;
  void UpdateWhiteNoise(f32 dt);
  void UpdateBackgroundAlpha(f32 dt);
  void UpdateInGameSurfaceData();

  void TransformDisplayToWorld(VuVec &out, VuVec const &in) const;
  void TransformDisplayToLocal(VuVec &out, f32 x, f32 y, f32 z) const;
  void TransformDisplayToScreen(VuVec &out, f32 x, f32 y, f32 z) const;
  __declspec(noinline) void PrimAddXYZ(f32 x, f32 y, f32 z) const;
  void RenderRectangle(VuVec const &pos, VuVec const &size, u32 colour,
                       numtl_s *mtl, f32 depth, i32 flag) const;
  void RenderRectangle(VuVec const &pos, f32 width, f32 height,
                       u32 const &colour, numtl_s *mtl, f32 depth) const;
  void RenderSquare(VuVec const &pos, f32 size, u32 const &colour, numtl_s *mtl,
                    f32 depth) const;
  void RenderSolidCircle(_vuv_s const &c, f32 r, i32 segs, numtl_s *mtl,
                         u32 colour) const;
  void RenderOutlineCircle(_vuv_s const &c, f32 r, f32 width, i32 segs,
                           numtl_s *mtl, u32 colour);
  void RenderCurve(_vuv_s *pts, i32 count, i32 p3, f32 width, f32 p5,
                   numtl_s *mtl, u32 colour, i32 closed, i32 aspect,
                   VuVec const *cap_a, VuVec const *cap_b);
  void RenderLine(_vuv_s const &a, _vuv_s const &b, f32 f, u32 c, numtl_s *d,
                  VuVec const *e, VuVec const *g);
  void RenderCharacterIcon(i32 slot, f32 x, f32 y, f32 depth, f32 h, i32 frame,
                           f32 alpha, f32 alpha2, i32 u0,
                           nuhspecial_s *u1) const;
  i32 RenderText(char *str, VuVec const &pos, f32 lh, i32 p5, u8 p6, u8 p7,
                 u8 p8, u8 p9, u8 wrap, i32 nodraw) const;
  void RenderWhiteNoise(f32 alpha) const;
  void RenderStrobePattern();
  void RenderInterlacePattern();
  void RenderOverlay();
  void RenderBackground(u8 p2, u8 p3, u8 p4, numtl_s *mtl);
  static u32 MakeColour32(u8 r, u8 g, u8 b, u8 a, numtl_s *mtl, i32 flag);
  void FUN_00512eb0(f32 level, numtl_s *mtl);

  void Unk005c3f20(const _vuv_s &v);
  static const char *Unk005c3f50();
  char *Unk005c3f60();
  numtl_s *Unk005c3f70() const;
  char *Unk005c3f80();
  u8 Unk005c3f90() const;
  void Unk005c3fd0(void *a, void *b);

  // Inferred field names. Vector storage is kept separate from the
  // translation units' local definitions of the VuVec operators.
  // The vfptr is padded to 16 bytes for the aligned vector members.
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  nuhspecial_s screen;        // 0x090
  f32 f9c;                    // 0x09c
  f32 fa0;                    // 0x0a0
  u8 pad0a4[0xb0 - 0xa4];
  f32 vb0[4];    // 0x0b0
  f32 vc0[4];    // 0x0c0
  NUVEC4 vd0;    // 0x0d0
  f32 e0[4];     // 0x0e0
  f32 f0[4];     // 0x0f0
  _vuv_s v100;   // 0x100
  f32 v110[4];   // 0x110
  f32 m120[16];  // 0x120
  f32 m160[16];  // 0x160
  f32 f1a0;      // 0x1a0
  u8 pad1a4[0x1b0 - 0x1a4];
  f32 v1b0[4];                // 0x1b0
  f32 v1c0[4];                // 0x1c0
  f32 v1d0[4];                // 0x1d0
  f32 v1e0[4];                // 0x1e0
  f32 v1f0[4];                // 0x1f0
  _vuv_s v200;                // 0x200
  _vuv_s v210;                // 0x210
  f32 f220;                   // 0x220
  i32 i224;                   // 0x224
  i32 i228;                   // 0x228
  f32 depth;                  // 0x22c
  i32 reverse_direction;      // 0x230
  f32 f234;                   // 0x234
  f32 f238;                   // 0x238, strobe phase
  char background_name[0x40]; // 0x23c
  char overlay_name[0x40];    // 0x27c
  numtl_s *mtl_a;             // 0x2bc
  numtl_s *mtl_b;             // 0x2c0
  numtl_s *interlace_mtl;     // 0x2c4
  numtl_s *strobe_mtl;        // 0x2c8
  numtl_s *white_noise_mtl;   // 0x2cc
  u16 noise[50];              // 0x2d0
  f32 f334;                   // 0x334
  f32 transition;             // 0x338
  i32 i33c;                   // 0x33c
};

// vtable 0x0085d9f4.
class LightFlickerOverlay : public InteractiveDisplay {
public:
  LightFlickerOverlay();
  i32 Unk004f74d0() const;
  virtual const char *GetClassNameA() const;
  virtual i32 IsVisible() const;
  virtual i32 ShouldUpdate() const;
  void Unk00512060(f32 value);
  void Unk00512070(f32 value);
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  virtual void Update(f32 dt);
  virtual void Render();

  f32 f340;     // 0x340
  f32 f344;     // 0x344
  f32 f348;     // 0x348
  f32 f34c;     // 0x34c
  numtl_s *mtl; // 0x350
};

// Mac: LoadScreenDisplay (same file on the Mac, right after
// LightFlickerOverlay).
class LoadScreenDisplay : public InteractiveDisplay {
public:
  void Unk00512560();
  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  virtual void Update(f32 dt);
  virtual void Render();

  static i32 m_bForceAllVisible;
};
