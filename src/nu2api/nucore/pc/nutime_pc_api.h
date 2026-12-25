#pragma once
// What other files use of nu2api/nucore/pc/nutime_pc.cpp.

#include "../common.h"

extern "C" void NuTimeGetTicksPS(u32 *low, u32 *high);
extern "C" i32 NuLanguageConsoleSelectable(i32 *);
