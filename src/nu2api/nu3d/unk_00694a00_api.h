#pragma once
// What other files use of nu2api/nu3d/unk_00694a00.cpp.

#include "../nucore/common.h"

struct ShaderParamTableView;

void ShaderParamSetValuesByIndex(ShaderParamTableView *table, i32 index,
                                 i32 first_element, i32 count,
                                 const f32 *values);
void FUN_00694740(ShaderParamTableView *t, i32 index, i32 first_element,
                  i32 count, const f32 *values);
