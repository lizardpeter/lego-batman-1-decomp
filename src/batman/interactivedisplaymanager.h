#pragma once

#include "../nu2api/nucore/common.h"

class InteractiveDisplay;
struct WORLDINFO_s;
struct nuvec_s;

class InteractiveDisplayManager {
public:
  InteractiveDisplayManager();
  static void AddDisplay(InteractiveDisplay *display);
  static void InitializeLevel(WORLDINFO_s *world);
  static void ActivateLevel(WORLDINFO_s *world);
  static void DumpLevel(WORLDINFO_s *world);
  void UpdateInputs();
  void UpdateInternal(f32 dt);
  static void Update(f32 dt);
  static f32 GetTimeSinceLastInput();
  static void UpdateCamera(nuvec_s &pos, nuvec_s &target);
  static InteractiveDisplay *GetTransitioningDisplay();
  static InteractiveDisplay *GetCameraTarget();
  void UpdateCamera_Internal(nuvec_s &pos, nuvec_s &target);
  static InteractiveDisplay *IsDisplayOfClassInteractiveMode(char const *name);
  static i32 NumDisplaysOfClassRegistered(char const *name);
  static InteractiveDisplay *GetDisplayOfClass(char const *name, i32 index);
  static InteractiveDisplay *IsDisplayOfClassPresent(char const *name);
  static void Render(i32 scene);
  static void InitializePerm(variptr_u *buf, variptr_u *end);
  static InteractiveDisplay *IsDisplayOfClassRegistered(char const *name);

  static InteractiveDisplayManager m_oSingleton;

  // Field names inferred from UpdateInputs and the callers.
  InteractiveDisplay *displays[16]; // 0x00
  i32 count;                        // 0x40
  f32 time;                         // 0x44
  f32 last_input_time;              // 0x48
  f32 input_x;                      // 0x4c
  f32 input_y;                      // 0x50
  i32 confirm;                      // 0x54
  i32 cancel;                       // 0x58
  i32 level_load_render;            // 0x5c
  i32 was_paused;                   // 0x60
};
