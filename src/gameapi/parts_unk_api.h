#pragma once
// What other files use of gameapi/parts_unk.cpp.

#include "../nu2api/nucore/common.h"

struct NUGSCN_s;
struct nugscn_s;

extern "C" void DebrisProcessTriggers(void);
extern "C" i32 edanimLoadPage(char *path, NUGSCN_s *scene, void *terrain);
extern "C" i32 edgraLoadPage(char *path, nugscn_s *scene, void *terrain,
                             variptr_u *buffer, void **);
extern "C" i32 edppLoadPage(char *path, i8 flag, NUGSCN_s *scene);
extern "C" void edppStopPage(i8 page);
extern "C" void edppClearPage(i8 page);
