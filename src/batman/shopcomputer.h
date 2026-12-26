#pragma once

#include "interactivedisplay.h"

struct GIZMO_s;
struct nufpar_s;

struct ANIMPACKET_s {
  u8 pad[0x48];
};

// vtable 0x0085d96c. Names of the character arrays inferred from
// SecurityCamera::UpdateCharacters and SecurityCamera::RenderCharacters.
class SecurityCamera : public InteractiveDisplay {
public:
  SecurityCamera();
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 GetUsesOverlayTexture() const;
  virtual i32 GetUsesWhiteNoise() const;
  virtual i32 IsCameraTarget() const;
  virtual i32 RenderWhenPaused() const;

  virtual void Update(f32 dt);
  virtual void Render();
  void RenderCharacters();
  void RenderTint();
  void UpdateCharacters(f32 dt);

  // GLOBAL: LEGOBATMAN 0x00945bf4
  static f32 m_noFocusCameraTime;

  // Local names, inferred from InitializePerm and the focus calls in
  // Hub_Update.
  enum SecurityCameraType { NoFocus = 0, Hologram = 1, Projector = 2 };
  static SecurityCameraType m_focusCameraType;
  static i32 m_bFocusCameraWhiteNoise;
  static i32 m_bFocusCameraBeginStatic[2];
  static SecurityCameraType GetTypeWithCameraFocus();
  static void SetTypeWithCameraFocus(SecurityCameraType type, i32 white_noise);
  void ActivateLevel(WORLDINFO_s *world);
  void InitializeLevel(WORLDINFO_s *world);
  void DumpLevel(WORLDINFO_s *world);
  static i32 AllowPlayerDropOut();
  static f32 FUN_00512f20();
  static i32 AreVillainLevelsAvailable();
  void InitializePerm(SecurityCameraType type, variptr_u *buffer,
                      variptr_u *buffer_end);

  ANIMPACKET_s anim[2]; // 0x340
  i32 *ids;             // 0x3d0
  char *a[2];           // 0x3d4
  char *b[2];           // 0x3dc
  f32 f3e4;             // 0x3e4
  f32 f3e8;             // 0x3e8
  i32 kind;             // 0x3ec, 1 = hologram
  numtl_s *mtl3f0;      // 0x3f0
  numtl_s *mtl3f4;      // 0x3f4
  u8 b3f8;              // 0x3f8
  u8 pad3f9[3];
  GIZMO_s *lever; // 0x3fc
  i32 i400;       // 0x400
};

// Mac names of both classes, InitializeLevel and Update. The inline
// accessors and field names are inferred from the shop's use of them.
class IconSlideMenu {
public:
  IconSlideMenu();
  void InitializeLevel(WORLDINFO_s *world, i32 n, numtl_s *icon);
  void Update(f32 dt);
  void SetIcon(i32 index, numtl_s *icon);
  void SetIconInline(i32 index, numtl_s *icon) { icons[index] = icon; }
  void SetIndex(i32 idx, i32 update_ratio);
  void ResetScroll(i32 on);
  void ResetScroll() {
    f1c = 1.0f;
    f8 = 0.0f;
  }
  numtl_s *GetIcon(i32 idx) const;
  i32 GetIndex() const;
  f32 GetOffset() const;
  f32 GetAlpha() const;
  f32 GetScroll() const;
  i32 GetCount() const;
  f32 GetScale(i32 idx) const;
  bool IsMode1Or3() const;
  void SetMode(i32 mode);
  i32 IsOpen() const;
  i32 IsVisible() const;

  numtl_s **icons;   // 0x00
  i32 count;         // 0x04
  f32 f8;            // 0x08
  f32 target_alpha;  // 0x0c
  f32 *sizes;        // 0x10
  f32 target_offset; // 0x14
  f32 f18;           // 0x18
  f32 f1c;           // 0x1c
  i32 selected;      // 0x20
  i32 mode;          // 0x24
};

class ShopBarChart {
public:
  void Update(f32 dt);
  i32 GetBest() const;
  f32 GetValue(i32 idx) const;

  f32 cur[6];
  f32 tgt[6];
  i32 best;
};

// ShopComputer vtable 0x0085d8f4.
class ShopComputer : public InteractiveDisplay {
public:
  ShopComputer();
  virtual const char *GetClassNameA() const;
  virtual i32 GetUsesWhiteNoise() const;
  virtual i32 GetUsesInterlacePattern() const;
  virtual i32 GetUsesOverlayTexture() const;
  virtual i32 RenderWhenPaused() const;
  virtual i32 IsInteractiveMode() const;
  virtual i32 IsCameraTransitioning() const;
  virtual i32 IsVillainMode() const; // 22
  virtual void Render();
  static i32 IsAnyMenuChanging();
  i32 IsMenuChanging();
  i32 GetHighlightedMenuItemId() const;
  u8 ScaledByte() const;
  void RenderWhiteNoise() const;
  void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
  void InitializeLevel(WORLDINFO_s *world);
  void ActivateLevel(WORLDINFO_s *world);
  void DumpLevel(WORLDINFO_s *world);
  static void parse_reversedirection(struct nufpar_s *fp);
  static void parse_levelpath(struct nufpar_s *fp);
  static void parse_bgimagefilename(struct nufpar_s *fp);
  static void parse_overlayimagefilename(struct nufpar_s *fp);
  static void parse_specialobjectname(struct nufpar_s *fp);
  static void parse_villainmode(struct nufpar_s *fp);
  void LoadSettings(char *name);
  i32 RenderInfoText(const char *a, const char *s, i32 f) const;
  void RenderCostText(u32 score, f32 x, f32 y, f32 scale, f32 spacing,
                      f32 alpha) const;
  void Update(f32 dt);
  void RenderItemsCutscenes();
  void RenderCodeText(char *s, const VuVec &pos, f32 scale, u8 sel) const;
  void RenderItemsGeneric();
  void RenderItemsHints();
  void RenderCostText(u32 score) const;
  void RenderMainMenu();
  void RenderCoinTotal() const;
  void RenderItemsCodes();
  void RenderBarChart() const;
  void UpdateWhiteNoiseData();
  void RenderHackingScreen();

  i32 villain_mode;          // 0x340
  i32 i344;                  // 0x344
  ShopBarChart chart;        // 0x348
  f32 f37c;                  // 0x37c
  f32 f380;                  // 0x380
  numtl_s *mtl384;           // 0x384
  nugscn_s *icons_scene;     // 0x388
  IconSlideMenu main_menu;   // 0x38c
  IconSlideMenu submenus[6]; // 0x3b4
  IconSlideMenu *menu;       // 0x4a4
  f32 f4a8;                  // 0x4a8
  f32 icon_scale;            // 0x4ac
  f32 f4b0;                  // 0x4b0
  f32 f4b4;                  // 0x4b4
  char hacking_text[16];     // 0x4b8
  i32 i4c8;                  // 0x4c8
  f32 f4cc;                  // 0x4cc
  u8 pad4d0[4];
  f32 f4d4;         // 0x4d4
  f32 white_noise;  // 0x4d8
  f32 f4dc[6];      // 0x4dc
  numtl_s *mtls[9]; // 0x4f4
  numtl_s *mtl518;  // 0x518
  numtl_s *mtl51c;  // 0x51c
};
