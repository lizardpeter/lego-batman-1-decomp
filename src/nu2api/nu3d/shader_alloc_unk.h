#pragma once
// The shader compiler's stack allocator and growable text buffer, shared by the
// nu3d shader builder translation units.

#include "../nucore/common.h"
#include "nu3d_types.h"

struct ShaderLexicalSlice;

struct VirtualStackAllocator { // size 0x10
  u8 owns_memory;              // 0x0
  u8 *cursor;                  // 0x4
  u8 *end;                     // 0x8
  u8 *base;                    // 0xc
  VirtualStackAllocator();
  VirtualStackAllocator(i32);
  VirtualStackAllocator(void *, u32);
  VirtualStackAllocator(VirtualStackAllocator &, u32);
  ~VirtualStackAllocator();
  void setExternalMemoryPool(void *, u32);
  void TakeFrom(VirtualStackAllocator &parent, u32 size);
  i32 GetUsed2() const;

  void *Alloc(i32 size) {
    u8 *memory = (u8 *)((u32)(cursor + 0xf) & 0xfffffff0);
    cursor = memory + size;
    return memory;
  }
};
