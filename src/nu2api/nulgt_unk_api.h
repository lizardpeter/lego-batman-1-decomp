#pragma once
// What other files use of nu2api/nulgt_unk.cpp.

#include "nucore/common.h"

struct Unk720f40Special;
struct nudisplay_scene_view_s;
struct nudisplaylistitem_s;
struct nuvec_s;
struct nuwind_s;

extern "C" void NuWindAnimate(nuwind_s *wind, f32 frame_time);
void FUN_00720810(nudisplay_scene_view_s *sc, u32 *p);
void FUN_00720900(nudisplay_scene_view_s *sc);
extern "C" void NuDisplayListUpdateSpecial(Unk720f40Special *special);
extern "C" void NuDisplayListAnimateMtls(f32 frame_time);
extern "C" void NuDisplayListExecute(nudisplaylistitem_s *item,
                                     void (**handlers)(void *));
extern "C" void NuLgtLaser(i32 type, f32 width, f32 segment_length,
                           f32 width_wobble, nuvec_s *start, nuvec_s *delta,
                           i32 colour, f32 end_width, f32 length);
void FUN_00725880(u32 *cursor, i32);
void FUN_007216d0(void);
bool IsUnk720790Positive(i32 index);
void Unk_007207b0(void);
void Unk_007207c0(void);
