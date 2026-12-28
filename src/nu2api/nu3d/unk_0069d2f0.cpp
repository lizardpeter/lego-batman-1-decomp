// nu2api/nu3d/unk_0069d2f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "graphbuilder.h"
#include "nu3d_types.h"
#include "opnode.h"
#include "shaderparsernodes.h"
#include "shader_alloc_unk.h"
#include "shader_lexical.h"
#include <new>
#include <stddef.h>
#include <string.h>
#include <string>

// FUNCTION: LEGOBATMAN 0x0069d2f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069d2f0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// FUNCTION: LEGOBATMAN 0x0069d310
void Unk_0069d310(char *dst, const char *src) { *dst = *src; }

// FUNCTION: LEGOBATMAN 0x0069d320
i32 Unk_0069d320(const char *text) { return (i32)strlen(text); }

// Header inlines (<string>); their out-of-line copies are kept alive by
// Unk_CharTraitsUser_unk_0069d2f0 below.
// FUNCTION: LEGOBATMAN 0x0069d340
#if 0
char *std::char_traits<char>::_Copy_s(char *, size_t, const char *, size_t);
#endif

// FUNCTION: LEGOBATMAN 0x0069d370
#if 0
char *std::char_traits<char>::_Move_s(char *, size_t, const char *, size_t);
#endif

#ifdef _MSC_VER // its library's own
#pragma inline_depth(0)
void Unk_CharTraitsUser_unk_0069d2f0(char *dst, size_t size, const char *src,
                                     size_t count) {
  std::char_traits<char>::_Copy_s(dst, size, src, count);
  std::char_traits<char>::_Move_s(dst, size, src, count);
}
#pragma inline_depth()
#endif

// Constructor of an unidentified class: clears its only dword.
struct Unk0069d3a0 {
  u32 unknown_00;
  Unk0069d3a0();
};

// FUNCTION: LEGOBATMAN 0x0069d3a0
Unk0069d3a0::Unk0069d3a0() : unknown_00(0) {}

// Header inline (<new>); its out-of-line copy is kept alive by
// Unk_BadAllocUser_unk_0069d2f0 below.
// FUNCTION: LEGOBATMAN 0x0069d3b0
#if 0
std::bad_alloc::bad_alloc(const char *message);
#endif

// SYNTHETIC: LEGOBATMAN 0x0069d3d0 std::bad_alloc::~bad_alloc

// SYNTHETIC: LEGOBATMAN 0x0069d3e0 std::bad_alloc::`scalar deleting destructor'

