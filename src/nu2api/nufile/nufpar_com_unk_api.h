#pragma once
// What other files use of nu2api/nufile/nufpar_com_unk.cpp.

#include "../nucore/common.h"

struct nufpar_s;
struct nufparpos_s;
struct nufpcomjmp_s;

extern "C" void NuFParGetPos(nufpar_s *parser, nufparpos_s *position);
extern "C" void NuFParSetPos(nufpar_s *parser, nufparpos_s *position);
extern "C" i32 NuFParPushCom(nufpar_s *parser, nufpcomjmp_s *commands);
extern "C" i32 NuFParPushCom2(nufpar_s *parser, nufpcomjmp_s *commands,
                              nufpcomjmp_s *commands2);
void Unk_006d24d0(...);
