#pragma once
// What other files use of nu2api/nucore/nulist_unk.cpp.

#include "common.h"

struct nulisthdr_s;
struct nulistlnk_s;

extern "C" void NuListAppend(nulisthdr_s *list, nulistlnk_s *node);
extern "C" void NuListRemove(nulisthdr_s *list, nulistlnk_s *node);
extern "C" nulistlnk_s *NuListGetNext(nulisthdr_s *list, nulistlnk_s *node);
extern "C" nulistlnk_s *NuListGetHead(nulisthdr_s *list);
