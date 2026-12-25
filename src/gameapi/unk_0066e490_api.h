#pragma once
// What other files use of gameapi/unk_0066e490.cpp.

#include "../nu2api/nucore/common.h"

struct Unk66e8b0Ent;
struct Unk66e8b0List;
struct Unk66e9c0World;
struct Unk66ebf0;
struct carry_plug_s;
struct numtx_s;
struct nuvec_s;

Unk66e8b0Ent *Plug_FindNearest(Unk66e8b0List *list, nuvec_s *pos, f32 *out_dist,
                               i32 filter, u32 mask, Unk66e8b0Ent *only);
void Plug_MakeDrawMtx(carry_plug_s *plug, numtx_s *matrix);
void Plugs_Update(Unk66e9c0World *world, void *, f32);
i32 Plug_Plug(Unk66ebf0 *p, i32 a, i32 b);
