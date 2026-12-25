#pragma once
// What other files use of nu2api/gamelib/listman_gen.cpp.

#include "../nucore/common.h"

struct nulst_s;
struct nulstnode_s;

extern "C" nulstnode_s *NuLstAllocTail(nulst_s *list);
extern "C" void NuLstFree(nulstnode_s *node);
extern "C" nulstnode_s *NuLstGetByIdx(nulst_s *list, i32 index);
extern "C" nulstnode_s *NuLstGetNext(nulst_s *list, nulstnode_s *node);
