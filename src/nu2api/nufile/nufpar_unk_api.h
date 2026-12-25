#pragma once
// What other files use of nu2api/nufile/nufpar_unk.cpp.

#include "../nucore/common.h"

struct nufpar_s;

extern "C" f32 NuFParGetFloat(nufpar_s *parser);
extern "C" i32 NuFParGetInt(nufpar_s *parser);
extern "C" i32 NuFParInterpretWord(nufpar_s *parser);
extern "C" nufpar_s *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
