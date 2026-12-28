#pragma once

#include "common.h"
#include <stddef.h>

// A file that the original compiled in one unit with the definitions
// (nupad_gen.cpp) saw that they never throw and has no exception frames for
// them. Such a file defines VSA_IN_UNIT until the unit is joined.
#ifdef VSA_IN_UNIT
#define VSA_THROW throw()
#else
#define VSA_THROW
#endif

// Names from the Mac symbols; GetUsed2 and the fields are made up.
struct VirtualStackAllocator { // size 0x10
  u8 owns_memory;              // 0x0
  u8 *cursor;                  // 0x4
  u8 *end;                     // 0x8
  u8 *base;                    // 0xc
  VirtualStackAllocator() VSA_THROW;
  VirtualStackAllocator(int size) VSA_THROW;
  VirtualStackAllocator(void *memory, unsigned long size) VSA_THROW;
  VirtualStackAllocator(VirtualStackAllocator &parent,
                        unsigned long size) VSA_THROW;
  ~VirtualStackAllocator() VSA_THROW;
  void setExternalMemoryPool(void *memory, unsigned long size) VSA_THROW;
  void setExternalMemoryPool(VirtualStackAllocator &parent,
                             unsigned long size) VSA_THROW;
  i32 GetUsed2() const;
  void *Alloc(iptr size, iptr align);

  void *Alloc(iptr size) {
    u8 *memory = (u8 *)((uptr)(cursor + 0xf) & 0xfffffff0);
    cursor = memory + size;
    return memory;
  }
};
