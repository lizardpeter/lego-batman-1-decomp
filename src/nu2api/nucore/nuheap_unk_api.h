#pragma once
// What other files use of nu2api/nucore/nuheap_unk.c.

#include "common.h"

struct NUHEAP_s;

#ifdef __cplusplus
extern "C" {
#endif
void *NuHeapCreate(union variptr_u *buffer, void *buffer_end, u32 size);
void NuHeapDestroy(struct NUHEAP_s *heap);
#ifdef __cplusplus
}
#endif
