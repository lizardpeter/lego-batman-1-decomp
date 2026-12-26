// batman/unk_00511a40.cpp: IconSlideMenu (Mac), original filename unknown.

#include "shopcomputer.h"
#include "worldinfo_unk.h"

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <math.h>

// FUNCTION: LEGOBATMAN 0x00511a40
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00511a40(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// FUNCTION: LEGOBATMAN 0x00511a70
void IconSlideMenu::SetIcon(i32 i, numtl_s *icon) { SetIconInline(i, icon); }

// GLOBAL: LEGOBATMAN 0x00945924
static f32 g_unk00945924 = 0.8f;

// FUNCTION: LEGOBATMAN 0x00511a90
f32 Unk_00511a90(void) { return 1.6f; }

// FUNCTION: LEGOBATMAN 0x00511aa0
void IconSlideMenu::InitializeLevel(WORLDINFO_s *world, i32 n, numtl_s *icon) {
  i32 i;
  world->buf104.addr = (world->buf104.addr + 0xf) & 0xfffffff0;
  icons = (numtl_s **)world->buf104.addr;
  world->buf104.addr = (world->buf104.addr + n * 4 + 0xf) & 0xfffffff0;
  sizes = (f32 *)world->buf104.addr;
  world->buf104.addr += n * 4;
  target_alpha = 0.0f;
  f8 = 0.0f;
  f18 = 0.0f;
  f1c = 0.0f;
  count = n;
  selected = 0;
  for (i = selected; i < count; i++) {
    sizes[i] = g_unk00945924;
    icons[i] = icon;
  }
}

extern const f64 g_unk00851130;
extern const f64 g_unk00851088;
extern const f32 g_unk00859ad4;
extern const f32 g_unk00945a0c;
extern const f32 g_unk00945a08;
f32 SeekValF(f32 current, f32 target, f32 step);

// Steam's scales the rates by dt; GOG's passes a step a frame, out of smaller
// values of the same variables
#ifdef LB1_GOG
#define UNK00511B40_RATE(steam, gog) (gog)
#else
#define UNK00511B40_RATE(steam, gog) (steam)
#endif

// FUNCTION: LEGOBATMAN 0x00511b40
void IconSlideMenu::Update(f32 dt) {
  for (i32 i = 0; i < count; i++) {
    sizes[i] = SeekValF(sizes[i], i == selected ? g_unk00859ad4 : g_unk00945924,
                        UNK00511B40_RATE(dt * g_unk00945a0c, g_unk00945a0c));
  }
  switch (mode) {
  case 1:
    f1c = f1c - dt * 5.0;
    f1c = f1c < g_unk00851130 ? 0.0f : f1c;
    if (f1c == 0.0f && (f64)0.999f <= f8)
      mode = 0;
    target_alpha = 1.0f;
    break;
  case 3:
    f1c = 0.0f;
    target_alpha = 1.0f;
    if (mode == 3 && f8 >= (f64)0.999f)
      mode = 0;
    break;
  case 2:
    f1c = 5.0 * dt + f1c;
    f1c = g_unk00851088 < f1c ? 1.0f : f1c;
    if (f1c == 1.0f && f8 <= 0.001f)
      mode = 0;
    target_alpha = 0.0f;
    break;
  case 4:
    target_alpha = 0.0f;
    if (mode == 4 && f8 <= 0.001f)
      mode = 0;
    break;
  }
  f8 = SeekValF(f8, target_alpha, UNK00511B40_RATE(dt * 1000.0, 10.0f));
  f32 inv = 1.0f / (f32)count;
  f32 d = inv * (f32)selected;
  target_offset = d;
  f32 t = d - f18;
  if (NuFabs(t - 1.0f) < NuFabs(t)) {
    f18 = f18 + 1.0f;
  } else if (NuFabs(t + 1.0f) < NuFabs(t)) {
    f18 = f18 - 1.0f;
  }
  f18 = SeekValF(f18, d, UNK00511B40_RATE(g_unk00945a08 * dt, g_unk00945a08));
}
