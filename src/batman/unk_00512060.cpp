// batman/, file unknown: LightFlickerOverlay's out-of-line members
// (Mac: InitializePerm, Render, Update) and LoadScreenDisplay's,
// 0x512060..0x512620; the Mac keeps both classes in one file too.

#include "../nu2api/nucore/nuvuvec_inl.h"
#include "interactivedisplay.h"

#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

#include "../gameapi/gamepads_unk_api.h"
#include "../gameapi/terrain_unk_api.h"
#include "../nu2api/nu3d/nucamera_gen_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "hub_unk_api.h"
#include "unk_00512060_vars.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00511ea0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00511ec0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00511f80
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00511fa0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x00511fd0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x00512000
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// VuVec's inline member, which the files built without optimization call.
// SYNTHETIC: LEGOBATMAN 0x00512030 VuVec::operator*=
#pragma inline_depth(0)
void Unk_InlineUser_VuVec_00512030(VuVec *v) { *v *= 2.0f; }
#pragma inline_depth()

// FUNCTION: LEGOBATMAN 0x00512060
void LightFlickerOverlay::Unk00512060(f32 value) { depth = value; }

// FUNCTION: LEGOBATMAN 0x00512070
void LightFlickerOverlay::Unk00512070(f32 value) { f234 = value; }

// FUNCTION: LEGOBATMAN 0x00512080
void LightFlickerOverlay::InitializePerm(char *name, variptr_u *buf,
                                         variptr_u *end) {
  InteractiveDisplay::InitializePerm(name, buf, end);
  f34c = 0.0f;
  f344 = 0.0f;
  f340 = 0.0f;
  mtl = NuMtlCreateEx3D(1, 0);
  mtl->diffuse_r = 0.0f;
  mtl->diffuse_g = 0.0f;
  mtl->diffuse_b = 0.0f;
  mtl->attribs.z_mode = 3;
  mtl->attribs.alpha_mode = 1;
  mtl->attribs.filter_mode = 2;
  mtl->tex_id = 0;
  NuMtlUpdate(mtl);
}

struct Unk512150Vec {
  f32 x, y, z, w;
};
struct Unk512150Save {
  char pad0[0x7be4];
  f32 f7be4;
};
float NuRandFloat(void);
u32 NuRandInt(void);
float NuFmod(float a, float b);
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
// GLOBAL: LEGOBATMAN 0x00945a70
Unk_00945a70_s g_unk00945a70 = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 128, 63}};

// FUNCTION: LEGOBATMAN 0x00512150
void LightFlickerOverlay::Update(f32 dt) {
  InteractiveDisplay::Update(dt);
  f234 = 0.0f;
  f34c += dt;
  if (Hub_CheckPlayerFlag((WORLDINFO_s *)(WorldInfo_CurrentlyActive())) == 0) {
    return;
  }
  f32 v = 0.0f;
  if (f344 > 0.0f) {
    v = f340 + dt;
    f340 = v;
    f34c = 0.0f;
    v = v / f344;
    if (!(v < 1.0f)) {
      v = 1.0f;
      f340 = 0.0f;
      f344 = 0.0f;
    } else if (!(v > 0.0f)) {
      v = 0.0f;
    }
    v = (1.0f - NuFabs(NuSinApprox(0x4000 - (i32)(v * -32768.0)))) * f348;
  } else {
    f32 limit = NuRandFloat() * 20.0 + 10.0;
    if (f34c > limit) {
      f340 = 0.0f;
      f32 a = NuRandFloat() * (f64)0.45f + (f64)0.3f;
      f344 = a;
      f32 b = (a - (f64)0.3f) / (f64)0.45f;
      f348 = b * (f64)0.1f + (f64)0.1f;
      GameCam_NewShake(GameCam, f348 * 4.0, a * 1.5, 3.0f);
      __declspec(align(16)) Unk512150Vec pos = (*(Unk512150Vec *)&g_unk00945a70);
      GetUnk716ae0((nuvec_s *)&pos);
      i32 r = NuRandInt();
      f32 cosine = NuSinApprox(r + 0x4000);
      f32 sine = NuSinApprox(r);
      Unk512150Vec d;
      NuVec4Set(&d.x, sine, 0.0f, cosine, 1.0f);
      NuVecScaleInline(&d.x, &d.x, (f64)0.2f / f348);
      NuVecAddInline(&pos.x, &pos.x, &d.x);
      GameAudio_PlaySfx(0x83, (nuvec_s *)&pos, 0, 0);
    }
  }
  f32 w = (NuSinApprox(
               (i32)(NuFmod(((Unk512150Save *)Game_)->f7be4 * 35.0, 360.0f) *
                     (f64)(65536.0f / 360.0f))) +
           1.0) *
          (f64)0.05f;
  f234 = w + v;
}

// FUNCTION: LEGOBATMAN 0x00512500
void LightFlickerOverlay::Render() {
  depth = 0.0f;
  RenderBackground(0, 0, 0, mtl);
}

// GLOBAL: LEGOBATMAN 0x009cf56c
i32 LoadScreenDisplay::m_bForceAllVisible;

// FUNCTION: LEGOBATMAN 0x00512560
void LoadScreenDisplay::Unk00512560() { depth += 0.05f; }

// FUNCTION: LEGOBATMAN 0x00512580
void LoadScreenDisplay::InitializePerm(char *name, variptr_u *buf,
                                       variptr_u *end) {
  LoadSettings(name);
  InteractiveDisplay::InitializePerm(name, buf, end);
}

// FUNCTION: LEGOBATMAN 0x005125b0
void LoadScreenDisplay::Update(f32 dt) { InteractiveDisplay::Update(dt); }

// FUNCTION: LEGOBATMAN 0x005125d0
void LoadScreenDisplay::Render() {
  depth = 0.0f;
  RenderBackground(0, 0, 0, 0);
  depth += 0.05f;
  m_bForceAllVisible = 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00512060(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_00511fd0(f32 *v) { NuVecAddInline(v, v + 4, v + 8); }
