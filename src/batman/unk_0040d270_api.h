#pragma once
// What other files use of batman/unk_0040d270.cpp.

#include "../nu2api/nucore/common.h"

struct WORLDINFO_s;
struct GameObject_s;
struct BatarangRicochet40eb80;
struct GameObject_s;
struct Unk0040e190Obj;
struct Unk0040eee0Obj;
struct Unk40f480Obj;
struct WORLDINFO_s;
struct Unk40f840Obj;
struct nuvec_s;

i32 Unk_SelectIndex_0040e190(Unk0040e190Obj *obj);
void FUN_0040e830(char *o);
i32 FUN_0040eb80(BatarangRicochet40eb80 *batarang, nuvec_s *normal);
void Unk_0040eee0(Unk0040eee0Obj *o);
void SelectModeValues(i32 mode, i16 *a, i16 *b);
void FUN_0040f450(GameObject_s *o);
void Unk_0040f480(WORLDINFO_s *sys, Unk40f480Obj *obj);
void FUN_0040fc20(GameObject_s *o);
i32 FUN_004108c0(char *obj, nuvec_s *out);
i32 FUN_0040e790(char *obj);
void FUN_0040f1e0(void *data);
i32 Unk_0040f840(Unk40f840Obj *obj);
