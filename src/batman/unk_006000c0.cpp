// batman/, file unknown: InteractiveDisplayManager (Mac: the tail of
// InteractiveDisplay.cpp), 0x6000c0..0x6009c0.

#include "displaymaterials.h"
#include "interactivedisplay.h"
#include "interactivedisplaymanager.h"

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <string.h>

#include "../nu2api/nu3d/unk_006f3b70_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00600050
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00600070
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00600090
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x006000a0
static void NuPrimPopCoordSystemInline(void);

// Short name so match.py finds the long method names on one line.
typedef InteractiveDisplay IDISPLAY;

// GLOBAL: LEGOBATMAN 0x00aca638
InteractiveDisplayManager InteractiveDisplayManager::m_oSingleton;

// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;

void NuRndrEndScene();

// GLOBAL: LEGOBATMAN 0x029dcd40
extern i32 g_unk029dcd40; // coordinate-system stack depth
// GLOBAL: LEGOBATMAN 0x00b0bab8
extern i32 NuPrimCoordSystemStack[];

// FUNCTION: LEGOBATMAN 0x006000c0
InteractiveDisplayManager::InteractiveDisplayManager() {
  time = last_input_time = input_x = input_y = 0.0f;
  confirm = cancel = count = level_load_render = 0;
}

// FUNCTION: LEGOBATMAN 0x006000e0
void InteractiveDisplayManager::AddDisplay(InteractiveDisplay *display) {
  m_oSingleton.level_load_render |= display->GetDoesLevelLoadRender();
  m_oSingleton.displays[m_oSingleton.count++] = display;
}

// FUNCTION: LEGOBATMAN 0x00600110
void InteractiveDisplayManager::InitializeLevel(WORLDINFO_s *world) {
  m_oSingleton.was_paused = 0;
  for (i32 i = 0; i < m_oSingleton.count; i++)
    m_oSingleton.displays[i]->InitializeLevel(world);
}

// FUNCTION: LEGOBATMAN 0x00600150
void InteractiveDisplayManager::ActivateLevel(WORLDINFO_s *world) {
  for (i32 i = 0; i < m_oSingleton.count; i++)
    m_oSingleton.displays[i]->ActivateLevel(world);
}

// FUNCTION: LEGOBATMAN 0x00600180
void InteractiveDisplayManager::DumpLevel(WORLDINFO_s *world) {
  HiresTextureManager::DumpLevel(world);
  for (i32 i = 0; i < m_oSingleton.count; i++)
    m_oSingleton.displays[i]->DumpLevel(world);
}

#include "../gameapi/gamepads_unk.h"
#include "../nu2api/nu3d/nutexanm_gen_api.h"

// Raw view for UpdateInputs.

struct IDMPLAYER_s {
  u8 pad000[0x1fc];
  u8 flags1fc; // 0x1fc
};

// GLOBAL: LEGOBATMAN 0x00ab3960
struct GameObject_s;
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x0095f740
extern u32 g_unk0095f740;
// GLOBAL: LEGOBATMAN 0x0095f744
extern u32 g_unk0095f744;
// GLOBAL: LEGOBATMAN 0x0095f748
extern u32 g_unk0095f748;
// GLOBAL: LEGOBATMAN 0x0095f74c
extern u32 g_unk0095f74c;
// GLOBAL: LEGOBATMAN 0x0095f778
extern i32 g_unk0095f778;
// GLOBAL: LEGOBATMAN 0x0095f77c
extern i32 g_unk0095f77c;

