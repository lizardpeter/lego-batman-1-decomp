#pragma once
// GraphBuilder parses shader source into a graph of PreNodes, for
// PreInterpretor (shaderbuilder.h) to expand.

#include "nu3d_types.h"
#include "shader_alloc_unk.h"
#include <vector>

struct Tokenizer {
  typedef ShaderLexicalSlice Token;
};

struct PreNode;
struct ShaderParserInclude;
// Raw views of the nodes by unk_0069e110.cpp.
struct ShaderParseNode;
struct ShaderParseBig;
struct ShaderParseStr;
struct ShaderParsePool;

struct GraphBuilder {
  char include_directories[0x100];             // 0x0
  std::vector<ShaderParserInclude *> includes; // 0x100
  u8 lexical_state[0x114 - 0x110];             // 0x110
  union {
    ShaderParseBig *first_114_ShaderParseBig; // 0x114
    ShaderParseNode *first;                   // 0x114
    ShaderParseStr *first_114;                // 0x114
    PreNode *head;                            // 0x114
  };
  union {
    PreNode **tail; // 0x118
    u32 *link;      // 0x118
  };
  union {
    ShaderParsePool *pool;        // 0x11c
    VirtualStackAllocator *arena; // 0x11c
  };
  u8 emit_text; // 0x120
  u8 pad121[0x124 - 0x121];
  StringBuffer alloc124; // 0x124
  union {
    ShaderParseNode *stack[1];              // 0x134
    PreNode *branches[(0x2c4 - 0x134) / 4]; // 0x134
  };
  i32 branch_count; // 0x2c4
  union {
    ShaderParseNode *stack2[1];           // 0x2c8
    PreNode *scopes[(0x458 - 0x2c8) / 4]; // 0x2c8
  };
  i32 depth2; // 0x458
  void FlushText();
  void PushNode(u32 arg);
  void PushNode2(u32 arg);
  void PushStr(const char *s1, const char *s2);
  void PushBig(u32 a1, u32 a2, u32 a3, const char *s1, u32 a5, const char *s2,
               u32 a7, u32 a8);
  GraphBuilder();
  ~GraphBuilder();
  void ClearIncludes();
  void BeginElse();
  void AddFlagNode(u8 flag);
  void AddValueNode(int value);
  void AddTextNode(const char *text);
  void AddCmdNode(int a, int b, const char *text);
  void EndIf();
  bool NextIncludeDirectory(const char *paths, i32 *cursor, char *directory);
  StringBuffer *LoadInclude(const char *name);
  void processDirective(StringBuffer *input, i32 *cursor);
  void processPragma(StringBuffer *input, i32 *cursor);
  u32 ParseExpression(StringBuffer *input, i32 *cursor);
  bool ReadLine(const StringBuffer *text, i32 *position, StringBuffer *line);
  void AppendTextLine(const StringBuffer &line) {
    alloc124.append(line.data, line.len);
  }
  void LoadSourceLines(StringBuffer *input, i32 offset);
  PreNode *Parse(StringBuffer *input, i32 offset, u8 emit,
                 VirtualStackAllocator *memory);
  static i32 convertToSemantic(const Tokenizer::Token &token);
  void AppendNodeHook(PreNode *node);
  void SetIncludeDirectories(const char *directory);
};
