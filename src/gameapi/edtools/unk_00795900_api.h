#pragma once
// What other files use of gameapi/edtools/unk_00795900.cpp.

#include "../../nu2api/nucore/common.h"

class EdStream;
struct numtx_s;
struct nuvec_s;

i32 Unk796a50(nuvec_s *p);
void Unk00797cb0(numtx_s *matrix, f32 half_height, f32 radius, f32 top_radius,
                 i32 segments, u32 colour, i32 cap_bottom, i32 cap_top);
void FUN_00799230(i32 type, void *dst, i32 unused, void *src);
void Unk007992a0(i32 type, void *dst, i32 unused, void *src, i32 size);
void FUN_00799300(EdStream &stream, void *data, i32);
void FUN_00799320(EdStream &stream, void *data, i32);
void FUN_00799340(EdStream &stream, void *data, i32);
