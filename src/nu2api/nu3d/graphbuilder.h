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
struct OpNode;
struct ShaderParserBranchNode;

struct GraphBuilder {
  char include_directories[0x100];             // 0x0
  std::vector<ShaderParserInclude *> includes; // 0x100
  u8 lexical_state[0x114 - 0x110];             // 0x110
  PreNode *head;                               // 0x114
  PreNode **tail;                              // 0x118
  VirtualStackAllocator *arena;                // 0x11c
  u8 emit_text;                                // 0x120
  u8 pad121[0x124 - 0x121];
  StringBuffer alloc124;                                 // 0x124
  ShaderParserBranchNode *branches[(0x2c4 - 0x134) / 4]; // 0x134
  i32 branch_count;                                      // 0x2c4
  ShaderParserBranchNode *scopes[(0x458 - 0x2c8) / 4];   // 0x2c8
  i32 depth2;                                            // 0x458
  void FlushText();
  void PushNode(OpNode *condition);
  void PushNode2(OpNode *condition);
  void PushStr(const char *name, const char *value);
  void PushBig(u32 flags, u32 type, u32 array_count, const char *name,
               u32 semantic, const char *custom_semantic, u32 vertex_register,
               u32 pixel_register);
  GraphBuilder();
  ~GraphBuilder();
  void ClearIncludes();
  void BeginElse();
  void AddFlagNode(u8 flag);
  void AddValueNode(int value);
  void AddTextNode(const char *text);
  void AddCmdNode(int flags, int alias_depth, const char *text);
  void EndIf();
  bool NextIncludeDirectory(const char *paths, i32 *cursor, char *directory);
  StringBuffer *LoadInclude(const char *name);
  void processDirective(StringBuffer *input, i32 *cursor);
  void processPragma(StringBuffer *input, i32 *cursor);
  OpNode *ParseExpression(StringBuffer *input, i32 *cursor);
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
