// nu2api/shader_buffer_allocator.cpp (saga-pc's name): the growing text buffer
// of the shader compiler, 0x00699c90..0x00699ee0. In a file of its own: the
// constructors of the classes that hold one don't know that its own can't
// throw.

#include "nu3d/nu3d_types.h"
#include "nu3d/shader_alloc_unk.h"

#include <stdlib.h>
#include <string.h>

// FUNCTION: LEGOBATMAN 0x00699cc0
ShaderCompilerBufferAllocator::ShaderCompilerBufferAllocator(
    VirtualStackAllocator &memory, i32 size) {
  i32 s = size;
  i32 align = (s < 0x10) ? s : 0x10;
  u32 p = ((u32)memory.cursor + align - 1) & ~(align - 1);
  memory.cursor = (u8 *)(p + s);
  data = (char *)p;
  cap = s;
  len = 0;
  owns_memory = 0;
}

// FUNCTION: LEGOBATMAN 0x00699d00
ShaderCompilerBufferAllocator::~ShaderCompilerBufferAllocator() {
  if (data != NULL && owns_memory) {
    free(data);
    data = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x00699c90
ShaderCompilerBufferAllocator::ShaderCompilerBufferAllocator(i32 size,
                                                             bool owns) {
  data = (char *)malloc(size);
  cap = size;
  owns_memory = owns;
  len = 0;
}

// FUNCTION: LEGOBATMAN 0x00699d20
char *ShaderCompilerBufferAllocator::CopyTerminated() {
  char *copy = new char[len + 1];
  memcpy(copy, data, len);
  copy[len] = 0;
  return copy;
}

// FUNCTION: LEGOBATMAN 0x00699d50
void ShaderCompilerBufferAllocator::Resize(i32 size) {
  char *memory = new char[size];
  i32 copied = len < size ? len : size;
  memcpy(memory, data, copied);
  delete[] data;
  data = memory;
  cap = size;
  if (len > size) {
    len = size;
  }
}

// FUNCTION: LEGOBATMAN 0x00699da0
void ShaderCompilerBufferAllocator::append(const char *source, i32 count) {
  if (len + count > cap) {
    Resize((3 * (len + count)) / 2);
  }
  strncpy(data + len, source, count);
  len += count;
}

// FUNCTION: LEGOBATMAN 0x00699e20
i32 ShaderCompilerBufferAllocator::Find(const char *text, i32 start) {
  const char *match = text;
  char *cursor = data + start;
  for (; start < len; ++start, ++cursor) {
    if (*match == 0) {
      return start - (match - text);
    }
    if (*cursor != *match) {
      if (match != text) {
        match = text;
      }
    } else {
      ++match;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00699e70
bool ShaderCompilerBufferAllocator::MatchesAt(i32 start, const char *text) {
  char *cursor = data + start;
  for (; start < len && *text != 0; ++start, ++cursor, ++text) {
    if (*cursor != *text) {
      return false;
    }
  }
  return true;
}

// FUNCTION: LEGOBATMAN 0x00699eb0
void ShaderCompilerBufferAllocator::OverwriteText(i32 start, const char *text) {
  char *cursor = data + start;
  for (; start < len && *text != 0; ++start, ++cursor, ++text) {
    *cursor = *text;
  }
}

// FUNCTION: LEGOBATMAN 0x00699ee0
void ShaderCompilerBufferAllocator::WriteBytes(i32 offset, const void *source,
                                               i32 count) {
  memcpy(data + offset, source, count);
}
