#pragma once
// What other files use of nu2api/nu3d/pc/NuMovieGrab_PC.cpp.

#include "../../nucore/common.h"

struct MovieGrabSrc;
struct PC_GEOMETRY_OUTPUT;
struct PC_GEOMETRY_SORT_ITEM;
struct RndrGlobal;
struct Unk006e9c90Arg;
struct nueffecttex_s;
struct Unk6eaf10;
struct nuvec_s;

struct numoviegrabinfo_s;

i32 NuMovieGrabAttachFrameBuffer(numoviegrabinfo_s *info);
void NuMovieGrabDetachFrameBuffer(numoviegrabinfo_s *info);
i32 NuMovieGrabGetFrame(numoviegrabinfo_s *info);
void NuMovieGrabClear(u32 flags, u32 color, f32 z);
i32 FUN_006e9250(char *p, i32 arg);
i32 FUN_006e9280(char *p);
u8 FUN_006e9c90(i32 a, Unk006e9c90Arg *b, i32 *c);
i32 PcUpdateGeometryDistances(PC_GEOMETRY_OUTPUT *output,
                              PC_GEOMETRY_SORT_ITEM *items, i32 count);
i32 NuMovieGrabCopyEntries(MovieGrabSrc *src, PC_GEOMETRY_OUTPUT *dest,
                           i32 count);
void FUN_006ea4b0(nueffecttex_s *obj);
void MovieGrab_CreateQuadVB(void);
void NuDisplayListResetStateCache(Unk6eaf10 *o);
extern "C" void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1,
                                             nuvec_s *a2, nuvec_s *a3,
                                             nuvec_s *a4, nuvec_s *a5);
void *FUN_006eb5c0(RndrGlobal *o);
void *FUN_006eb650(RndrGlobal *o);
void *FUN_006eb680(RndrGlobal *o);
extern "C" void RndrStateSetConstAlphaTint(i32 a, i32 b, f32 c, f32 *v);
extern "C" i32 NuRndrSetAmbientLightPS(nuvec_s *colour);
// One thread's part of the work.
struct Unk006e94b0Arg {
  i32 index;
  u32 start;
  u32 end;
  u32 done;
};
i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz,
                          i32(__stdcall *fn)(void *));
i32 __stdcall FUN_006e92e0(Unk006e94b0Arg *a);
i32 __stdcall FUN_006e94b0(Unk006e94b0Arg *a);
