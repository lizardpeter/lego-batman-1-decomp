#pragma once
// What other files use of nu2api/nucore/numem_unk.cpp.

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
void *NuMemAllocFn(i32 size, const char *file, i32 line);
void NuMemFreeFn(void *addr, const char *file, i32 line);
void NuMemCpy(void *destination, const void *source, u32 count);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
void Unk_006e25b0(i32);
#endif
