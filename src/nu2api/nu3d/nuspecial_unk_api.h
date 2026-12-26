#pragma once
// What other files use of nu2api/nu3d/nuspecial_unk.cpp.

#include "../nucore/common.h"

struct QFntUtf8Unk;
struct QFntViewUnk;
struct TEXTURE_ANIM_PROGRAM;
struct nugscn_s;
struct nugspline_s;
struct nuhspecial_s;
struct nuinstanim_s;
struct numtl_s;
struct numtx_s;
struct nuvec_s;
struct vucharidx_s;
struct vufnt_s;

i32 NuSpecialFindSubstr(nugscn_s *scene, nuhspecial_s *dest, char *pattern,
                        i32 capacity, i32 flags);
extern "C" nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
extern "C" numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
extern "C" char *NuSpecialGetName(nuhspecial_s *sp);
extern "C" void NuSpecialConstTint(i32 enabled, nuvec_s *tint);
extern "C" i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
extern "C" i32 NuSpecialGetOnScreenFn(nuhspecial_s *special);
extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" numtl_s *NuSpecialGetMtl(nuhspecial_s *special, i32 index);
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max);
extern "C" void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center,
                                   f32 *radius);
extern "C" f32 NuSpecialGetOriginRadius(nuhspecial_s *sp);
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern "C" nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
extern "C" i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
extern "C" nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
extern "C" void NuQFntPushPrintMode(u32 mode);
extern "C" void NuQFntPopPrintMode(void);
f32 NuQFntGetLengthScale(void);
f32 NuQFntGetHeightScale(void);
extern "C" void NuQFntPushCoordinateSystem(i32 mode);
extern "C" void NuQFntPopCoordinateSystem(void);
extern "C" u16 UnicodeToIndexFast(vucharidx_s *map, i32 count, u16 unicode);
extern "C" f32 NuQFntPrintLenW(QFntViewUnk *font, u16 *str);
f32 NuQFntStringWidthUTF8Unk(QFntUtf8Unk *font, char *str);
extern "C" f32 NuQFntHeight(vufnt_s *font);
extern "C" f32 NuQFntBaseline(vufnt_s *font);
extern "C" void NuQFntSet(vufnt_s *font);
extern "C" void NuQFntSetScale(vufnt_s *font, f32 x_scale, f32 y_scale);
extern "C" void NuQFntSetColour(vufnt_s *font, u32 colour);
extern "C" f32 NuQFntPrintLenV(QFntUtf8Unk *font, const char *fmt, char *args);
extern "C" void NuQFntMoveRS(void *stream, vufnt_s *font, f32 x, f32 y, f32 z);
extern "C" void NuQFntSetScale2d(vufnt_s *font, f32 x_scale, f32 y_scale);
void Unk_00711090(i32);
extern "C" void NuTexAnimProgInit(TEXTURE_ANIM_PROGRAM *program);
extern "C" void NuTexAnimProgAssembleEnd(TEXTURE_ANIM_PROGRAM *program);
extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name,
                             i32);
extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);
