// batman/unk_00477dd0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameapi_types.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

#include "../gameapi/unk_005d4570_api.h"

// FUNCTION: LEGOBATMAN 0x00477dd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00477dd0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include <stddef.h>

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// from saga-pc legogame/gamehint.cpp
// FUNCTION: LEGOBATMAN 0x00477e00
f32 CurrentHintAlpha(void) {
  f32 alpha;
  f32 fade_start;
  if (hintsys.active_hint == NULL) {
    return 0.0f;
  }
  alpha = 1.0f;
  if (hintsys.active_hint->display_duration > 0.0f) {
    fade_start = (f32)((f64)hintsys.active_hint->display_duration - 0.5);
    if (hintsys.display_elapsed >= fade_start) {
      alpha = 1.0f - (hintsys.display_elapsed - fade_start) /
                         (hintsys.active_hint->display_duration - fade_start);
      if (alpha <= 0.0f) {
        alpha = 0.0f;
      }
    }
  }
  return alpha * hintsys.alpha;
}

struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
struct HINT_s;
i32 PlayerToggle_UpdateHint(HINT_s *hint);
i32 FUN_005aae80(void);
i32 FUN_00649ec0(void);
i32 Unk_004f0a70(i16 *type);
i32 FUN_00641560(i16 *id);
struct HINT;
i32 Tag_UpdateHint(HINT *hint);
i32 Batarang_UpdateHint(void *hint);
i32 Fire_UpdateHint(HINT_s *hint);
i32 FUN_004910e0(i16 *arg);
i32 FUN_0062bc00(i16 *id);
i32 FUN_005d0a60(void);
i32 Unk_004ffa50(u16 *action);
struct Unk5cc900Obj;
i32 FUN_005cc900(Unk5cc900Obj *obj);
i32 FUN_0060b9f0(void);
struct Unk646ee0Obj;
i32 FUN_00646ee0(Unk646ee0Obj *obj);
i32 Levers_UpdateHint(void *hint);
struct Unk40c450Obj;
i32 FUN_0040c450(Unk40c450Obj *o);
i32 Unk_005f9f10(void);
i32 Unk5b98a0(void);
i32 Unk_PlayerHasPickupType(void);
i32 FUN_00510f50(void);
i32 FUN_00418980(i16 *ability);
i32 FUN_004fdfa0(i16 *id);
// GLOBAL: LEGOBATMAN 0x0093cde8
HINT g_unk0093cde8[59] = {
    {{{400, 0, -1, 0, 7.5f}}, 15.0f, {(i32(*)(HINT *))PlayerToggle_UpdateHint}},
    {{{401, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_005aae80}},
    {{{402, 0, -1, 0, 5.0f}}, 10.0f, {(i32(*)(HINT *))FUN_00649ec0}},
    {{{403, 1, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Unk_004f0a70}},
    {{{404, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Unk_004f0a70}},
    {{{405, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Unk_004f0a70}},
    {{{406, 0, -1, 0, 10.0f}}, 10.0f, {(i32(*)(HINT *))FUN_00641560}},
    {{{407, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_00641560}},
    {{{408, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Tag_UpdateHint}},
    {{{410, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Tag_UpdateHint}},
    {{{411, 0, -1, 0, 7.5f}}, 30.0f, {(i32(*)(HINT *))Batarang_UpdateHint}},
    {{{434, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Fire_UpdateHint}},
    {{{435, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_004910e0}},
    {{{436, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_0062bc00}},
    {{{437, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_005d0a60}},
    {{{438, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Fire_UpdateHint}},
    {{{439, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Unk_004ffa50}},
    {{{420, 1, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_005cc900}},
    {{{421, 1, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Tag_UpdateHint}},
    {{{422, 1, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Tag_UpdateHint}},
    {{{424, 1, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_0060b9f0}},
    {{{425, 1, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_00646ee0}},
    {{{426, 1, -1, 0, 10.0f}}, 10.0f, {(i32(*)(HINT *))Levers_UpdateHint}},
    {{{409, 1, -1, 0, 10.0f}}, 10.0f, {(i32(*)(HINT *))FUN_00641560}},
    {{{427, 1, -1, 0, 10.0f}}, 10.0f, {(i32(*)(HINT *))FUN_00641560}},
    {{{428, 1, -1, 0, 10.0f}}, 10.0f, {(i32(*)(HINT *))FUN_00641560}},
    {{{429, 1, -1, 0, 10.0f}}, 10.0f, {(i32(*)(HINT *))FUN_00641560}},
    {{{430, 1, -1, 0, 10.0f}}, 10.0f, {(i32(*)(HINT *))FUN_00641560}},
    {{{431, 1, -1, 0, 10.0f}}, 10.0f, {(i32(*)(HINT *))FUN_00641560}},
    {{{432, 1, -1, 0, 10.0f}}, 10.0f, {(i32(*)(HINT *))FUN_00641560}},
    {{{419, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_0040c450}},
    {{{433, 0, -1, 0, 6.0f}}, 5.0f, {(i32(*)(HINT *))Unk_005f9f10}},
    {{{440, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Fire_UpdateHint}},
    {{{441, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Unk_004ffa50}},
    {{{443, 0, -1, 0, 10.0f}}, 10.0f, {(i32(*)(HINT *))FUN_00641560}},
    {{{444, 0, -1, 0, 10.0f}}, 10.0f, {(i32(*)(HINT *))FUN_00641560}},
    {{{447, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Unk5b98a0}},
    {{{446, 0, -1, 0, 7.5f}}, 10.0f},
    {{{445, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Unk_PlayerHasPickupType}},
    {{{412, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Fire_UpdateHint}},
    {{{413, 0, -1, 0, 7.5f}}, 10.0f},
    {{{448, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))Fire_UpdateHint}},
    {{{449, 1, -1, 0, 7.5f}}, 10.0f},
    {{{487, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_00510f50}},
    {{{488, 0, -1, 0, 7.5f}}, 10.0f},
    {{{489, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_00418980}},
    {{{490, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_00418980}},
    {{{492, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_00418980}},
    {{{493, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_004fdfa0}},
    {{{494, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_004fdfa0}},
    {{{495, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_00418980}},
    {{{496, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_004fdfa0}},
    {{{497, 0, -1, 0, 7.5f}}, 10.0f},
    {{{498, 0, -1, 0, 7.5f}}, 10.0f, {(i32(*)(HINT *))FUN_004fdfa0}},
    {{{499, 0, -1, 0, 7.5f}}, 10.0f},
    {{{380, 0, -1, 0, 7.5f}}, 10.0f},
    {{{381, 0, -1, 0, 7.5f}}, 10.0f},
    {{{400, 0, -1, 100, 10.0f}}, 3.0f},
    {{{-1, 0, -1, 1000, 1.0f}}, 1.0f}};
// GLOBAL: LEGOBATMAN 0x00ac6f3c
const u8 *g_unk00ac6f3c;
extern i32 g_unk00960da8;
extern i32 g_unk00960dac;
extern i32 g_unk00960db0;
extern i32 g_unk00960db4;
extern i32 g_unk00960dbc;
extern i32 g_unk00960e38;
extern i32 g_unk00960e3c;
extern i32 g_unk00960da4;
extern i32 g_unk00960dc8;
extern i32 g_unk00960dcc;
extern i32 PushBlockHintId;
extern i32 g_unk00960e0c;
extern i32 g_unk00960e08;
extern i32 g_unk00960e68;
extern i32 g_unk00960e6c;
extern i32 g_unk00960e70;
extern i32 g_unk00960e74;
extern i32 g_unk00960e78;
extern i32 g_unk00960e7c;
extern i32 g_unk00960e80;
extern i32 g_unk00960e84;
extern i32 g_unk00960e8c;
extern i32 g_unk00960e90;
extern i32 g_unk00960e94;
extern i32 g_unk00960e98;
extern i32 g_unk00960e9c;
extern i32 g_unk00960ea0;
extern i32 g_unk00960ea4;
extern i32 g_unk00960ea8;
i32 g_unk00960eac = -1;
i32 g_unk00960eb0 = -1;
extern i32 g_unk00960eb4;
i32 g_unk00960eb8 = -1;
extern i32 g_unk00960ebc;
extern i32 g_unk00960ec0;
extern i32 g_unk00960ec8;
extern i32 g_unk00960ec4;
extern i32 g_unk00960e88;
extern i32 LEGOHINT_FREEPLAYTOGGLE;
extern i32 g_unk00960ecc;
i32 g_unk00960ed0 = -1;
extern i32 g_unk00960ed4;

// FUNCTION: LEGOBATMAN 0x00477ec0
void FUN_00477ec0(void) {
  g_unk00960da8 = 0x191;
  g_unk00960dac = 0x192;
  g_unk00960db0 = 0x194;
  g_unk00960db4 = 0x195;
  g_unk00960dbc = 0x197;
  g_unk00960e38 = 0x198;
  g_unk00960e3c = 0x19a;
  g_unk00960da4 = 0x1a4;
  g_unk00960dc8 = 0x1a5;
  g_unk00960dcc = 0x1a6;
  PushBlockHintId = 0x1a8;
  g_unk00960e0c = 0x1a9;
  g_unk00960e08 = 0x1aa;
  g_unk00960e68 = 0x196;
  g_unk00960e6c = 0x199;
  g_unk00960e70 = 0x1ab;
  g_unk00960e74 = 0x1ac;
  g_unk00960e78 = 0x1ad;
  g_unk00960e7c = 0x1ae;
  g_unk00960e80 = 0x1af;
  g_unk00960e84 = 0x1b0;
  g_unk00960e8c = 0x1b2;
  g_unk00960e90 = 0x1b3;
  g_unk00960e94 = 0x1b4;
  g_unk00960e98 = 0x1b5;
  g_unk00960e9c = 0x1b7;
  g_unk00960ea0 = 0x1b6;
  g_unk00960ea4 = 0x1b8;
  g_unk00960ea8 = 0x19c;
  g_unk00960eac = 0x1c0;
  g_unk00960eb0 = 0x1c1;
  g_unk00960eb4 = 0x1bf;
  g_unk00960eb8 = 0x1f1;
  g_unk00960ebc = 0x1e9;
  g_unk00960ec0 = 0x1ea;
  g_unk00960ec8 = 0x1ec;
  g_unk00960ec4 = 0x1ef;
  g_unk00960e88 = 0x1b1;
  LEGOHINT_FREEPLAYTOGGLE = 0x190;
  g_unk00960ecc = 0x1bb;
  g_unk00960ed0 = 0x1bc;
  g_unk00960ed4 = 0x1b9;
  HintSys_Setup_005d4d90(0, (iptr)g_unk0093cde8, (iptr)(((u8 *)Game_) + 0x7bc4),
                         3);
  (*(void **)&g_unk00ac6f3c) = Hint_FindHint(g_unk00960e88);
}
