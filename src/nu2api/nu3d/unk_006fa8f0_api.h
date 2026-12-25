#pragma once
// What other files use of nu2api/nu3d/unk_006fa8f0.cpp.

#include "../nucore/common.h"

struct Elem8_006fb5d0;

extern "C" i32 NuRndrSwapScreen(i32 mode);
Elem8_006fb5d0 *MoveBackward8(Elem8_006fb5d0 *first, Elem8_006fb5d0 *last,
                              Elem8_006fb5d0 *dest_end);
