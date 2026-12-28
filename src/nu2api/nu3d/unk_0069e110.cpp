// nu2api/nu3d/unk_0069e110.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_0069e110_api.h"

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "graphbuilder.h"
#include "shaderparsernodes.h"
#include "nu3d_types.h"
#include "shader_alloc_unk.h"
#ifdef _MSC_VER
#include <xmemory>
#else
#include <memory>
#endif
#include <string>
#include <vector>
#include <memory>

#include "../nucore/nupad_gen_api.h"
#include "shader_lexical.h"

#ifdef _MSC_VER // copies of its library's inline functions

extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct ShaderIterDeref {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

struct Unk_0069dc40_s {
  Unk_0069dc40_s *Get();
};

// FUNCTION: LEGOBATMAN 0x0069dc40
Unk_0069dc40_s *Unk_0069dc40_s::Get() { return this; }

// FUNCTION: LEGOBATMAN 0x0069dc50
void **ShaderIterDeref::Deref() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  return ptr;
}

struct ShaderIterDiff {
  void *container;
  void **ptr;
  i32 Diff(const ShaderIterDiff &other) const;
};

struct Unk_0069dc80_s {
  u8 unk_00[0x14];
  i32 value; // 0x14
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0069dc80
i32 Unk_0069dc80_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0069dc90 std::basic_string<char, std::char_traits<char>>::_Myptr(void) const

struct Unk_0069dca0_s {
  Unk_0069dca0_s *Get(i32 a);
};

// FUNCTION: LEGOBATMAN 0x0069dca0
Unk_0069dca0_s *Unk_0069dca0_s::Get(i32 a) { return this; }

// std::allocator::deallocate, out of line.
struct Unk_0069dcb0_s {
  void Deallocate(void *p, u32 n);
};

// FUNCTION: LEGOBATMAN 0x0069dcb0
void Unk_0069dcb0_s::Deallocate(void *p, u32 n) { operator delete(p); }

struct Unk_0069dcc0_s {
  Unk_0069dcc0_s *Get(i32 a);
};

// FUNCTION: LEGOBATMAN 0x0069dcc0
Unk_0069dcc0_s *Unk_0069dcc0_s::Get(i32 a) { return this; }

struct Unk_0069dcd0_s {
  void Deallocate(void *p, u32 n);
};

// FUNCTION: LEGOBATMAN 0x0069dcd0
void Unk_0069dcd0_s::Deallocate(void *p, u32 n) { operator delete(p); }

// FUNCTION: LEGOBATMAN 0x0069dd20
i32 Unk_0069dd20(void) { return 0x3fffffff; }

// FUNCTION: LEGOBATMAN 0x0069dd30
i32 ShaderIterDiff::Diff(const ShaderIterDiff &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr - other.ptr;
}

struct ShaderIterEq {
  void *container;
  void **ptr;
  bool Equal(const ShaderIterEq &other) const;
};

// FUNCTION: LEGOBATMAN 0x0069dd60
bool ShaderIterEq::Equal(const ShaderIterEq &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr == other.ptr;
}

struct Unk_0069dd90_s {
  Unk_0069dd90_s *Get(i32 a);
};

// FUNCTION: LEGOBATMAN 0x0069dd90
Unk_0069dd90_s *Unk_0069dd90_s::Get(i32 a) { return this; }

struct ShaderIterAdd {
  struct View {
    char pad0[4];
    void **begin;
    void **end;
  } *container;
  void **ptr;
  ShaderIterAdd &Add(i32 n);
};

struct Unk_0069dda0_s {
  Unk_0069dda0_s *Get();
};

// FUNCTION: LEGOBATMAN 0x0069dda0
Unk_0069dda0_s *Unk_0069dda0_s::Get() { return this; }

// FUNCTION: LEGOBATMAN 0x0069ddb0
i32 Unk_0069ddb0(void) { return -1; }

// FUNCTION: LEGOBATMAN 0x0069ddc0
ShaderIterAdd &ShaderIterAdd::Add(i32 n) {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  void **p = ptr + n;
  if (p > container->end || p < container->begin) {
    _invalid_parameter_noinfo();
  }
  ptr += n;
  return *this;
}

struct ShaderParserInclude;

// FUNCTION: LEGOBATMAN 0x0069de00
template bool
std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Inside(
    const char *);

template <class T> void SafeDeleteArray(T *&p) {
  if (p != 0) {
    delete[] p;
    p = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0069de40
template void SafeDeleteArray<char const>(char const *&);

// FUNCTION: LEGOBATMAN 0x0069de60
template ShaderParserInclude **
std::_Allocate<ShaderParserInclude *>(unsigned int, ShaderParserInclude **);

// FUNCTION: LEGOBATMAN 0x0069dec0
template char *std::_Allocate<char>(unsigned int, char *);

// The copy constructor VC8 generates for std::bad_alloc, which _Allocate
// throws. A friend declaration only names it for the annotation: it has no
// source line of its own.
struct Unk_0069df20_Name {
  // FUNCTION: LEGOBATMAN 0x0069df20
  friend std::bad_alloc::bad_alloc(const std::bad_alloc &);
};

// FUNCTION: LEGOBATMAN 0x0069df40
template std::_Scalar_ptr_iterator_tag std::_Ptr_cat<char *, char *>(char *&,
                                                                     char *&);

// The char_traits<char> copy and move wrappers are byte-identical in pairs:
// each pair is instantiated under both overloads of _Traits_helper.
// FUNCTION: LEGOBATMAN 0x0069df50
template char *std::_Traits_helper::copy_s<std::char_traits<char>>(char *,
                                                                   size_t,
                                                                   const char *,
                                                                   size_t);

// FUNCTION: LEGOBATMAN 0x0069df80
i32 Unk_0069df80(i32 a) { return a; }

// FUNCTION: LEGOBATMAN 0x0069df90
template std::_Scalar_ptr_iterator_tag
std::_Ptr_cat<ShaderParserInclude **, ShaderParserInclude **>(
    ShaderParserInclude **&, ShaderParserInclude **&);

// FUNCTION: LEGOBATMAN 0x0069dfa0
template ShaderParserInclude **
stdext::unchecked_copy<ShaderParserInclude **, ShaderParserInclude **>(
    ShaderParserInclude **, ShaderParserInclude **, ShaderParserInclude **);

// FUNCTION: LEGOBATMAN 0x0069dfe0
template char *std::_Traits_helper::move_s<std::char_traits<char>>(char *,
                                                                   size_t,
                                                                   const char *,
                                                                   size_t);

// FUNCTION: LEGOBATMAN 0x0069e010
void Unk_0069e010(void) {}

// FUNCTION: LEGOBATMAN 0x0069e020
template void std::_Fill<ShaderParserInclude **, ShaderParserInclude *>(
    ShaderParserInclude **, ShaderParserInclude **,
    ShaderParserInclude *const &);

// FUNCTION: LEGOBATMAN 0x0069e040
template std::_Undefined_move_tag
std::_Move_cat<ShaderParserInclude **>(ShaderParserInclude **const &);

typedef struct Unk_0069e050_s {
  i32 value; // 0x0
} Unk_0069e050_t;

// FUNCTION: LEGOBATMAN 0x0069e050
i32 Unk_0069e050(Unk_0069e050_t *p) { return p->value; }

// A vector of something else: the parser's own copy is 0x0069f2c0.
struct Unk_0069e060Elem;
// FUNCTION: LEGOBATMAN 0x0069e060
template Unk_0069e060Elem **
stdext::_Unchecked_move_backward<Unk_0069e060Elem **, Unk_0069e060Elem **>(
    Unk_0069e060Elem **, Unk_0069e060Elem **, Unk_0069e060Elem **);

// FUNCTION: LEGOBATMAN 0x0069e090
i32 Unk_0069e090(i32 a) { return a; }

// FUNCTION: LEGOBATMAN 0x0069e0a0
template void
std::_Fill_n<ShaderParserInclude **, unsigned int, ShaderParserInclude *>(
    ShaderParserInclude **, unsigned int, ShaderParserInclude *const &,
    std::_Range_checked_iterator_tag);

// FUNCTION: LEGOBATMAN 0x0069e0d0
template ShaderParserInclude **
stdext::_Unchecked_uninitialized_move<ShaderParserInclude **,
                                      ShaderParserInclude **,
                                      std::allocator<ShaderParserInclude *>>(
    ShaderParserInclude **, ShaderParserInclude **, ShaderParserInclude **,
    std::allocator<ShaderParserInclude *> &);

// FUNCTION: LEGOBATMAN 0x0069e100
void Unk_0069e100(void) {}

// FUNCTION: LEGOBATMAN 0x0069e110
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069e110(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#endif

i32 ShaderConditionPrecedence(const char *token);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069e370
extern "C" bool ShaderConditionHigherPrecedence(const char *left,
                                                const char *right) {
  return ShaderConditionPrecedence(left) > ShaderConditionPrecedence(right);
}

#ifdef _MSC_VER // copies of its library's inline functions

void operator delete(void *p);

struct ShaderIterIncB {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  ShaderIterIncB &Inc();
};

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// FUNCTION: LEGOBATMAN 0x0069e430
ShaderIterIncB &ShaderIterIncB::Inc() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  ++ptr;
  return *this;
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x0069e460
template void
    std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Eos(
        size_type);

struct ShaderIterDerefB {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

// FUNCTION: LEGOBATMAN 0x0069e3e0
void **ShaderIterDerefB::Deref() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  return ptr;
}

struct Unk_0069e410_s {
  Unk_0069e410_s *Get(i32 a);
};

// FUNCTION: LEGOBATMAN 0x0069e410
Unk_0069e410_s *Unk_0069e410_s::Get(i32 a) { return this; }

struct Unk_0069e420_s {
  Unk_0069e420_s *Get(i32 a);
};

// FUNCTION: LEGOBATMAN 0x0069e420
Unk_0069e420_s *Unk_0069e420_s::Get(i32 a) { return this; }

struct ShaderIterDiffB {
  void *container;
  void **ptr;
  i32 Diff(const ShaderIterDiffB &other) const;
};

// FUNCTION: LEGOBATMAN 0x0069e480
i32 Unk_0069e480(void) { return 0x3fffffff; }

// std::allocator<ShaderParserInclude *>::allocate; the two allocators' names
// are alike without their template arguments, hence the views.
struct ShaderParserIncludeAllocView {
  ShaderParserInclude **Allocate(u32 count);
};

// FUNCTION: LEGOBATMAN 0x0069e490
ShaderParserInclude **ShaderParserIncludeAllocView::Allocate(u32 count) {
  return std::_Allocate<ShaderParserInclude *>(count,
                                               (ShaderParserInclude **)0);
}

// FUNCTION: LEGOBATMAN 0x0069e4b0
i32 ShaderIterDiffB::Diff(const ShaderIterDiffB &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr - other.ptr;
}

// FUNCTION: LEGOBATMAN 0x0069e4e0
template std::_Vector_const_iterator<ShaderParserInclude *,
                                     std::allocator<ShaderParserInclude *>>::
    _Vector_const_iterator(ShaderParserInclude **,
                           const std::_Container_base *);

struct ShaderIterNe {
  void *container;
  void **ptr;
  bool NotEqual(const ShaderIterNe &other) const;
};

// FUNCTION: LEGOBATMAN 0x0069e520
bool ShaderIterNe::NotEqual(const ShaderIterNe &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr != other.ptr;
}

struct ShaderIterPostInc {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  ShaderIterPostInc PostInc(int);
};

// FUNCTION: LEGOBATMAN 0x0069e550
i32 Unk_0069e550(void) { return -2; }

// FUNCTION: LEGOBATMAN 0x0069e620
void Unk_0069e620(void) {}

typedef struct Unk_0069e630_s {
  i32 value; // 0x0
} Unk_0069e630_t;

// FUNCTION: LEGOBATMAN 0x0069e630
i32 Unk_0069e630(Unk_0069e630_t *p) { return p->value; }

// The element types of these further std::vector instantiations are unknown.
struct Unk_0069e640Elem;

// FUNCTION: LEGOBATMAN 0x0069e640
template Unk_0069e640Elem **
stdext::_Unchecked_move_backward<Unk_0069e640Elem **, Unk_0069e640Elem **>(
    Unk_0069e640Elem **, Unk_0069e640Elem **, Unk_0069e640Elem **);

// FUNCTION: LEGOBATMAN 0x0069e670
template void
std::_Fill_n<Unk_0069e640Elem **, unsigned int, Unk_0069e640Elem *>(
    Unk_0069e640Elem **, unsigned int, Unk_0069e640Elem *const &,
    std::random_access_iterator_tag, std::_Range_checked_iterator_tag);

// FUNCTION: LEGOBATMAN 0x0069e6a0
// The four _Umove bodies are byte-identical; each is instantiated under another
// of the STL's names for it so that match.py can tell the symbols apart.
template Unk_0069e640Elem **
std::_Uninitialized_copy<Unk_0069e640Elem **, Unk_0069e640Elem **,
                         std::allocator<Unk_0069e640Elem *>>(
    Unk_0069e640Elem **, Unk_0069e640Elem **, Unk_0069e640Elem **,
    std::allocator<Unk_0069e640Elem *> &);

#endif

// FUNCTION: LEGOBATMAN 0x0069e920
void GraphBuilder::PushNode(OpNode *condition) {
  FlushText();
  tail = &branches[branch_count - 1]->if_false;
  ShaderParserBranchNode *node = new (arena) ShaderParserBranchNode(condition);
  AppendNodeHook(node);
  branches[branch_count++] = node;
  tail = &node->if_true;
}

// FUNCTION: LEGOBATMAN 0x0069e860
void GraphBuilder::PushNode2(OpNode *condition) {
  FlushText();
  ShaderParserBranchNode *node = new (arena) ShaderParserBranchNode(condition);
  AppendNodeHook(node);
  branches[branch_count++] = node;
  scopes[depth2++] = node;
  tail = &node->if_true;
}

struct VirtualStackAllocator;
char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);
// FUNCTION: LEGOBATMAN 0x0069e740
void GraphBuilder::PushStr(const char *name, const char *value) {
  FlushText();
  char *arena_name = ShaderCloneArenaString(name, arena);
  char *arena_value =
      value != NULL ? ShaderCloneArenaString(value, arena) : NULL;
  AppendNodeHook(new (arena) ShaderParserMacroNode(arena_name, arena_value));
}

// FUNCTION: LEGOBATMAN 0x0069eb40
void GraphBuilder::PushBig(u32 flags, u32 type, u32 array_count,
                           const char *name, u32 semantic,
                           const char *custom_semantic, u32 vertex_register,
                           u32 pixel_register) {
  FlushText();
  char *arena_name = ShaderCloneArenaString(name, arena);
  char *arena_semantic = custom_semantic != NULL
                             ? ShaderCloneArenaString(custom_semantic, arena)
                             : NULL;
  AppendNodeHook(new (arena) ShaderParserDeclaration(
      flags, type, array_count, arena_name, semantic, arena_semantic,
      vertex_register, pixel_register));
}

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x0069ef60
ShaderIterPostInc ShaderIterPostInc::PostInc(int) {
  ShaderIterPostInc tmp = *this;
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  ++ptr;
  return tmp;
}

// FUNCTION: LEGOBATMAN 0x0069efa0
template void
std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Tidy(
    bool, unsigned int);

// FUNCTION: LEGOBATMAN 0x0069eff0
template std::_Vector_iterator<ShaderParserInclude *,
                               std::allocator<ShaderParserInclude *>>::
    _Vector_iterator(ShaderParserInclude **, const std::_Container_base *);

struct ShaderIterAdd2 {
  struct View {
    char pad0[4];
    void **begin;
    void **end;
  } *container;
  void **ptr;
  ShaderIterAdd2 &Add(i32 n);
};

// FUNCTION: LEGOBATMAN 0x0069e560
ShaderIterAdd2 &ShaderIterAdd2::Add(i32 n) {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  void **p = ptr + n;
  if (p > container->end || p < container->begin) {
    _invalid_parameter_noinfo();
  }
  ptr += n;
  return *this;
}

#endif

#ifdef _MSC_VER // copies of its library's inline functions

// std::allocator<char>::allocate.
struct CharAllocView {
  char *Allocate(u32 count);
};

// FUNCTION: LEGOBATMAN 0x0069e5a0
char *CharAllocView::Allocate(u32 count) {
  return std::_Allocate<char>(count, (char *)0);
}

// FUNCTION: LEGOBATMAN 0x0069e5c0
template char *std::_Traits_helper::copy_s<std::char_traits<char>>(
    char *, size_t, const char *, size_t, std::_Secure_char_traits_tag);

// FUNCTION: LEGOBATMAN 0x0069e5f0
template char *std::_Traits_helper::move_s<std::char_traits<char>>(
    char *, size_t, const char *, size_t, std::_Secure_char_traits_tag);

#endif

extern "C" int __cdecl memmove_s(void *, size_t, const void *, size_t);
// SYNTHETIC: LEGOBATMAN 0x0069f030 std::basic_string::erase

// FUNCTION: LEGOBATMAN 0x0069f0c0
void __stdcall Unk_0069f0c0(i32 a, i32 b) {}

typedef std::vector<ShaderParserInclude *>::iterator ShaderIncludeIt;

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x0069f0d0
template ShaderIncludeIt
std::_Vector_iterator<ShaderParserInclude *,
                      std::allocator<ShaderParserInclude *>>::operator+(int)
    const;

// FUNCTION: LEGOBATMAN 0x0069f110
template void std::basic_string<char, std::char_traits<char>,
                                std::allocator<char>>::_Copy(size_t, size_t);

#endif

struct Unk_0069f260Elem;

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x0069f260
template Unk_0069f260Elem **
stdext::unchecked_copy<Unk_0069f260Elem **, Unk_0069f260Elem **>(
    Unk_0069f260Elem **, Unk_0069f260Elem **, Unk_0069f260Elem **);

// FUNCTION: LEGOBATMAN 0x0069f2a0
template void std::fill<ShaderParserInclude **, ShaderParserInclude *>(
    ShaderParserInclude **, ShaderParserInclude **,
    ShaderParserInclude *const &);

#endif

extern "C" int __cdecl memmove_s(void *, size_t, const void *, size_t);

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x0069f2c0
template ShaderParserInclude **stdext::_Unchecked_move_backward<
    ShaderParserInclude **, ShaderParserInclude **>(ShaderParserInclude **,
                                                    ShaderParserInclude **,
                                                    ShaderParserInclude **);

// name is a pairing hint (saga-pc-guess): verify
// SYNTHETIC: LEGOBATMAN 0x0069fe30 std::basic_string::~basic_string

#endif

struct ShaderVecIter {
  void *container;
  void *ptr;
};

struct ShaderVecBegin {
  char pad0[4];
  void *first;
  void *last;
  ShaderVecIter Begin();
};

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x0069fe60
ShaderVecIter ShaderVecBegin::Begin() {
  ShaderVecIter it;
  void *p = first;
  it.container = 0;
  if (p > last) {
    _invalid_parameter_noinfo();
  }
  it.container = this;
  it.ptr = p;
  return it;
}

#endif

struct ShaderVecEnd {
  char pad0[4];
  void *first;
  void *last;
  ShaderVecIter End();
};

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x0069fe90
ShaderVecIter ShaderVecEnd::End() {
  ShaderVecIter it;
  void *p = last;
  it.container = 0;
  if (first > p) {
    _invalid_parameter_noinfo();
  }
  it.container = this;
  it.ptr = p;
  return it;
}

#endif

struct ShaderVecFree {
  int pad0;
  void *first;
  void *last;
  void *end;
  void Clear();
};

struct ShaderVecErase {
  char pad0[8];
  int *end;
  ShaderVecIter erase(ShaderVecIter first, ShaderVecIter last);
};

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x0069fec0
ShaderVecIter ShaderVecErase::erase(ShaderVecIter first, ShaderVecIter last) {
  if (first.container == 0 || first.container != last.container) {
    _invalid_parameter_noinfo();
  }
  int *f = (int *)first.ptr;
  int *l = (int *)last.ptr;
  if (f != l) {
    int count = end - l;
    int *e = f + count;
    if (count > 0) {
      memmove_s(f, count * 4, l, count * 4);
    }
    end = e;
  }
  ShaderVecIter it;
  it.container = first.container;
  it.ptr = f;
  return it;
}

#endif

// FUNCTION: LEGOBATMAN 0x0069ff20
void ShaderVecFree::Clear() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x0069ff50
template bool
std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Grow(
    unsigned int, bool);

#endif

// FUNCTION: LEGOBATMAN 0x006a0010
void Unk_006a0010(u32 *first, u32 count, const u32 *value) {
  u32 n = count;
  u32 *ptr = first;
  for (; n > 0; --n, ++ptr) {
    *ptr = *value;
  }
}

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x006a0040
template ShaderParserInclude **
stdext::checked_uninitialized_copy<ShaderParserInclude **,
                                   ShaderParserInclude **,
                                   std::allocator<ShaderParserInclude *>>(
    ShaderParserInclude **, ShaderParserInclude **, ShaderParserInclude **,
    std::allocator<ShaderParserInclude *> &);

// SYNTHETIC: LEGOBATMAN 0x006a0070 std::length_error::~length_error

#endif

struct Unk_006a00b0_s {
  u32 proxy;
  union {
    char buf[16];
    char *ptr;
  } u;
  u32 size;
  u32 cap; // 0x18
  char *Myptr();
};

// FUNCTION: LEGOBATMAN 0x006a00b0
char *Unk_006a00b0_s::Myptr() { return cap >= 16 ? u.ptr : u.buf; }

// SYNTHETIC: LEGOBATMAN 0x006a00c0 std::logic_error::what

// SYNTHETIC: LEGOBATMAN 0x006a00d0 std::logic_error::`scalar deleting destructor'

extern "C" void ShaderLexicalClassesInit(void);

void operator delete[](void *p) throw();

struct ShaderLexicalReader {
  bool Next(StringBuffer *input, i32 *cursor, ShaderLexicalSlice *slice);
  i32 IsSpecialToken(const char *token);
};

// FUNCTION: LEGOBATMAN 0x0069e130
ShaderParserInclude::~ShaderParserInclude() {
  if (name != 0) {
    delete[] name;
    name = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0069e3a0
ShaderParserInclude *ShaderParserInclude::Destroy(u32 flags) {
  this->~ShaderParserInclude();
  if (flags & 1) {
    operator delete(this);
  }
  return this;
}

#include <string.h>

struct VirtualStackAllocator;

// FUNCTION: LEGOBATMAN 0x0069e900
void GraphBuilder::BeginElse() {
  FlushText();
  tail = &branches[branch_count - 1]->if_false;
}

// FUNCTION: LEGOBATMAN 0x0069e9c0
void GraphBuilder::EndIf() {
  FlushText();
  while (branches[branch_count - 1] != scopes[depth2 - 1]) {
    --branch_count;
  }
  --branch_count;
  tail = &branches[branch_count]->next;
  --depth2;
}

// FUNCTION: LEGOBATMAN 0x0069ea40
void GraphBuilder::AddFlagNode(u8 flag) {
  FlushText();
  AppendNodeHook(new (arena) ShaderParserToggle(flag));
}

// FUNCTION: LEGOBATMAN 0x0069ec10
void GraphBuilder::AddValueNode(int value) {
  FlushText();
  AppendNodeHook(new (arena) ShaderParserEmit(value));
}

struct CharClassBits {
  u8 b0 : 1;
  u8 b1 : 1;
  u8 rest : 6;
};

inline i32 ShaderLexicalReader::IsSpecialToken(const char *token) {
  return (((CharClassBits *)ShaderLexicalClasses)[(u8)token[0]].rest & 1) !=
             0 ||
         strcmp(token, "defined") == 0;
}

// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069ec80
OpNode *GraphBuilder::ParseExpression(StringBuffer *input, i32 *cursor) {
  OpNode *stack[100];
  i32 count = 0;
  OpNode *current = NULL;
  ShaderLexicalSlice slice(NULL, 0);
  while (((ShaderLexicalReader *)lexical_state)->Next(input, cursor, &slice)) {
    char *token = slice.ArenaCopy(arena);
    OpNode *node = new (arena) OpNode(token, NULL, NULL);
    if (current == NULL) {
      current = node;
    } else if (strcmp(token, "(") == 0) {
      stack[count++] = current;
      current = current->AppendOperand(node);
    } else if (strcmp(token, ")") == 0) {
      do {
        if (strcmp(current->token, "(") == 0) {
          break;
        }
        if (count == 0) {
          current = NULL;
          break;
        }
        current = stack[--count];
      } while (current != NULL);
      current->token[0] = '\x80';
    } else if (((ShaderLexicalReader *)lexical_state)->IsSpecialToken(token)) {
      if (strcmp(current->token, "(") == 0) {
        stack[count++] = current;
      } else if (((ShaderLexicalReader *)lexical_state)
                     ->IsSpecialToken(current->token) &&
                 ShaderConditionPrecedence(token) >
                     ShaderConditionPrecedence(current->token)) {
        stack[count++] = current;
        current = current->AppendOperand(node);
      } else {
        bool attached = false;
        while (count != 0) {
          OpNode *parent = stack[count - 1];
          if (strcmp(parent->token, "(") == 0) {
            node->left = current;
            parent->left = node;
            current = node;
            attached = true;
            break;
          }
          if (ShaderConditionPrecedence(token) >
              ShaderConditionPrecedence(parent->token)) {
            node->left = current;
            parent->right = node;
            current = node;
            attached = true;
            break;
          }
          current = stack[--count];
        }
        if (!attached) {
          node->left = current;
          current = node;
        }
      }
    } else if (strcmp(current->token, "(") == 0 ||
               ((ShaderLexicalReader *)lexical_state)
                   ->IsSpecialToken(current->token)) {
      stack[count++] = current;
      current = current->AppendOperand(node);
    }
  }
  return stack[0];
}

char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);

// FUNCTION: LEGOBATMAN 0x0069e7e0
void GraphBuilder::AddTextNode(const char *text) {
  FlushText();
  char *name = ShaderCloneArenaString(text, arena);
  AppendNodeHook(new (arena) ShaderParserUndefNode(name));
}

// FUNCTION: LEGOBATMAN 0x0069eab0
void GraphBuilder::AddCmdNode(int flags, int alias_depth, const char *text) {
  FlushText();
  char *name = ShaderCloneArenaString(text, arena);
  AppendNodeHook(new (arena) ShaderParserReference(flags, alias_depth, name));
}

extern "C" u32 ShaderDeclarationFlags(u8 shared, u8 vertex, u8 pixel);

static inline bool ShaderFlagsUniform(u32 flags) { return (flags & 0x20) != 0; }

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x0069f2f0
template void
std::_Fill_n<Unk_0069f260Elem **, unsigned int, Unk_0069f260Elem *>(
    Unk_0069f260Elem **, unsigned int, Unk_0069f260Elem *const &,
    std::random_access_iterator_tag, std::_Range_checked_iterator_tag);

// FUNCTION: LEGOBATMAN 0x0069f320
template Unk_0069f260Elem **
std::_Uninitialized_move<Unk_0069f260Elem **, Unk_0069f260Elem **,
                         std::allocator<Unk_0069f260Elem *>>(
    Unk_0069f260Elem **, Unk_0069f260Elem **, Unk_0069f260Elem **,
    std::allocator<Unk_0069f260Elem *> &);

#endif

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069f350
void GraphBuilder::processPragma(StringBuffer *input, i32 *cursor) {
  char temporary[200];
  VirtualStackAllocator memory(temporary, sizeof(temporary));
  i32 count = -1;
  i32 vertex = -1;
  i32 depth = 0;
  char *name = NULL;
  char *custom = NULL;
  i32 pixel = -1;
  i32 semantic = 1;
  u32 flags = 1;
  i32 state = 0;
  i32 type = 0;
  u8 shared = 0;
  ShaderLexicalSlice token(NULL, 0);
  while (state != 26 &&
         ((ShaderLexicalReader *)lexical_state)->Next(input, cursor, &token)) {
    switch (state) {
    case 0:
      if (token.Equals("nu2_use")) {
        state = 2;
      } else if (token.Equals("nu2_declare")) {
        state = 7;
      } else if (token.Equals("nu2_anchorPoint")) {
        state = 22;
      } else if (token.Equals("nu2_showDefine")) {
        state = 1;
      } else {
        token.Equals("nu2_debug");
        state = 26;
      }
      break;
    case 1: {
      u8 show;
      if (token.Equals("true")) {
        show = 1;
      } else if (token.Equals("false")) {
        show = 0;
      }
      AddFlagNode(show);
      state = 26;
      break;
    }
    case 2:
      if (token.Equals("(")) {
        state = 3;
      } else {
        state = 26;
      }
      break;
    case 3:
      if (token.Equals("vs_local")) {
        flags = 0x2002;
      } else if (token.Equals("fs_local")) {
        flags = 0x1004;
      } else if (token.Equals("varying")) {
        flags = 0x3008;
      } else if (token.Equals("attribute")) {
        flags = 0x2010;
      } else if (token.Equals("uniform")) {
        flags = 0x3020;
      } else {
        state = 26;
        break;
      }
      state = 4;
      break;
    case 4:
      token.Equals(",");
      state = 5;
      break;
    case 5:
      if (token.Equals("*")) {
        ++depth;
      } else {
        name = token.ArenaCopy(&memory);
        state = 6;
      }
      break;
    case 6:
      if (token.Equals(")")) {
        AddCmdNode(flags, depth, name);
      }
      state = 26;
      break;
    case 7:
      token.Equals("(");
      state = 8;
      break;
    case 8:
      if (token.Equals("vs_local")) {
        flags = 0x2002;
        state = 12;
      } else if (token.Equals("fs_local")) {
        flags = 0x1004;
        state = 12;
      } else if (token.Equals("varying")) {
        flags = 0x3008;
        state = 12;
      } else if (token.Equals("attribute")) {
        flags = 0x2010;
        state = 12;
      } else if (token.Equals("uniform")) {
        flags = 0x3020;
        state = 10;
      } else if (token.Equals("shared")) {
        state = 9;
        shared = 1;
      } else {
        state = 26;
      }
      break;
    case 9:
      if (token.Equals("uniform")) {
        flags = 0x3020;
        state = 10;
      } else {
        state = 26;
      }
      break;
    case 10:
      if (token.Equals(",")) {
        flags = 0x3020 | (shared ? 0x4000 : 0);
        state = 13;
      } else {
        if (token.StartsWith("vreg")) {
          vertex = token.AsInteger(4);
        } else if (token.StartsWith("freg")) {
          pixel = token.AsInteger(4);
        }
        state = 11;
      }
      break;
    case 11:
      if (token.Equals(",")) {
        state = 13;
        flags = ShaderDeclarationFlags(shared, vertex >= 0, pixel >= 0);
      } else {
        if (token.StartsWith("vreg")) {
          vertex = token.AsInteger(4);
        } else if (token.StartsWith("freg")) {
          pixel = token.AsInteger(4);
        }
        state = 12;
      }
      break;
    case 12: {
      token.Equals(",");
      if (ShaderFlagsUniform(flags)) {
        flags = ShaderDeclarationFlags(shared, vertex >= 0, pixel >= 0);
      }
      state = 13;
      break;
    }
    case 13:
      if (token.Equals("1")) {
        type = 1;
      } else if (token.Equals("2")) {
        type = 3;
      } else if (token.Equals("3")) {
        type = 4;
      } else if (token.Equals("4")) {
        type = 5;
      } else if (token.Equals("float")) {
        type = 1;
      } else if (token.Equals("float1")) {
        type = 2;
      } else if (token.Equals("float2")) {
        type = 3;
      } else if (token.Equals("float3")) {
        type = 4;
      } else if (token.Equals("float4")) {
        type = 5;
      } else if (token.Equals("float3x3")) {
        type = 6;
      } else if (token.Equals("float4x4")) {
        type = 7;
      } else if (token.Equals("half")) {
        type = 8;
      } else if (token.Equals("half1")) {
        type = 9;
      } else if (token.Equals("half2")) {
        type = 10;
      } else if (token.Equals("half3")) {
        type = 11;
      } else if (token.Equals("half4")) {
        type = 12;
      } else if (token.Equals("half3x3")) {
        type = 13;
      } else if (token.Equals("half4x4")) {
        type = 14;
      } else if (token.Equals("bool")) {
        type = 15;
      } else if (token.Equals("hook")) {
        type = 21;
      } else if (token.Equals("int")) {
        type = 16;
      } else if (token.Equals("sampler")) {
        type = 18;
      } else if (token.Equals("sampler1D")) {
        type = 17;
      } else if (token.Equals("sampler2D")) {
        type = 18;
      } else if (token.Equals("sampler3D")) {
        type = 19;
      } else if (token.Equals("samplerCUBE")) {
        type = 20;
      }
      state = type != 0 ? 14 : 26;
      break;
    case 14:
      if (token.Equals("[")) {
        state = 15;
      } else if (token.Equals(",")) {
        state = 18;
      } else {
        state = 26;
      }
      break;
    case 15:
      if (token.Equals("]")) {
        count = -2;
        state = 17;
      } else {
        count = token.AsInteger(0);
        state = 16;
      }
      break;
    case 16:
      if (token.Equals("]")) {
        state = 17;
      } else {
        state = 26;
      }
      break;
    case 17:
      if (token.Equals(",")) {
        state = 18;
      } else {
        state = 26;
      }
      break;
    case 18:
      name = token.ArenaCopy(&memory);
      state = 19;
      break;
    case 19:
      token.Equals(",");
      state = 20;
      break;
    case 20:
      semantic =
          GraphBuilder::convertToSemantic(*(Tokenizer::Token const *)&token);
      if (semantic == 0) {
        custom = token.ArenaCopy(&memory);
      }
      state = 21;
      break;
    case 21:
      if (token.Equals(")")) {
        ((GraphBuilder *)this)
            ->PushBig(flags, type, count, name, semantic, custom, vertex,
                      pixel);
      }
      state = 26;
      break;
    case 22:
      token.Equals("(");
      state = 23;
      break;
    case 23:
      if (token.Equals("uniform")) {
        flags = 0x3020;
      } else if (token.Equals("attribute")) {
        flags = 0x2010;
      } else if (token.Equals("varying")) {
        flags = 0x3008;
      } else if (token.Equals("vs_local")) {
        flags = 0x2002;
      } else if (token.Equals("fs_local")) {
        flags = 0x1004;
      } else {
        state = 26;
        break;
      }
      state = 24;
      break;
    case 24:
      if (token.Equals(")")) {
        AddValueNode(flags);
      }
      state = 26;
      break;
    default:
      break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0069e2e0
void GraphBuilder::FlushText() {
  int count = alloc124.len;
  if (count > 0) {
    char *bytes = (char *)arena->cursor;
    arena->cursor += count;
    memcpy(bytes, alloc124.data, count);
    AppendNodeHook(new (arena) ShaderParserTextNode(bytes, count));
    alloc124.len = 0;
  }
}

static bool ShaderLineIsDirective(StringBuffer *line, i32 *position) {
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
// FUNCTION: LEGOBATMAN 0x0069e160
void GraphBuilder::LoadSourceLines(StringBuffer *input, i32 offset) {
  char line_memory[0x220];
  VirtualStackAllocator memory(line_memory, sizeof(line_memory));
  StringBuffer line(memory, 0x200);
  while (ReadLine(input, &offset, &line)) {
    i32 cursor = 0;
    if (ShaderLineIsDirective(&line, &cursor)) {
      ++cursor;
      processDirective(&line, &cursor);
    } else if (emit_text != 0) {
      AppendTextLine(line);
    }
    line.len = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0069e6d0
PreNode *GraphBuilder::Parse(StringBuffer *input, i32 offset, u8 emit,
                             VirtualStackAllocator *memory) {
  arena = memory;
  emit_text = emit;
  head = NULL;
  tail = NULL;
  branch_count = 0;
  depth2 = 0;
  LoadSourceLines(input, offset);
  FlushText();
  PreNode *result = head;
  arena = NULL;
  emit_text = 0;
  return result;
}

struct ShaderVecFree2 {
  int pad0;
  void *first;
  void *last;
  void *end;
  void Clear();
};

// FUNCTION: LEGOBATMAN 0x006a0120
void ShaderVecFree2::Clear() {
  if (first) {
    operator delete(first);
  }
  first = 0;
  last = 0;
  end = 0;
}

struct ShaderVecClear : ShaderVecErase {
  void clear();
};

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x006a0150
void ShaderVecClear::clear() {
  int *b = (int *)*(void **)((char *)this + 8);
  if (*(void **)((char *)this + 4) > (void *)b) {
    _invalid_parameter_noinfo();
  }
  int *f = *(int **)((char *)this + 4);
  if ((void *)f > *(void **)((char *)this + 8)) {
    _invalid_parameter_noinfo();
  }
  ShaderVecIter a, z;
  a.container = this;
  a.ptr = f;
  z.container = this;
  z.ptr = b;
  erase(a, z);
}

#endif

extern "C" int memcpy_s(void *, size_t, const void *, size_t);

// SYNTHETIC: LEGOBATMAN 0x006a0190 std::basic_string::assign(const std::basic_string &, unsigned int, unsigned int)

// SYNTHETIC: LEGOBATMAN 0x006a0270 std::basic_string::assign(const char *, unsigned int)

// FUNCTION: LEGOBATMAN 0x006a0340
void Unk_006a0340(u32 *first, u32 count, const u32 *value) {
  u32 n = count;
  u32 *ptr = first;
  for (; n > 0; --n, ++ptr) {
    *ptr = *value;
  }
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x006a03a0
void GraphBuilder::ClearIncludes() {
  for (std::vector<ShaderParserInclude *>::iterator i = includes.begin();
       i < includes.end(); ++i) {
    delete *i;
  }
  includes.clear();
}

// SYNTHETIC: LEGOBATMAN 0x006a0470 std::basic_string::basic_string(const std::basic_string &)

// SYNTHETIC: LEGOBATMAN 0x006a04a0 std::vector::_Ufill

// SYNTHETIC: LEGOBATMAN 0x006a04d0 std::basic_string::assign(const char *)

// SYNTHETIC: LEGOBATMAN 0x006a0370 std::vector::_Umove

#include <stdlib.h>

#ifdef _MSC_VER // copies of its library's inline functions

extern "C" void __cdecl _invalid_parameter_noinfo(void);

#endif

// std::_Vector_const_iterator<ShaderParserInclude *> (checked iterator).
struct ShaderParserIncludeConstIterator {
  void *container;           // 0x0
  ShaderParserInclude **ptr; // 0x4

  bool operator<(const ShaderParserIncludeConstIterator &other) const;
};

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x0069dbc0
bool ShaderParserIncludeConstIterator::operator<(
    const ShaderParserIncludeConstIterator &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr < other.ptr;
}

// SYNTHETIC: LEGOBATMAN 0x0069dbf0 std::basic_string<char, std::char_traits<char>>::_Myptr(void)

// FUNCTION: LEGOBATMAN 0x0069dc00
template unsigned int std::vector<ShaderParserInclude *>::capacity() const;

// FUNCTION: LEGOBATMAN 0x0069dc20
template unsigned int std::vector<ShaderParserInclude *>::size() const;

#endif

struct ShaderParserIncludeVecView {
  char pad0[8];
  ShaderParserInclude **end;
};

struct ShaderParserIncludeIterInc {
  ShaderParserIncludeVecView *container;
  ShaderParserInclude **ptr;
  ShaderParserIncludeIterInc &Inc();
};

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x0069dce0
ShaderParserIncludeIterInc &ShaderParserIncludeIterInc::Inc() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  ++ptr;
  return *this;
}

#endif

struct Unk_0069dd10_s {
  i32 value; // 0x0
  Unk_0069dd10_s();
};

// FUNCTION: LEGOBATMAN 0x0069dd10
Unk_0069dd10_s::Unk_0069dd10_s() { value = 0; }

struct ExceptionBase0 {
  char pad0[8];
  virtual ~ExceptionBase0();
};

// SYNTHETIC: LEGOBATMAN 0x006a0500 std::logic_error::logic_error(const std::basic_string &)

// SYNTHETIC: LEGOBATMAN 0x006a0570 std::length_error::length_error(const std::basic_string &)

// SYNTHETIC: LEGOBATMAN 0x006a0590 std::logic_error::~logic_error
// SYNTHETIC: LEGOBATMAN 0x006a05d0 std::length_error::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x006a0620
GraphBuilder::~GraphBuilder() { ClearIncludes(); }

// SYNTHETIC: LEGOBATMAN 0x006a06a0 std::basic_string::basic_string(const char *)

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x006a06e0
template void std::vector<ShaderParserInclude *>::_Xlen();

// SYNTHETIC: LEGOBATMAN 0x006a0760 std::logic_error::logic_error(const std::logic_error &)

// SYNTHETIC: LEGOBATMAN 0x006a07e0 std::length_error::length_error(const std::length_error &)

// FUNCTION: LEGOBATMAN 0x006a0800
template bool std::vector<ShaderParserInclude *>::_Buy(unsigned int);

// FUNCTION: LEGOBATMAN 0x006a0850
template void std::vector<ShaderParserInclude *>::_Insert_n(
    std::vector<ShaderParserInclude *>::iterator, size_t,
    ShaderParserInclude *const &);

#endif

struct Unk_006a0a10_s {
  u8 unk_00[0x4];
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  i32 field_0c; // 0xc
  Unk_006a0a10_s();
};

// FUNCTION: LEGOBATMAN 0x006a0a10
Unk_006a0a10_s::Unk_006a0a10_s() {
  field_04 = 0;
  field_08 = 0;
  field_0c = 0;
}

// SYNTHETIC: LEGOBATMAN 0x006a0a20 std::vector::insert

// FUNCTION: LEGOBATMAN 0x006a0ab0
GraphBuilder::GraphBuilder()
    : alloc124((ShaderLexicalClassesInit(), 0x1000), true) {
  include_directories[0] = 0;
  head = 0;
  tail = 0;
  emit_text = 0;
  arena = 0;
  memset(branches, 0, 0x190);
  branch_count = 0;
  memset(scopes, 0, 0x190);
  depth2 = 0;
}

#ifdef _MSC_VER // copies of its library's inline functions

// FUNCTION: LEGOBATMAN 0x006a0b70
template void
std::vector<ShaderParserInclude *>::push_back(ShaderParserInclude *const &);

#endif

// The original sees this body here: `cursor`'s slot is free after the calls.
// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x006a0be0
StringBuffer *GraphBuilder::LoadInclude(const char *name) {
  for (std::vector<ShaderParserInclude *>::iterator i = includes.begin();
       i < includes.end(); i++) {
    ShaderParserInclude *include = *i;
    if (strcmp(include->name, name) == 0) {
      return &include->text;
    }
  }
  char directory[256];
  char path[256];
  iptr file = 0;
  i32 cursor = 0;
  while (NextIncludeDirectory(include_directories, &cursor, directory) &&
         file == 0) {
    sprintf(path, "%s\\%s", directory, name);
    file = NuFileOpen(path, 0);
  }
  i32 size = (i32)NuFileOpenSize(file);
  if (size <= 0) {
    return NULL;
  }
  ShaderParserInclude *include = new ShaderParserInclude(_strdup(name), size);
  StringBuffer *buffer = &include->text;
  if (buffer->cap < size) {
    buffer->Resize(size);
  }
  buffer->len = size;
  includes.push_back(include);
  NuFileRead(file, buffer->data, include->text.len);
  NuFileClose(file);
  return buffer;
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x006a0de0
void GraphBuilder::processDirective(StringBuffer *input, i32 *cursor) {
  __declspec(align(8)) char temporary[200];
  VirtualStackAllocator memory(temporary, sizeof(temporary));
  char *name = NULL;
  ShaderLexicalSlice token(NULL, 0);
  i32 state = 0;
  while (state != 5 &&
         ((ShaderLexicalReader *)lexical_state)->Next(input, cursor, &token)) {
    switch (state) {
    case 0:
      if (token.Equals("define")) {
        state = 1;
      } else if (token.Equals("ifdef")) {
        // Not handled; the following tokens are still scanned.
      } else if (token.Equals("ifndef")) {
        // Not handled; the following tokens are still scanned.
      } else if (token.Equals("undef")) {
        state = 3;
      } else if (token.Equals("include")) {
        state = 4;
      } else if (token.Equals("pragma")) {
        processPragma(input, cursor);
        state = 5;
      } else if (token.Equals("if")) {
        ((GraphBuilder *)this)->PushNode2(ParseExpression(input, cursor));
        state = 5;
      } else if (token.Equals("else")) {
        BeginElse();
        state = 5;
      } else if (token.Equals("elif")) {
        ((GraphBuilder *)this)->PushNode(ParseExpression(input, cursor));
        state = 5;
      } else if (token.Equals("endif")) {
        EndIf();
        state = 5;
      } else {
        state = 5;
      }
      break;
    case 1:
      name = token.ArenaCopy(&memory);
      state = 2;
      break;
    case 2:
      ((GraphBuilder *)this)->PushStr(name, token.ArenaCopy(&memory));
      state = 5;
      break;
    case 3:
      AddTextNode(token.ArenaCopy(&memory));
      state = 5;
      break;
    case 4: {
      char *path = token.HeapCopy();
      StringBuffer *included = LoadInclude(path + 1);
      if (included != NULL) {
        LoadSourceLines(included, 0);
      }
      delete path;
      state = 5;
      break;
    }
    }
  }
  if (state == 2) {
    ((GraphBuilder *)this)->PushStr(name, NULL);
  }
}

// FUNCTION: LEGOBATMAN 0x006a10a0
void Unk_006a10a0(...) {}

// FUNCTION: LEGOBATMAN 0x006a10b0
void Unk_006a10b0(...) {}

// FUNCTION: LEGOBATMAN 0x006a10c0
void Unk_006a10c0(void) {}
