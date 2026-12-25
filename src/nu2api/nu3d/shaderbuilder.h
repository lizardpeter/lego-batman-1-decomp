#pragma once
// The shader builder: PreInterpretor expands a parsed shader graph into source
// text, ShaderBuilderGen drives it. Classes and methods have their Mac names
// where the Mac build has them; the other names are made up.

#include "../nucore/virtualstackallocator.h"
#include "nu3d_types.h"
#include "opnode.h"

struct nushadermtldesc_s;
struct ShaderMtlDescFilter;
struct PreNode;

class PreInterpretor {
public:
  struct Symbol {
    char *name;
    char *value;
    u8 constant;
    Symbol(const char *name, const char *value, u8 constant);
  };
  struct Variable {
    i32 type;
    i32 index;
    i32 id;
    const char *name;
    i32 semantic;                // 0x10
    const char *custom_semantic; // 0x14
    i32 vertex_register;         // 0x18
    i32 pixel_register;          // 0x1c
    i32 uses;                    // 0x20
    Variable(u32 type, i32 index, i32 id, const char *name, i32 semantic,
             const char *custom_semantic, i32 vertex_register,
             i32 pixel_register) throw();
    i32 getComponentCount();
    const char *getTypeName();
    const char *getSemanticString() const;
  };
  struct UniformArrayLimit {
    char name[0x10];
    i32 limit;
    UniformArrayLimit() {
      name[0] = 0;
      limit = 0;
    }
    void set(const char *name, int limit);
  };

  Symbol *symbols[0x15e];            // 0x000
  i32 symbol_count;                  // 0x578
  Variable *variables[0x104];        // 0x57c
  i32 variable_count;                // 0x98c
  UniformArrayLimit limits[8];       // 0x990
  i32 limit_count;                   // 0xa30
  VirtualStackAllocator symbol_pool; // 0xa34
  VirtualStackAllocator pool_b;      // 0xa44
  u8 unk_a54;
  u8 output_suppressed; // 0xa55
  u8 unk_a56;
  u8 emit_semantics;           // 0xa57
  u8 emit_registers;           // 0xa58
  u8 emit_centroid;            // 0xa59
  const char *register_format; // 0xa5c
  u8 low_end_intel;            // 0xa60
  i32 version;                 // 0xa64, 1 = 1.1, 2 = 2.0, 3 = 2.x, 4 = 3.0
  i32 lang;                    // 0xa68
  i32 output_stage;            // 0xa6c
  i32 texcoord_count;          // 0xa70
  i32 color_count;             // 0xa74
  const char *profile_name;    // 0xa78
  StringBuffer marker;         // 0xa7c
  StringBuffer *active_output; // 0xa8c
  u32 unk_a90;

  PreInterpretor(VirtualStackAllocator &memory, int lang);
  ~PreInterpretor();
  void setCapabilities(int version, int texcoords, int colors);
  void addUniformArrayLimit(const char *name, int limit);
  int getUniformArrayLimit(const char *name);
  void addSymbol(const char *name, const char *value, bool constant);
  void removeSymbol(const char *name);
  Symbol *findSymbol(const char *name);
  void addVariable(Variable *variable);
  Variable *findVariable(const char *name, i32 type);
  Variable *getVariableAsSharedUniform(const char *name);
  const char *getDefineMarker(const Variable &variable);
  bool isValidInteger(const char *text);
  bool evaluateExpressionRecurse(OpNode *node, int &result);
  void evaluateExpressionDebug(OpNode *node, char *text);
  i32 evaluateValue(OpNode *node);
  void execute(PreNode *node, StringBuffer *out);
  void printConstants(StringBuffer *out);
  void printUniforms(StringBuffer *out);
  void printAttributes(StringBuffer *out);
  void printVaryings(StringBuffer *out);
  void printVsLocal(StringBuffer *out);
  void printFsLocal(StringBuffer *out);
};

class ShaderBuilderGen {
public:
  ShaderBuilderGen(VirtualStackAllocator &memory, int lang);
  virtual ~ShaderBuilderGen();
  virtual void setIncludeDirectory(const char *directory);
  virtual void setDebugDirectory(const char *directory);
  virtual void setCapabilities(int version, int texcoords, int colors);
  virtual void setIsLowEndIntel(bool value);
  // MSVC lays overloaded virtuals out in reverse: desc is slot 5, filter 6.
  virtual void buildHeader(const ShaderMtlDescFilter *filter,
                           PreInterpretor &interpretor);
  virtual void buildHeader(const nushadermtldesc_s *desc,
                           PreInterpretor &interpretor);

  void addUniformArrayLimit(const char *name, int limit);
  void buildShaderCode(const ShaderMtlDescFilter *filter, StringBuffer *vertex,
                       StringBuffer *pixel);
  PreNode *loadShaderGraphFromString(const char *source, int length,
                                     StringBuffer &buffer, int offset,
                                     VirtualStackAllocator &memory);
  bool loadShaderGraphFromString(char *source, int length);
  PreNode *loadShaderGraph(char *name, StringBuffer &buffer, int offset,
                           VirtualStackAllocator &memory);
  bool loadShaderGraph(char *name);
  void printFile(char *suffix, const char *name, const char *text, int length);

  char debug_directory[0x100];        // 0x004
  char include_directory[0x100];      // 0x104
  i32 unk_204;                        // 0x204
  PreNode *graph;                     // 0x208
  PreInterpretor interpretor;         // 0x20c
  StringBuffer source;                // 0xca0
  VirtualStackAllocator graph_memory; // 0xcb0
};

class HLSLShaderBuilder : public ShaderBuilderGen {
public:
  HLSLShaderBuilder(VirtualStackAllocator &memory)
      : ShaderBuilderGen(memory, 0) {}
  void *operator new(size_t size, VirtualStackAllocator &memory) throw() {
    return memory.Alloc(size);
  }
  void operator delete(void *, VirtualStackAllocator &) throw() {}
  void operator delete(void *memory) { ::operator delete(memory); }
  virtual void buildHeader(const ShaderMtlDescFilter *filter,
                           PreInterpretor &interpretor);
  virtual void buildHeader(const nushadermtldesc_s *desc,
                           PreInterpretor &interpretor);
};