// FUNCTION: LEGOBATMAN 0x006001c0
void InteractiveDisplayManager::UpdateInputs() {
  static const f32 deadzone = 0.3f;
  input_x = input_y = 0.0f;
  confirm = cancel = 0;
  for (i32 i = 0; i < 2; i++) {
    if (GamePad[i].input_ready && ((IDMPLAYER_s *)Player[i]) &&
        (((IDMPLAYER_s *)Player[i])->flags1fc & 0x80)) {
      if (GamePad[i].bound_pad->digital_buttons_pressed &
          ((u32)g_unk0095f778)) {
        confirm = 1;
      } else if (GamePad[i].bound_pad->digital_buttons_pressed &
                 ((u32)g_unk0095f77c)) {
        cancel = 1;
      } else {
        f32 x = GamePad[i].bound_pad->analog_left_x * 0.0078125 - 1.0;
        f32 y = GamePad[i].bound_pad->analog_left_y * 0.0078125 - 1.0;
        y *= -1.0;
        f32 ax = NuFabs(x);
        if (ax < deadzone)
          x = 0.0f;
        f32 ay = NuFabs(y);
        if (ay < deadzone)
          y = 0.0f;
        if (GamePad[i].bound_pad->digital_buttons & g_unk0095f740)
          input_y = input_y + 1.0f;
        else if (GamePad[i].bound_pad->digital_buttons & g_unk0095f744)
          input_y = input_y - 1.0f;
        else
          input_y = y + input_y;
        if (GamePad[i].bound_pad->digital_buttons & g_unk0095f748)
          input_x = input_x - 1.0f;
        else if (GamePad[i].bound_pad->digital_buttons & g_unk0095f74c)
          input_x = input_x + 1.0f;
        else
          input_x = input_x + x;
      }
      if (confirm || cancel || input_x != 0.0f || input_y != 0.0f)
        last_input_time = time;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00600370
void InteractiveDisplayManager::UpdateInternal(f32 dt) {
  if (Paused == 0) {
    time += dt;
    UpdateInputs();
    for (i32 i = 0; i < count; i++) {
      if (displays[i] != 0 && displays[i]->ShouldUpdate())
        displays[i]->Update(dt);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006003d0
InteractiveDisplay *InteractiveDisplayManager::GetTransitioningDisplay() {
  for (i32 i = 0; i < m_oSingleton.count; i++) {
    if (m_oSingleton.displays[i]->IsCameraTransitioning())
      return m_oSingleton.displays[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00600410
InteractiveDisplay *InteractiveDisplayManager::GetCameraTarget() {
  for (i32 i = 0; i < m_oSingleton.count; i++) {
    if (m_oSingleton.displays[i]->IsCameraTarget())
      return m_oSingleton.displays[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00600450
void InteractiveDisplayManager::UpdateCamera_Internal(nuvec_s &pos,
                                                      nuvec_s &target) {
  InteractiveDisplay *display = GetCameraTarget();
  if (display != 0)
    display->UpdateGameCamera(pos, target);
}

// clang-format off: match.py needs the name on the signature's first line.
// FUNCTION: LEGOBATMAN 0x00600470
IDISPLAY *InteractiveDisplayManager::IsDisplayOfClassInteractiveMode(
    char const *name) {
  // clang-format on
  i32 n = m_oSingleton.count;
  for (i32 i = 0; i < n; i++) {
    InteractiveDisplay *display = m_oSingleton.displays[i];
    if (display != 0 && NuStrICmp(display->GetClassNameA(), name) == 0 &&
        display->IsInteractiveMode())
      return display;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006004d0
i32 InteractiveDisplayManager::NumDisplaysOfClassRegistered(char const *name) {
  i32 found = 0;
  i32 n = m_oSingleton.count;
  for (i32 i = 0; i < n; i++) {
    InteractiveDisplay *display = m_oSingleton.displays[i];
    if (display != 0 && NuStrICmp(display->GetClassNameA(), name) == 0)
      found++;
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x00600530
IDISPLAY *InteractiveDisplayManager::GetDisplayOfClass(char const *name,
                                                       i32 index) {
  i32 found = 0;
  i32 n = m_oSingleton.count;
  for (i32 i = 0; i < n; i++) {
    InteractiveDisplay *display = m_oSingleton.displays[i];
    if (display != 0 && NuStrICmp(display->GetClassNameA(), name) == 0) {
      if (found == index)
        return display;
      found++;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;

// FUNCTION: LEGOBATMAN 0x00600590
IDISPLAY *InteractiveDisplayManager::IsDisplayOfClassPresent(char const *name) {
  if (WORLD == 0)
    return 0;
  i32 n = m_oSingleton.count;
  for (i32 i = 0; i < n; i++) {
    InteractiveDisplay *display = m_oSingleton.displays[i];
    if (display != 0 && NuStrICmp(display->GetClassNameA(), name) == 0 &&
        NuStrICmp(display->level_name, (char *)WORLD) == 0)
      return display;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00600600
void InteractiveDisplayManager::Render(i32 scene) {
  if (scene)
    NuRndrBeginScene(1);
  g_unk029dcd40++;
  FUN_006ef3d0(1);
  for (i32 i = 0; i < m_oSingleton.count; i++) {
    if (m_oSingleton.displays[i] != 0 &&
        ((Paused == 0 && m_oSingleton.was_paused == 0) ||
         m_oSingleton.displays[i]->RenderWhenPaused()) &&
        m_oSingleton.displays[i]->IsVisible())
      m_oSingleton.displays[i]->Render();
  }
  g_unk029dcd40--;
  FUN_006ef3d0(NuPrimCoordSystemStack[g_unk029dcd40]);
  if (scene)
    NuRndrEndScene();
  m_oSingleton.was_paused = Paused;
}

// FUNCTION: LEGOBATMAN 0x006006d0
void DynamicMaterialManager::InitializePerm(variptr_u *buf, variptr_u *end) {
  memset(m_oSingleton.mtls, 0, sizeof(m_oSingleton.mtls));
  memset(m_oSingleton.hashes_a, 0, sizeof(m_oSingleton.hashes_a));
  memset(m_oSingleton.hashes_b, 0, sizeof(m_oSingleton.hashes_b));
}

// FUNCTION: LEGOBATMAN 0x00600710
void HiresTextureManager::InitializePerm(variptr_u *buf, variptr_u *end) {
  memset(m_oSingleton.textures, 0, sizeof(m_oSingleton.textures));
}

// FUNCTION: LEGOBATMAN 0x00600730
void InteractiveDisplayManager::InitializePerm(variptr_u *buf, variptr_u *end) {
  m_oSingleton.was_paused = 0;
  HiresTextureManager::InitializePerm(buf, end);
  DynamicMaterialManager::InitializePerm(buf, end);
}

// FUNCTION: LEGOBATMAN 0x00600780
IDISPLAY *
InteractiveDisplayManager::IsDisplayOfClassRegistered(char const *name) {
  return GetDisplayOfClass(name, 0);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_006000c0(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00600090(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}
