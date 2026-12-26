#pragma once
// What other files use of nu2api/nu3d/numainfilter_gen_unk.cpp.

#include "../nucore/common.h"

struct Unk_006ff540Arg;
struct Blk28;
struct FilterParamsSrc;
struct Unk6ff680Params;
struct Unk006fe540Shaders;
struct nueffecttex_s;

void Unk_006ffb10(u32, u32);
void Unk_006ffb40(void);
void FUN_007000d0(nueffecttex_s *info, i32 lod, nueffecttex_s *tex0, i32 nib,
                  Unk006fe540Shaders *shaders, nueffecttex_s *tex1);
void Unk_006fcea0(...);
void Unk_006fceb0(...);
i32 Unk_006fcec0(...);
void Unk_006fced0(...);
void FUN_006ff1a0(i32 flag);
void FUN_006ff600(i32 a, f32 b, f32 c, i32 d);
void FUN_006ff680(Unk6ff680Params *p);
void FUN_006ff7c0(i32 final_pass);
void FilterParamsSet(FilterParamsSrc *s);
i32 NuPostEffectIsInitialised(u32 mask);
void NuPostEffectReset(void);
void NuPostFiltersResetAll(void);
void Unk_006ff500(Blk28 *src);
void Unk_006ff540(Unk_006ff540Arg *a);
void Unk_006ff660(i32 v);
