// nu2api/nu3d/unk_00698530.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include "shaderbuilder.h"

#include "unk_0069c890_api.h"

// GLOBAL: LEGOBATMAN 0x0086fb14
extern const char g_str0086fb14[4] = "\r\n";

// FUNCTION: LEGOBATMAN 0x00698530
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00698530(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include "shader_alloc_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int NuAToI(const char *s);

struct VirtualStackAllocator;
struct NuPadUnk006d7400 {
  char pad[0x10];
  NuPadUnk006d7400(int *pool, int size);
  ~NuPadUnk006d7400();
};
extern "C" void ShaderLexicalClassesInit(void) throw(...);
extern const char g_str0086fb08[12] = "_centroid";
extern const char g_str0086fb88[8] = ": c%d";

// FUNCTION: LEGOBATMAN 0x00698550
PreInterpretor::PreInterpretor(VirtualStackAllocator &memory, int lang)
    : symbol_pool(memory, 0x4000), pool_b(memory, 0x4800),
      marker(memory, 0x100) {
  active_output = 0;
  ShaderLexicalClassesInit();
  this->lang = lang;
  symbol_count = 0;
  variable_count = 0;
  limit_count = 0;
  unk_a54 = 1;
  output_suppressed = 0;
  unk_a56 = 0;
  version = 4;
  texcoord_count = 8;
  color_count = 2;
  low_end_intel = 0;
  switch (lang) {
  default:
    emit_semantics = 1;
    emit_registers = 1;
    emit_centroid = 1;
    register_format = ": register(c%d)";
    profile_name = g_str0086fb08;
    break;
  case 1:
    emit_semantics = 0;
    emit_registers = 0;
    emit_centroid = 0;
    register_format = g_str0086fb88;
    profile_name = "";
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x00698700
bool PreInterpretor::evaluateExpressionRecurse(OpNode *node, int &result) {
  for (;;) {
    if (strcmp(node->token, "defined") == 0) {
      result = findSymbol(node->left->left->token) != NULL;
      return true;
    }
    if (strcmp(node->token, "\x80") != 0) {
      break;
    }
    node = node->left;
  }
  const char *token = node->token;
  if (strcmp(token, "!") == 0) {
    if (!evaluateExpressionRecurse(node->left, result)) {
      return false;
    }
    result = result == 0;
    return true;
  }
  i32 left;
  i32 right;
  if (strcmp(token, "&&") == 0) {
    if (!evaluateExpressionRecurse(node->left, left) ||
        !evaluateExpressionRecurse(node->right, right)) {
      return false;
    }
    result = left != 0 && right != 0;
    return true;
  }
  if (strcmp(token, "||") == 0) {
    if (evaluateExpressionRecurse(node->left, left) && left != 0) {
      result = left;
      return true;
    }
    if (!evaluateExpressionRecurse(node->right, right)) {
      return false;
    }
    result = right;
    return true;
  }
  if (strcmp(token, "==") == 0) {
    if (!evaluateExpressionRecurse(node->left, left) ||
        !evaluateExpressionRecurse(node->right, right)) {
      return false;
    }
    result = left == right;
    return true;
  }
  if (strcmp(token, "<=") == 0) {
    if (!evaluateExpressionRecurse(node->left, left) ||
        !evaluateExpressionRecurse(node->right, right)) {
      return false;
    }
    result = left <= right;
    return true;
  }
  if (strcmp(token, ">=") == 0) {
    if (!evaluateExpressionRecurse(node->left, left) ||
        !evaluateExpressionRecurse(node->right, right)) {
      return false;
    }
    result = left >= right;
    return true;
  }
  if (strcmp(token, "<") == 0) {
    if (!evaluateExpressionRecurse(node->left, left) ||
        !evaluateExpressionRecurse(node->right, right)) {
      return false;
    }
    result = left < right;
    return true;
  }
  if (strcmp(token, ">") == 0) {
    if (!evaluateExpressionRecurse(node->left, left) ||
        !evaluateExpressionRecurse(node->right, right)) {
      return false;
    }
    result = left > right;
    return true;
  }
  if (strcmp(token, "!=") == 0) {
    if (!evaluateExpressionRecurse(node->left, left) ||
        !evaluateExpressionRecurse(node->right, right)) {
      return false;
    }
    result = left != right;
    return true;
  }
  Symbol *definition = findSymbol(token);
  const char *value;
  if (definition != NULL) {
    Symbol *next;
    do {
      next = findSymbol(definition->value);
      if (next != NULL) {
        definition = next;
      }
    } while (next != NULL);
    value = definition->value;
  } else {
    // This input is reloaded after the definition lookup.
    value = reinterpret_cast<const volatile OpNode *>(node)->token;
  }
  if (value == NULL || !isValidInteger(value)) {
    return false;
  }
  result = NuAToI(const_cast<char *>(value));
  return true;
}

const char *ShaderRegisterComponents(i32 first, i32 variable_count);
extern const i32 g_unk0086f9d0[];
struct Unk699740Uniform {
  char pad0[0x14];
  i32 register_index; // 0x14
};
struct ShaderUniformRecord;

char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);

// Node of the parsed shader source; the union members depend on kind.
struct PreNode {
  i32 kind;      // 0x0
  PreNode *next; // 0x4
  union {
    struct {
      PreNode *if_true;  // 0x8
      PreNode *if_false; // 0xc
      OpNode *condition; // 0x10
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
// GLOBAL: LEGOBATMAN 0x0099ac20
const char *g_unk0099ac20[23] = {
    "undefined", "float",     "float",       "float2", "float3", "float4",
    "float3x3",  "float4x4",  "half",        "half",   "half2",  "half3",
    "half4",     "half3x3",   "half4x4",     "bool",   "int",    "sampler1D",
    "sampler2D", "sampler3D", "samplerCUBE", "hook"};

static __forceinline char *PoolCopy698b10(PreInterpretor *t, const char *s) {
  size_t n = strlen(s);
  char *p = (char *)t->symbol_pool.cursor;
  t->symbol_pool.cursor = (u8 *)p + n + 1;
  memcpy(p, s, n + 1);
  return p;
}

static __forceinline void AddSymbol698b10(PreInterpretor *t, const char *name,
                                          const char *value, bool constant) {
  PreInterpretor::Symbol *e = t->findSymbol(name);
  if (e != NULL) {
    e->value = value != NULL ? PoolCopy698b10(t, value) : NULL;
    e->constant = constant;
    return;
  }
  char *nm = PoolCopy698b10(t, name);
  char *v = value != NULL ? PoolCopy698b10(t, value) : NULL;
  PreInterpretor::Symbol *ne =
      (PreInterpretor::Symbol *)(((u32)t->symbol_pool.cursor + 0xb) &
                                 0xfffffff4);
  t->symbol_pool.cursor = (u8 *)ne + 0xc;
  PreInterpretor::Symbol *slot;
  if (ne != NULL) {
    ne->name = nm;
    ne->value = v;
    ne->constant = constant;
    slot = ne;
  } else {
    slot = NULL;
  }
  t->symbols[t->symbol_count] = slot;
  t->symbol_count++;
}

// FUNCTION: LEGOBATMAN 0x00698b10
void PreInterpretor::addSymbol(const char *name, const char *value,
                               bool constant) {
  AddSymbol698b10(this, name, value, constant);
}

#include <stdio.h>

// FUNCTION: LEGOBATMAN 0x00698c30
void PreInterpretor::printUniforms(StringBuffer *out) {
  for (i32 i = 0; i < variable_count; i++) {
    PreInterpretor::Variable *v = variables[i];
    u32 flags;
    if (!(emit_centroid && ((flags = v->type) & 0x4020) == 0x4020)) {
      flags = v->type;
      bool uniform = (flags >> 5) & 1;
      if (!uniform || v->uses <= 0 || findSymbol(v->name) != NULL) {
        continue;
      }
    }
    bool unavailable =
        output_stage == 0 ? (flags & 0x2000) == 0 : (flags & 0x1000) == 0;
    const char *marker = getDefineMarker(*v);
    out->append("#define ");
    out->append(marker);
    out->append(g_str0086fb14);
    AddSymbol698b10(this, marker, 0, false);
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
      sprintf(array_suffix, "[%d] ", getUniformArrayLimit(v->name));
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
    bool uniform = ((u32)v->type >> 5) & 1;
    if (!unavailable && uniform) {
      i32 index = output_stage == 0 ? v->vertex_register : v->pixel_register;
      Unk699740Uniform *record =
          (Unk699740Uniform *)NuShaderUniformGetByString(v->name);
      if (record != NULL) {
        index = record->register_index;
      }
      if (index >= 0 && (version == 4 || version == 5)) {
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
    out->append(" ");
    out->append(v->name);
    out->append(array_suffix);
    out->append(separator);
    out->append(semantic);
    out->append(register_suffix);
    out->append(";\r\n");
  }
}

// FUNCTION: LEGOBATMAN 0x00698f50
void PreInterpretor::printAttributes(StringBuffer *out) {
  out->append("struct VertexInput { \r\n");
  for (i32 i = 0; i < variable_count; i++) {
    PreInterpretor::Variable *v = variables[i];
    if (v->type == 0x2010 && v->uses > 0) {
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
      out->append(" ");
      out->append(v->name);
      out->append(array_suffix);
      out->append(": ");
      out->append(v->getSemanticString());
      out->append(";\r\n");
    }
  }
  out->append("};\r\n");
}

// FUNCTION: LEGOBATMAN 0x006990b0
void PreInterpretor::printVaryings(StringBuffer *out) {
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
  for (i = 0; i < variable_count; ++i) {
    PreInterpretor::Variable *v = variables[i];
    if (v->type != 0x3008 || v->uses <= 0) {
      continue;
    }
    const char *marker = getDefineMarker(*v);
    out->append("\t#define ");
    out->append(marker);
    out->append(g_str0086fb14);
    addSymbol(marker, 0, false);
    switch (v->semantic) {
    case 12:
      out->append("\t#define ");
      out->append(v->name);
      out->append(" vout._");
      out->append(v->name);
      out->append(g_str0086fb14);
      out->append("\tfloat _");
      out->append(v->name);
      out->append(": FOG;\r\n");
      addSymbol(v->name, v->name, false);
      ++allocated;
      break;
    case 9:
      if (colors < color_count) {
        out->append("\t#define ");
        out->append(v->name);
        out->append(" vout._");
        out->append(v->name);
        out->append(g_str0086fb14);
        const char *type_name = g_unk0099ac20[v->index];
        out->append("\t");
        out->append(type_name);
        out->append(" _");
        out->append(v->name);
        out->append(": COLOR");
        out->append(colors++);
        out->append(";\r\n");
        addSymbol(v->name, v->name, false);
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
      out->append(v->name);
      out->append(" vout.");
      out->append(names[slot]);
      out->append(ShaderRegisterComponents(used[slot] - size, size));
      out->append(g_str0086fb14);
      addSymbol(v->name, v->name, false);
      break;
    }
    case 2:
      out->append("\t#define ");
      out->append(v->name);
      out->append(" vout._");
      out->append(v->name);
      out->append(g_str0086fb14);
      out->append("\tfloat4 _");
      out->append(v->name);
      out->append(": POSITION;\r\n");
      addSymbol(v->name, v->name, false);
      ++allocated;
      break;
    case 3:
      out->append("\t#define ");
      out->append(v->name);
      out->append(" vout._");
      out->append(v->name);
      out->append(g_str0086fb14);
      out->append("\tfloat4 _");
      out->append(v->name);
      out->append(": POSITION1;\r\n");
      addSymbol(v->name, v->name, false);
      ++allocated;
      break;
    case 4:
      out->append("\t#define ");
      out->append(v->name);
      out->append(" vout._");
      out->append(v->name);
      out->append(g_str0086fb14);
      out->append("\tfloat4 _");
      out->append(v->name);
      out->append(": VPOS;\r\n");
      addSymbol(v->name, v->name, false);
      break;
    }
  }
  for (i = 0; i < variable_count; ++i) {
    PreInterpretor::Variable *v = variables[i];
    if (v->type != 0x3008 || v->uses <= 0 || v->semantic != 1) {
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
    out->append(v->name);
    out->append(" vout.");
    const char *alias = names[slot];
    out->append(alias);
    out->append(ShaderRegisterComponents(used[slot] - size, size));
    out->append(g_str0086fb14);
    addSymbol(v->name, alias, false);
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
      out->append(";\r\n");
    }
  }
  out->append("};\r\n");
}

// FUNCTION: LEGOBATMAN 0x00699740
void PreInterpretor::printVsLocal(StringBuffer *out) {
  for (i32 i = 0; i < variable_count; i++) {
    PreInterpretor::Variable *v = variables[i];
    if (v->type == 0x2002 && v->uses > 0) {
      const char *marker = getDefineMarker(*v);
      out->append("#define ");
      out->append(marker);
      out->append(g_str0086fb14);
      addSymbol(marker, 0, false);
      out->append(g_unk0099ac20[v->index]);
      out->append(" ");
      out->append(v->name);
      out->append(";\r\n");
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00699820
void PreInterpretor::printFsLocal(StringBuffer *out) {
  char buf[0x40];
  for (i32 i = 0; i < variable_count; i++) {
    PreInterpretor::Variable *v = variables[i];
    if (v->type == 0x1004 && v->uses > 0) {
      if (v->id >= 0) {
        sprintf(buf, "[%d] ", v->id);
      } else if (v->id == -2) {
        sprintf(buf, "[%d] ", getUniformArrayLimit(v->name));
      } else {
        buf[0] = 0;
      }
      const char *marker = getDefineMarker(*v);
      out->append("#define ");
      out->append(marker);
      out->append(g_str0086fb14);
      addSymbol(marker, 0, false);
      out->append(g_unk0099ac20[v->index]);
      out->append(" ");
      out->append(v->name);
      out->append(buf);
      if (v->semantic != 1) {
        out->append(":");
        out->append(v->getSemanticString());
      }
      out->append(";\r\n");
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00699990
i32 PreInterpretor::evaluateValue(OpNode *node) {
  i32 value;
  return evaluateExpressionRecurse(node, value) ? value : 0;
}

#include <new>

// FUNCTION: LEGOBATMAN 0x006999b0
void PreInterpretor::execute(PreNode *node, StringBuffer *out) {
  StringBuffer *saved_output = active_output;
  active_output = out;
  while (node != NULL) {
    switch (node->kind) {
    case 0: {
      i32 value;
      OpNode *condition = node->branch.condition;
      if (evaluateExpressionRecurse(condition, value) && value != 0) {
        execute(node->branch.if_true, out);
      } else if (node->branch.if_false != NULL) {
        execute(node->branch.if_false, out);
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
      if (findVariable(name, node->declaration.flags) == NULL) {
        VirtualStackAllocator *arena = &pool_b;
        name = node->declaration.name;
        name = ShaderCloneArenaString(name, arena);
        const char *custom = node->declaration.custom_semantic != NULL
                                 ? ShaderCloneArenaString(
                                       node->declaration.custom_semantic, arena)
                                 : NULL;
        void *storage = (void *)(((u32)arena->cursor + 0xf) & ~0xf);
        arena->cursor = (u8 *)storage + sizeof(Variable);
        addVariable(new (storage) Variable(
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
        name = findSymbol(name)->value;
      }
      u32 flags = node->reference.flags;
      PreInterpretor::Variable *definition = findVariable(name, flags);
      bool uniform = (node->reference.flags >> 5) & 1;
      if (definition == NULL && uniform) {
        definition = getVariableAsSharedUniform(name);
      }
      if (definition != NULL) {
        ++definition->uses;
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
          printVsLocal(out);
        } else if (flags == 0x1004) {
          printFsLocal(out);
        }
      }
      break;
    case 7:
      if (out != NULL) {
        ((StringBuffer *)out)->append(node->text.bytes, node->text.count);
      }
      break;
    }
    node = node->next;
  }
  active_output = saved_output;
}
