#pragma once
// The nodes that GraphBuilder makes from shader source, and their arena.

#include "graphbuilder.h"
#include "opnode.h"
#include <stddef.h>
#include <string.h>

inline void *operator new(size_t size, VirtualStackAllocator *arena) throw() {
  u8 *memory = (u8 *)(((uptr)arena->cursor + 3) & ~3);
  arena->cursor = memory + size;
  return memory;
}

// TCS layout, from saga-pc nu2api/shader_parser.cpp
struct PreNode { // size 0x8
  i32 kind;      // 0x0
  PreNode *next; // 0x4

  PreNode(i32 node_kind);
};

struct ShaderParserBranchNode : PreNode { // size 0x14
  PreNode *if_true;                       // 0x8
  PreNode *if_false;                      // 0xc
  OpNode *condition;                      // 0x10
  ShaderParserBranchNode(OpNode *condition);
};

struct ShaderParserMacroNode : PreNode { // size 0x10
  char *name;                            // 0x8
  char *value;                           // 0xc
  ShaderParserMacroNode(char *name, char *value);
};

struct ShaderParserReference : PreNode { // size 0x14
  u32 flags;                             // 0x8
  i32 alias_depth;                       // 0xc
  char *name;                            // 0x10
  ShaderParserReference(u32 flags, i32 alias_depth, char *name);
};

struct ShaderParserTextNode : PreNode { // size 0x10
  char *bytes;                          // 0x8
  i32 count;                            // 0xc
  ShaderParserTextNode(char *bytes, i32 count);
};

struct ShaderParserUndefNode : PreNode { // size 0xc
  char *name;                            // 0x8
  ShaderParserUndefNode(char *name);
};

struct ShaderParserEmit : PreNode { // size 0xc
  u32 flags;                        // 0x8
  ShaderParserEmit(u32 flags);
};

struct ShaderParserToggle : PreNode { // size 0xc
  u8 enabled;                         // 0x8
  ShaderParserToggle(u8 enabled);
};

struct ShaderParserDeclaration : PreNode { // size 0x28
  u32 flags;                               // 0x8
  i32 type;                                // 0xc
  i32 array_count;                         // 0x10
  char *name;                              // 0x14
  i32 semantic;                            // 0x18
  char *custom_semantic;                   // 0x1c
  i32 vertex_register;                     // 0x20
  i32 pixel_register;                      // 0x24
  ShaderParserDeclaration(u32 flags, i32 type, i32 array_count, char *name,
                          i32 semantic, char *custom_semantic,
                          i32 vertex_register, i32 pixel_register);
};

struct ShaderParserInclude { // size 0x14
  char *name;                // 0x0
  StringBuffer text;         // 0x4

  ShaderParserInclude(char *name, i32 size);
  ~ShaderParserInclude();
  ShaderParserInclude *Destroy(u32 flags);
};

// from saga-pc nu2api/shader_parser.cpp
inline bool GraphBuilder::ReadLine(const StringBuffer *text, i32 *position,
                                   StringBuffer *line) {
  if (*position >= text->len) {
    return false;
  }
  const char *c = text->data + *position;
  const char *end = text->data + text->len;
  i32 count = 0;
  while (c < end) {
    ++count;
    if (*c == '\n') {
      break;
    }
    ++c;
  }
  const char *source = text->data;
  line->append(source + *position, count);
  *position += count;
  return true;
}

// from saga-pc nu2api/shader_parser.cpp
inline PreNode::PreNode(i32 node_kind) : kind(node_kind), next(NULL) {}

inline ShaderParserBranchNode::ShaderParserBranchNode(OpNode *condition)
    : PreNode(0), if_true(NULL), if_false(NULL), condition(condition) {}

// from saga-pc nu2api/shader_parser.cpp
inline ShaderParserMacroNode::ShaderParserMacroNode(char *name, char *value)
    : PreNode(1), name(name), value(value) {}

inline ShaderParserUndefNode::ShaderParserUndefNode(char *name)
    : PreNode(2), name(name) {}

// from saga-pc nu2api/shader_parser.cpp
inline ShaderParserDeclaration::ShaderParserDeclaration(
    u32 flags, i32 type, i32 array_count, char *name, i32 semantic,
    char *custom_semantic, i32 vertex_register, i32 pixel_register)
    : PreNode(3), flags(flags), type(type), array_count(array_count),
      name(name), semantic(semantic), custom_semantic(custom_semantic),
      vertex_register(vertex_register), pixel_register(pixel_register) {}

// from saga-pc nu2api/shader_parser.cpp
inline ShaderParserReference::ShaderParserReference(u32 flags, i32 alias_depth,
                                                    char *name)
    : PreNode(4), flags(flags), alias_depth(alias_depth), name(name) {}

inline ShaderParserEmit::ShaderParserEmit(u32 flags)
    : PreNode(6), flags(flags) {}

inline ShaderParserToggle::ShaderParserToggle(u8 enabled)
    : PreNode(5), enabled(enabled) {}

// from saga-pc nu2api/shader_parser.cpp
inline ShaderParserTextNode::ShaderParserTextNode(char *bytes, i32 count)
    : PreNode(7), bytes(bytes), count(count) {}

// from saga-pc nu2api/shader_parser.cpp
inline ShaderParserInclude::ShaderParserInclude(char *name, i32 size)
    : name(name), text(size, true) {}

// from saga-pc nu2api/shader_parser.cpp
inline void GraphBuilder::AppendNodeHook(PreNode *node) {
  if (tail == NULL) {
    head = node;
    tail = &node->next;
  } else {
    *tail = node;
    tail = &node->next;
  }
}

inline bool GraphBuilder::NextIncludeDirectory(const char *paths, i32 *cursor,
                                               char *directory) {
  if (*cursor >= (i32)strlen(paths)) {
    return false;
  }
  paths += *cursor;
  while (*paths != 0 && *paths != ';') {
    *directory++ = *paths++;
    ++*cursor;
  }
  *directory = 0;
  if (*paths == ';') {
    ++*cursor;
  }
  return true;
}
