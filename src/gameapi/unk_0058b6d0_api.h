#pragma once
// What other files use of gameapi/unk_0058b6d0.cpp.

#include "../nu2api/nucore/common.h"

struct BURN_PARAMETERS;
struct BURN_SET;
struct RtlSrchView;
struct Unk0058b970Elem;
struct nuvec_s;

extern "C" i32 rtlDynamicAlloc(void);
extern "C" i32 rtlDynamicAllocTemplate(char *set, i32 user_id);
void FUN_0058b970(Unk0058b970Elem *e);
extern "C" void rtlResetEx(char *o, i32 flag);
void FUN_0058c440(char *obj);
void FUN_0058c4b0(char *obj);
extern "C" void rtlApplySetScale(void *a, RtlSrchView *p, void *c, iptr d,
                                 void *e, f32 f, i32 g);
extern "C" void edrtlCalculateBurnoutEx(BURN_SET *set,
                                        BURN_PARAMETERS *parameters,
                                        nuvec_s *camera_position,
                                        f32 frame_time);
extern "C" void *rtlLoadSet(char *path, variptr_u *buffer,
                            variptr_u buffer_end);
extern "C" BURN_SET *edrtlBurnoutLoad(char *filename, variptr_u *buffer,
                                      variptr_u unused_end);