#ifdef _MSC_VER // its library's own
#pragma inline_depth(0)
void Unk_BadAllocUser_unk_0069d2f0(const char *message) {
  std::bad_alloc *p = new std::bad_alloc(message);
  delete p;
}
#pragma inline_depth()
#endif

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d410
void StringBuffer::AppendSlice(const ShaderLexicalSlice &slice) {
  append(slice.begin, slice.length);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d430
StringBuffer &StringBuffer::operator<<(const ShaderLexicalSlice &slice) {
  append(slice.begin, slice.length);
  return *this;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d450
extern "C" u32 ShaderDeclarationFlags(u8 shared, u8 vertex, u8 pixel) {
  return (shared ? 0x4000u : 0u) | (vertex ? 0x2000u : 0u) |
         (pixel ? 0x1000u : 0u) | 0x20u;
}

#define SHADER_CHAR_OPERATOR 0x4 /* | & ( > < = ! - + and 0x80 */

// TCS layout, from saga-pc nu2api/shader_lexical.cpp
struct ShaderLexicalTokenPredicate {
  i32 IsSpecialToken(const char *);
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d490
i32 ShaderLexicalTokenPredicate::IsSpecialToken(const char *token) {
  return (ShaderLexicalClasses[(u8)token[0]] & SHADER_CHAR_OPERATOR) != 0 ||
         strcmp(token, "defined") == 0;
}

// TCS layout, from saga-pc gamelib/util/CRC16.h

bool Equals(const char *text);

// Header inline (nu3d_types.h); its out-of-line copy is kept alive by
// Unk_SliceUser_0069d4d0 below.
// FUNCTION: LEGOBATMAN 0x0069d4d0
#if 0
ShaderLexicalSlice::ShaderLexicalSlice(const char *text, i32 size);
#endif

#ifdef _MSC_VER // its library's own
#pragma inline_depth(0)
void Unk_SliceUser_0069d4d0(void *memory, const char *text, i32 size) {
  new (memory) ShaderLexicalSlice(text, size);
}
#pragma inline_depth()
#endif

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d4f0
bool ShaderLexicalSlice::NotEquals(const char *text) { return !Equals(text); }

// name is a pairing hint (saga-pc-guess): verify

// FUNCTION: LEGOBATMAN 0x0069d6e0
void GraphBuilder::SetIncludeDirectories(const char *src) {
  char *dst = include_directories;
  const char *s = src;
  char c;
  do {
    c = *s;
    dst[s - src] = c;
    s++;
  } while (c != 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069d760
extern "C" bool ShaderLineIsDirective(StringBuffer *line, i32 *position) {
  for (i32 i = 0; i < line->len; ++i) {
    u8 c = line->data[i];
    if (c != ' ' && c != '\t') {
      if (c == '#') {
        *position = i;
        return true;
      }
      break;
    }
  }
  return false;
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069d7a0
// (inline in graphbuilder.h; this is its out-of-line copy)
#if 0
void GraphBuilder::AppendTextLine(const StringBuffer &line);
#endif

#ifdef _MSC_VER // its library's own
#pragma inline_depth(0)
void Unk_AppendTextLineUser(GraphBuilder *a, StringBuffer *b) {
  a->AppendTextLine(*b);
}
#pragma inline_depth()
#endif

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d7c0
i32 ShaderConditionPrecedence(const char *token) {
  if (strcmp(token, "&&") == 0) {
    return 1;
  }
  if (strcmp(token, "||") == 0) {
    return 1;
  }
  if (strcmp(token, "==") == 0) {
    return 2;
  }
  if (strcmp(token, "<=") == 0) {
    return 2;
  }
  if (strcmp(token, ">=") == 0) {
    return 2;
  }
  if (strcmp(token, "<") == 0) {
    return 2;
  }
  if (strcmp(token, ">") == 0) {
    return 2;
  }
  if (strcmp(token, "!=") == 0) {
    return 2;
  }
  if (strcmp(token, "!") == 0) {
    return 3;
  }
  if (strcmp(token, "defined") == 0) {
    return 4;
  }
  if (strcmp(token, "\x80") == 0) {
    return 10;
  }
  return 1000;
}

// name from the Mac build
// FUNCTION: LEGOBATMAN 0x0069d8c0
i32 GraphBuilder::convertToSemantic(Tokenizer::Token const &token) {
  ShaderLexicalSlice &slice = const_cast<ShaderLexicalSlice &>(token);
  if (slice.Equals("default"))
    return 1;
  if (slice.Equals("strict"))
    return 0xd;
  if (slice.Equals("semantic_default"))
    return 1;
  if (slice.Equals("semantic_position"))
    return 2;
  if (slice.Equals("semantic_position1"))
    return 3;
  if (slice.Equals("semantic_vpos"))
    return 4;
  if (slice.Equals("semantic_normal"))
    return 5;
  if (slice.Equals("semantic_tangent"))
    return 6;
  if (slice.Equals("semantic_binormal"))
    return 7;
  if (slice.Equals("semantic_bitangent"))
    return 7;
  if (slice.Equals("semantic_tangent1"))
    return 8;
  if (slice.Equals("semantic_colorx"))
    return 9;
  if (slice.Equals("semantic_color0"))
    return 0xa;
  if (slice.Equals("semantic_color1"))
    return 0xb;
  if (slice.Equals("semantic_fog"))
    return 0xc;
  if (slice.Equals("semantic_texcoordx"))
    return 0xd;
  if (slice.Equals("semantic_texcoord0"))
    return 0xe;
  if (slice.Equals("semantic_texcoord1"))
    return 0xf;
  if (slice.Equals("semantic_texcoord2"))
    return 0x10;
  if (slice.Equals("semantic_texcoord3"))
    return 0x11;
  if (slice.Equals("semantic_texcoord4"))
    return 0x12;
  if (slice.Equals("semantic_texcoord5"))
    return 0x13;
  if (slice.Equals("semantic_texcoord6"))
    return 0x14;
  if (slice.Equals("semantic_texcoord7"))
    return 0x15;
  if (slice.Equals("semantic_blendIndices0"))
    return 0x16;
  if (slice.Equals("semantic_blendWeight0"))
    return 0x17;
  return slice.Equals("semantic_index") ? 0x18 : 0;
}

// Inline members of the parser's classes, whose copies are in this file; what
// uses them here is not known.
// SYNTHETIC: LEGOBATMAN 0x0069d510 OpNode::OpNode
// SYNTHETIC: LEGOBATMAN 0x0069d530 OpNode::AppendOperand
// SYNTHETIC: LEGOBATMAN 0x0069d560 PreNode::PreNode
// SYNTHETIC: LEGOBATMAN 0x0069d580 ShaderParserBranchNode::ShaderParserBranchNode
// SYNTHETIC: LEGOBATMAN 0x0069d5a0 ShaderParserMacroNode::ShaderParserMacroNode
// SYNTHETIC: LEGOBATMAN 0x0069d5c0 ShaderParserUndefNode::ShaderParserUndefNode
// SYNTHETIC: LEGOBATMAN 0x0069d5e0 ShaderParserDeclaration::ShaderParserDeclaration
// SYNTHETIC: LEGOBATMAN 0x0069d630 ShaderParserReference::ShaderParserReference
// SYNTHETIC: LEGOBATMAN 0x0069d660 ShaderParserEmit::ShaderParserEmit
// SYNTHETIC: LEGOBATMAN 0x0069d680 ShaderParserToggle::ShaderParserToggle
// SYNTHETIC: LEGOBATMAN 0x0069d6a0 ShaderParserTextNode::ShaderParserTextNode
// SYNTHETIC: LEGOBATMAN 0x0069d6c0 ShaderParserInclude::ShaderParserInclude
// SYNTHETIC: LEGOBATMAN 0x0069d700 GraphBuilder::ReadLine
// SYNTHETIC: LEGOBATMAN 0x0069db20 GraphBuilder::AppendNodeHook
// SYNTHETIC: LEGOBATMAN 0x0069db60 GraphBuilder::NextIncludeDirectory
#ifdef _MSC_VER // its library's own
#pragma inline_depth(0)
void Unk_InlineUser_ShaderParser(GraphBuilder *builder,
                                 VirtualStackAllocator *arena, char *text,
                                 StringBuffer *line, i32 *cursor) {
  OpNode *operand = new (arena) OpNode(text, NULL, NULL);
  builder->AppendNodeHook(
      new (arena) ShaderParserBranchNode(operand->AppendOperand(operand)));
  builder->AppendNodeHook(new (arena) ShaderParserMacroNode(text, text));
  builder->AppendNodeHook(new (arena) ShaderParserUndefNode(text));
  builder->AppendNodeHook(
      new (arena) ShaderParserDeclaration(0, 0, 0, text, 0, text, 0, 0));
  builder->AppendNodeHook(new (arena) ShaderParserReference(0, 0, text));
  builder->AppendNodeHook(new (arena) ShaderParserEmit(0));
  builder->AppendNodeHook(new (arena) ShaderParserToggle(0));
  builder->AppendNodeHook(new (arena) ShaderParserTextNode(text, 0));
  new (arena) ShaderParserInclude(text, 0);
  builder->ReadLine(line, cursor, line);
  builder->NextIncludeDirectory(text, cursor, text);
}
#pragma inline_depth()
#endif
