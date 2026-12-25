// nu2api/nu3d/unk_00698530.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"

#include "unk_0069c890_api.h"

// FUNCTION: LEGOBATMAN 0x00698530
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00698530(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include "shader_alloc_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct ShaderConditionNode {
  ShaderConditionNode *left;
  ShaderConditionNode *right;
  const char *token;
};

struct ShaderMacroDefinition {
  char pad0[4];
  const char *value;
};

int NuAToI(const char *s);

struct VirtualStackAllocator;
struct NuPadUnk006d7400 {
  char pad[0x10];
  NuPadUnk006d7400(int *pool, int size);
  ~NuPadUnk006d7400();
};
extern "C" void ShaderLexicalClassesInit(void) throw(...);
extern const char g_str0086fb90[];
extern const char g_str0086fb08[];
extern const char g_str0086fb88[];

struct PreInterpretorEntry {
  u8 flag;
  char pad1[0xf];
  i32 value;
  PreInterpretorEntry() : flag(0), value(0) {}
};

class PreInterpretor {
public:
  PreInterpretor(VirtualStackAllocator &alloc, i32 lang);
  char pad0[0x578];
  i32 f578;
  char pad57c[0x98c - 0x57c];
  i32 f98c;
  PreInterpretorEntry entries[8];
  i32 fa30;
  NuPadUnk006d7400 pool_a;
  NuPadUnk006d7400 pool_b;
  u8 fa54, fa55, fa56, fa57, fa58, fa59;
  const char *fa5c;
  u8 fa60;
  i32 fa64;
  i32 fa68;
  char padA6C[4];
  i32 fa70, fa74;
  const char *fa78;
  ShaderCompilerBufferAllocator buf;
  i32 fa8c;
};

