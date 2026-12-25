#pragma once
// The shader compiler's stack allocator and growable text buffer, shared by the
// nu3d shader builder translation units.

#include "../nucore/common.h"
#include "../nucore/virtualstackallocator.h"
#include "nu3d_types.h"

struct ShaderLexicalSlice;