// FUNCTION: LEGOBATMAN 0x00698550
PreInterpretor::PreInterpretor(VirtualStackAllocator &alloc, i32 lang)
    : pool_a((int *)&alloc, 0x4000), pool_b((int *)&alloc, 0x4800),
      buf(alloc, 0x100) {
  fa8c = 0;
  ShaderLexicalClassesInit();
  fa68 = lang;
  f578 = 0;
  f98c = 0;
  fa30 = 0;
  fa54 = 1;
  fa55 = 0;
  fa56 = 0;
  fa64 = 4;
  fa70 = 8;
  fa74 = 2;
  fa60 = 0;
  switch (lang) {
  default:
    fa57 = 1;
    fa58 = 1;
    fa59 = 1;
    fa5c = g_str0086fb90;
    fa78 = g_str0086fb08;
    break;
  case 1:
    fa57 = 0;
    fa58 = 0;
    fa59 = 0;
    fa5c = g_str0086fb88;
    fa78 = g_str00851479;
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x00698700
bool ShaderCompilerDictionary::EvaluateCondition(ShaderConditionNode *node,
                                                 i32 *result) {
  for (;;) {
    if (strcmp(node->token, "defined") == 0) {
      *result = (ShaderMacroDefinition *)Find(node->left->left->token) != NULL;
      return true;
    }
    if (strcmp(node->token, "\x80") != 0) {
      break;
    }
    node = node->left;
  }
  const char *token = node->token;
  if (strcmp(token, "!") == 0) {
    if (!EvaluateCondition(node->left, result)) {
      return false;
    }
    *result = *result == 0;
    return true;
  }
  i32 left;
  i32 right;
  if (strcmp(token, "&&") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left != 0 && right != 0;
    return true;
  }
  if (strcmp(token, "||") == 0) {
    if (EvaluateCondition(node->left, &left) && left != 0) {
      *result = left;
      return true;
    }
    if (!EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = right;
    return true;
  }
  if (strcmp(token, "==") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left == right;
    return true;
  }
  if (strcmp(token, "<=") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left <= right;
    return true;
  }
  if (strcmp(token, ">=") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left >= right;
    return true;
  }
  if (strcmp(token, "<") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left < right;
    return true;
  }
  if (strcmp(token, ">") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left > right;
    return true;
  }
  if (strcmp(token, "!=") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left != right;
    return true;
  }
  ShaderMacroDefinition *definition = (ShaderMacroDefinition *)Find(token);
  const char *value;
  if (definition != NULL) {
    ShaderMacroDefinition *next;
    do {
      next = (ShaderMacroDefinition *)Find(definition->value);
      if (next != NULL) {
        definition = next;
      }
    } while (next != NULL);
    value = definition->value;
  } else {
    // This input is reloaded after the definition lookup.
    value = reinterpret_cast<const volatile ShaderConditionNode *>(node)->token;
  }
  if (value == NULL || !IsNumericToken(value)) {
    return false;
  }
  *result = NuAToI(const_cast<char *>(value));
  return true;
}

const char *ShaderRegisterComponents(i32 first, i32 count);
extern i32 g_unk0086f9d0[];
struct Unk699740Var {
  u32 type;
  i32 index;
  i32 id;
  const char *text;
  i32 kind;
  u32 pad14;
  i32 vertex_register; // 0x18
  i32 pixel_register;  // 0x1c
  const char *getSemanticString() const;
  i32 flag;
};
struct Unk699740Uniform {
  char pad0[0x14];
  i32 register_index; // 0x14
};
struct ShaderUniformRecord;
class Unk699740Interp {
public:
  const char *getDefineMarker(const Unk699740Var &v);
  void addSymbol(const char *name, const char *value, bool constant);
  void Emit(ShaderCompilerBufferAllocator *out);
  void EmitDefines(ShaderCompilerBufferAllocator *out);
  void printUniforms(ShaderCompilerBufferAllocator *out);
  void printAttributes(ShaderCompilerBufferAllocator *out);
  void printVaryings(ShaderCompilerBufferAllocator *out);
  void Expand(struct Unk6999b0Node *node, ShaderCompilerBufferAllocator *out);
  i32 FUN_00697f40(const char *name);
  char pad0[0x57c];
  Unk699740Var *vars[0x104];
  i32 count; // 0x98c
  char pad990[0xa55 - 0x990];
  u8 output_suppressed; // 0xa55
  u8 pada56;
  u8 emit_semantics;           // 0xa57
  u8 emit_registers;           // 0xa58
  u8 emit_centroid;            // 0xa59
  const char *register_format; // 0xa5c
  u32 pada60;
  i32 profile; // 0xa64
  u32 pada68;
  i32 output_stage;         // 0xa6c
  i32 texcoord_count;       // 0xa70
  i32 color_count;          // 0xa74
  const char *profile_name; // 0xa78
  char pada7c[0xa8c - 0xa7c];
  ShaderCompilerBufferAllocator *active_output; // 0xa8c
};

char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);
struct ShaderSourceNode { // size 0x24
  char pad0[0x24];
  ShaderSourceNode(u32, i32, i32, const char *, i32, const char *, i32,
                   i32) throw();
};
struct Unk00698450Entry;
struct Unk00698450Table {
  Unk00698450Entry *Find(const char *name, i32 key);
  Unk00698450Entry *FindFlagged(const char *name);
  void InsertSorted(Unk00698450Entry *entry);
};

// Node of the parsed shader source; the union members depend on kind.
struct Unk6999b0Node {
  i32 kind;            // 0x0
  Unk6999b0Node *next; // 0x4
  union {
    struct {
      Unk6999b0Node *if_true;         // 0x8
      Unk6999b0Node *if_false;        // 0xc
      ShaderConditionNode *condition; // 0x10
    } branch;
    struct {
      const char *name;  // 0x8
      const char *value; // 0xc
    } definition;
    struct {
      u32 flags;                   // 0x8
      i32 type;                    // 0xc
      i32 array_count;             // 0x10
      const char *name;            // 0x14
      i32 semantic;                // 0x18
      const char *custom_semantic; // 0x1c
      i32 vertex_register;         // 0x20
      i32 pixel_register;          // 0x24
    } declaration;
    struct {
      u32 flags;        // 0x8
      i32 alias_depth;  // 0xc
      const char *name; // 0x10
    } reference;
    struct {
      u8 enabled; // 0x8
    } toggle;
    struct {
      u32 flags; // 0x8
    } emit;
    struct {
      const char *bytes; // 0x8
      i32 count;         // 0xc
    } text;
  };
};
extern const char g_str0086fbc8[];
extern const char *g_unk0099ac20[];
extern const char g_str0085cd2c[];

struct Named698350 {
  char *name;
  char *value;
  u8 constant;
};

static __forceinline char *PoolCopy698b10(ShaderCompilerDictionary *t,
                                          const char *s) {
  size_t n = strlen(s);
  char *p = t->pool;
  t->pool = p + n + 1;
  memcpy(p, s, n + 1);
  return p;
}

static __forceinline void AddSymbol698b10(ShaderCompilerDictionary *t,
                                          const char *name, const char *value,
                                          bool constant) {
  Named698350 *e = t->Find(name);
  if (e != NULL) {
    e->value = value != NULL ? PoolCopy698b10(t, value) : NULL;
    e->constant = constant;
    return;
  }
  char *nm = PoolCopy698b10(t, name);
  char *v = value != NULL ? PoolCopy698b10(t, value) : NULL;
  Named698350 *ne = (Named698350 *)(((u32)t->pool + 0xb) & 0xfffffff4);
  t->pool = (char *)ne + 0xc;
  Named698350 *slot;
  if (ne != NULL) {
    ne->name = nm;
    ne->value = v;
    ne->constant = constant;
    slot = ne;
  } else {
    slot = NULL;
  }
  t->items[t->count] = slot;
  t->count++;
}

// FUNCTION: LEGOBATMAN 0x00698b10
void Unk699740Interp::addSymbol(const char *name, const char *value,
                                bool constant) {
  AddSymbol698b10((ShaderCompilerDictionary *)this, name, value, constant);
}

#include <stdio.h>

// FUNCTION: LEGOBATMAN 0x00698c30
void Unk699740Interp::printUniforms(ShaderCompilerBufferAllocator *out) {
  for (i32 i = 0; i < count; i++) {
    Unk699740Var *v = vars[i];
    u32 flags;
    if (!(emit_centroid && ((flags = v->type) & 0x4020) == 0x4020)) {
      flags = v->type;
      bool uniform = (flags >> 5) & 1;
      if (!uniform || v->flag <= 0 ||
          ((ShaderCompilerDictionary *)this)->Find(v->text) != NULL) {
        continue;
      }
    }
    bool unavailable =
        output_stage == 0 ? (flags & 0x2000) == 0 : (flags & 0x1000) == 0;
    const char *marker = getDefineMarker(*v);
    out->append(g_str0086fb18);
    out->append(marker);
    out->append(g_str0086fb14);
    AddSymbol698b10((ShaderCompilerDictionary *)this, marker, 0, false);
    if (v->index == 0x15) {
      continue;
    }
    const char *shared =
        !unavailable && emit_semantics && (v->type & 0x4020) == 0x4020
            ? "shared "
            : "";
    char array_suffix[0x40];
    if (v->id >= 0) {
      sprintf(array_suffix, "[%d] ", v->id);
    } else if (v->id == -2) {
      sprintf(array_suffix, "[%d] ", FUN_00697f40(v->text));
    } else {
      array_suffix[0] = 0;
    }
    const char *separator;
    const char *semantic;
    if (emit_registers) {
      separator = ": ";
      semantic = v->getSemanticString();
    } else {
      separator = "";
      semantic = "";
    }
    char register_suffix[0x40];
    bool uniform = (v->type >> 5) & 1;
    if (!unavailable && uniform) {
      i32 index = output_stage == 0 ? v->vertex_register : v->pixel_register;
      Unk699740Uniform *record =
          (Unk699740Uniform *)NuShaderUniformGetByString(v->text);
      if (record != NULL) {
        index = record->register_index;
      }
      if (index >= 0 && (profile == 4 || profile == 5)) {
        sprintf(register_suffix, register_format, index);
      } else {
        register_suffix[0] = 0;
      }
    } else {
      register_suffix[0] = 0;
    }
    const char *type_name = g_unk0099ac20[v->index];
    out->append(shared);
    out->append("uniform ");
    out->append(type_name);
    out->append(g_str00859b14);
    out->append(v->text);
    out->append(array_suffix);
    out->append(separator);
    out->append(semantic);
    out->append(register_suffix);
    out->append(g_str0086fbc8);
  }
}

// FUNCTION: LEGOBATMAN 0x00698f50
void Unk699740Interp::printAttributes(ShaderCompilerBufferAllocator *out) {
  out->append("struct VertexInput { \r\n");
  for (i32 i = 0; i < count; i++) {
    Unk699740Var *v = vars[i];
    if (v->type == 0x2010 && v->flag > 0) {
      char array_suffix[0x40];
      if (v->id >= 0) {
        sprintf(array_suffix, "[%d] ", v->id);
      } else {
        array_suffix[0] = 0;
      }
      const char *marker = getDefineMarker(*v);
      out->append("\t#define ");
      out->append(marker);
      out->append(g_str0086fb14);
      addSymbol(marker, 0, false);
      const char *type_name = g_unk0099ac20[v->index];
      out->append("\t");
      out->append(type_name);
      out->append(g_str00859b14);
      out->append(v->text);
      out->append(array_suffix);
      out->append(": ");
      out->append(v->getSemanticString());
      out->append(g_str0086fbc8);
    }
  }
  out->append("};\r\n");
}

// FUNCTION: LEGOBATMAN 0x006990b0
void Unk699740Interp::printVaryings(ShaderCompilerBufferAllocator *out) {
  i32 i;
  i32 colors;
  i32 allocated;
  allocated = colors = 0;
  bool overflow = false;
  i32 used[16] = {0};
  const char *names[16] = {
      "texcoord0",  "texcoord1",  "texcoord2",  "texcoord3",
      "texcoord4",  "texcoord5",  "texcoord6",  "texcoord7",
      "texcoord8",  "texcoord9",  "texcoord10", "texcoord11",
      "texcoord12", "texcoord13", "texcoord14", "texcoord15"};
  out->append("struct VertexOutput { \r\n");
  for (i = 0; i < count; ++i) {
    Unk699740Var *v = vars[i];
    if (v->type != 0x3008 || v->flag <= 0) {
      continue;
    }
    const char *marker = getDefineMarker(*v);
    out->append("\t#define ");
    out->append(marker);
    out->append(g_str0086fb14);
    addSymbol(marker, 0, false);
    switch (v->kind) {
    case 12:
      out->append("\t#define ");
      out->append(v->text);
      out->append(" vout._");
      out->append(v->text);
      out->append(g_str0086fb14);
      out->append("\tfloat _");
      out->append(v->text);
      out->append(": FOG;\r\n");
      addSymbol(v->text, v->text, false);
      ++allocated;
      break;
    case 9:
      if (colors < color_count) {
        out->append("\t#define ");
        out->append(v->text);
        out->append(" vout._");
        out->append(v->text);
        out->append(g_str0086fb14);
        const char *type_name = g_unk0099ac20[v->index];
        out->append("\t");
        out->append(type_name);
        out->append(" _");
        out->append(v->text);
        out->append(": COLOR");
        out->append(colors++);
        out->append(g_str0086fbc8);
        addSymbol(v->text, v->text, false);
        ++allocated;
        break;
      }
    case 13: {
      i32 slot = -1;
      for (i32 j = 0; j < texcoord_count; ++j) {
        if (used[j] == 0) {
          used[j] += g_unk0086f9d0[v->index];
          ++allocated;
          slot = j;
          break;
        }
      }
      i32 size = g_unk0086f9d0[v->index];
      out->append("\t#define ");
      out->append(v->text);
      out->append(" vout.");
      out->append(names[slot]);
      out->append(ShaderRegisterComponents(used[slot] - size, size));
      out->append(g_str0086fb14);
      addSymbol(v->text, v->text, false);
      break;
    }
    case 2:
      out->append("\t#define ");
      out->append(v->text);
      out->append(" vout._");
      out->append(v->text);
      out->append(g_str0086fb14);
      out->append("\tfloat4 _");
      out->append(v->text);
      out->append(": POSITION;\r\n");
      addSymbol(v->text, v->text, false);
      ++allocated;
      break;
    case 3:
      out->append("\t#define ");
      out->append(v->text);
      out->append(" vout._");
      out->append(v->text);
      out->append(g_str0086fb14);
      out->append("\tfloat4 _");
      out->append(v->text);
      out->append(": POSITION1;\r\n");
      addSymbol(v->text, v->text, false);
      ++allocated;
      break;
    case 4:
      out->append("\t#define ");
      out->append(v->text);
      out->append(" vout._");
      out->append(v->text);
      out->append(g_str0086fb14);
      out->append("\tfloat4 _");
      out->append(v->text);
      out->append(": VPOS;\r\n");
      addSymbol(v->text, v->text, false);
      break;
    }
  }
  for (i = 0; i < count; ++i) {
    Unk699740Var *v = vars[i];
    if (v->type != 0x3008 || v->flag <= 0 || v->kind != 1) {
      continue;
    }
    i32 slot = -1;
    if (!overflow) {
      for (i32 j = 0; j < texcoord_count; ++j) {
        if (used[j] == 0) {
          used[j] += g_unk0086f9d0[v->index];
          ++allocated;
          slot = j;
          break;
        }
      }
      overflow = slot == -1 || allocated >= 11;
    }
    if (slot == -1) {
      for (i32 j = 0; j < 16; ++j) {
        if (4 - used[j] >= g_unk0086f9d0[v->index]) {
          used[j] += g_unk0086f9d0[v->index];
          slot = j;
          break;
        }
      }
    }
    i32 size = g_unk0086f9d0[v->index];
    out->append("\t#define ");
    out->append(v->text);
    out->append(" vout.");
    const char *alias = names[slot];
    out->append(alias);
    out->append(ShaderRegisterComponents(used[slot] - size, size));
    out->append(g_str0086fb14);
    addSymbol(v->text, alias, false);
  }
  const char *type_names[4] = {"float1", "float2", "float3", "float4"};
  for (i = 0; i < 16; ++i) {
    i32 size = used[i];
    if (size > 0) {
      out->append("\t");
      out->append(type_names[size - 1]);
      out->append(" texcoord");
      out->append(i);
      out->append(": TEXCOORD");
      out->append(i);
      out->append(profile_name);
      out->append(g_str0086fbc8);
    }
  }
  out->append("};\r\n");
}

// FUNCTION: LEGOBATMAN 0x00699740
void Unk699740Interp::Emit(ShaderCompilerBufferAllocator *out) {
  for (i32 i = 0; i < count; i++) {
    Unk699740Var *v = vars[i];
    if (v->type == 0x2002 && v->flag > 0) {
      const char *marker = getDefineMarker(*v);
      out->append(g_str0086fb18);
      out->append(marker);
      out->append(g_str0086fb14);
      addSymbol(marker, 0, false);
      out->append(g_unk0099ac20[v->index]);
      out->append(g_str00859b14);
      out->append(v->text);
      out->append(g_str0086fbc8);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00699820
void Unk699740Interp::EmitDefines(ShaderCompilerBufferAllocator *out) {
  char buf[0x40];
  for (i32 i = 0; i < count; i++) {
    Unk699740Var *v = vars[i];
    if (v->type == 0x1004 && v->flag > 0) {
      if (v->id >= 0) {
        sprintf(buf, "[%d] ", v->id);
      } else if (v->id == -2) {
        sprintf(buf, "[%d] ", FUN_00697f40(v->text));
      } else {
        buf[0] = 0;
      }
      const char *marker = getDefineMarker(*v);
      out->append(g_str0086fb18);
      out->append(marker);
      out->append(g_str0086fb14);
      addSymbol(marker, 0, false);
      out->append(g_unk0099ac20[v->index]);
      out->append(g_str00859b14);
      out->append(v->text);
      out->append(buf);
      if (v->kind != 1) {
        out->append(g_str0085cd2c);
        out->append(v->getSemanticString());
      }
      out->append(g_str0086fbc8);
    }
  }
}

// EvaluateValue is not declared in ShaderCompilerDictionary (nu3d_types.h).
struct ShaderCompilerDictionaryValue : ShaderCompilerDictionary {
  i32 EvaluateValue(ShaderConditionNode *node);
};

// FUNCTION: LEGOBATMAN 0x00699990
i32 ShaderCompilerDictionaryValue::EvaluateValue(ShaderConditionNode *node) {
  i32 value;
  return EvaluateCondition(node, &value) ? value : 0;
}

#include <new>

// FUNCTION: LEGOBATMAN 0x006999b0
void Unk699740Interp::Expand(Unk6999b0Node *node,
                             ShaderCompilerBufferAllocator *out) {
  ShaderCompilerBufferAllocator *saved_output = active_output;
  active_output = out;
  while (node != NULL) {
    switch (node->kind) {
    case 0: {
      i32 value;
      ShaderConditionNode *condition = node->branch.condition;
      if (((ShaderCompilerDictionary *)this)
              ->EvaluateCondition(condition, &value) &&
          value != 0) {
        Expand(node->branch.if_true, out);
      } else if (node->branch.if_false != NULL) {
        Expand(node->branch.if_false, out);
      }
      break;
    }
    case 1:
      addSymbol(node->definition.name, node->definition.value, 0);
      if (output_suppressed == 0 && out != NULL) {
        const char *value =
            node->definition.value != NULL ? node->definition.value : "";
        out->append("#define ");
        out->append(node->definition.name);
        out->append(" ");
        out->append(value);
        out->append("\r\n");
      }
      break;
    case 2:
      if (out != NULL) {
        out->append("#undef ");
        out->append(node->definition.name);
        out->append("\r\n");
      }
      break;
    case 3: {
      const char *name = node->declaration.name;
      if (((Unk00698450Table *)this)->Find(name, node->declaration.flags) ==
          NULL) {
        VirtualStackAllocator *arena =
            (VirtualStackAllocator *)((char *)this + 0xa44);
        name = node->declaration.name;
        name = ShaderCloneArenaString(name, arena);
        const char *custom = node->declaration.custom_semantic != NULL
                                 ? ShaderCloneArenaString(
                                       node->declaration.custom_semantic, arena)
                                 : NULL;
        void *storage = (void *)(((u32)arena->cursor + 0xf) & ~0xf);
        arena->cursor = (u8 *)storage + sizeof(ShaderSourceNode);
        ((Unk00698450Table *)this)
            ->InsertSorted((Unk00698450Entry *)new (storage) ShaderSourceNode(
                node->declaration.flags, node->declaration.type,
                node->declaration.array_count, name, node->declaration.semantic,
                custom, node->declaration.vertex_register,
                node->declaration.pixel_register));
      }
      break;
    }
    case 4: {
      const char *name = node->reference.name;
      i32 depth = node->reference.alias_depth;
      for (i32 i = 0; i < depth; ++i) {
        name = ((ShaderCompilerDictionary *)this)->Find(name)->value;
      }
      u32 flags = node->reference.flags;
      Unk699740Var *definition =
          (Unk699740Var *)((Unk00698450Table *)this)->Find(name, flags);
      bool uniform = (node->reference.flags >> 5) & 1;
      if (definition == NULL && uniform) {
        definition =
            (Unk699740Var *)((Unk00698450Table *)this)->FindFlagged(name);
      }
      if (definition != NULL) {
        ++definition->flag;
        const char *rendered = getDefineMarker(*definition);
        addSymbol(rendered, NULL, 0);
      }
      break;
    }
    case 5:
      output_suppressed = node->toggle.enabled == 0;
      break;
    case 6:
      if (out != NULL) {
        u32 flags = node->emit.flags;
        bool program = (flags >> 5) & 1;
        if (program) {
          printUniforms(out);
        } else if (flags == 0x2010) {
          printAttributes(out);
        } else if (flags == 0x3008) {
          printVaryings(out);
        } else if (flags == 0x2002) {
          Emit(out);
        } else if (flags == 0x1004) {
          EmitDefines(out);
        }
      }
      break;
    case 7:
      if (out != NULL) {
        ((ShaderCompilerBufferAllocator *)out)
            ->append(node->text.bytes, node->text.count);
      }
      break;
    }
    node = node->next;
  }
  active_output = saved_output;
}
