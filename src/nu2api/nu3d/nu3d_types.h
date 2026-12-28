#pragma once

#include "../nucore/common.h"
#include "../numath/numtx.h"
#include "../numath/nuvec.h"
#include "nu3d_includes_vars.h"
#include "nu3d_pc_includes_vars.h"

struct ANI3_JOINT;
struct InstSurfSlot;
struct OpNode;
struct ShaderMacroDefinition;
struct VirtualStackAllocator;
struct nulight_s;
struct numtl_s;
typedef i32 NUANG;

typedef struct ANI3_BUFFER { // size 0x10
  i32 joint_count;           // 0x0
  i16 max_joints;            // 0x4
  u8 use_quaternions;        // 0x6
  u8 pad_7[0x8 - 0x7];
  union {
    ANI3_JOINT *joints;    // 0x8
    f32 *animation_values; // 0x8
    void *joints_8;        // 0x8
  };
  u8 *joint_flags; // 0xc
} ANI3_BUFFER;

typedef struct ANI3_SCALEMIN { // size 0x8
  f32 scale;                   // 0x0
  f32 minimum;                 // 0x4
} ANI3_SCALEMIN;

typedef struct BURN_PARAMETERS { // size 0x54
  i32 enabled;                   // 0x0
  union {
    f32 start_angle; // 0x4
    i32 w1;          // 0x4
  };
  union {
    f32 min_intensity; // 0x8
    i32 w2;            // 0x8
  };
  union {
    f32 end_angle; // 0xc
    i32 w3;        // 0xc
  };
  union {
    f32 max_intensity; // 0x10
    i32 w4;            // 0x10
  };
  f32 intensity;      // 0x14
  i32 intensity_mode; // 0x18
  union {
    f32 dispersion; // 0x1c
    i32 w7;         // 0x1c
  };
  union {
    f32 fragment_glow; // 0x20
    i32 w8;            // 0x20
  };
  union {
    f32 threshold; // 0x24
    i32 w9;        // 0x24
  };
  i32 source_available; // 0x28
  union {
    f32 source_direction_x; // 0x2c
    i32 w11;                // 0x2c
  };
  union {
    f32 source_direction_y; // 0x30
    i32 w12;                // 0x30
  };
  union {
    f32 source_direction_z; // 0x34
    i32 w13;                // 0x34
  };
  union {
    f32 source_inner_radius; // 0x38
    i32 w14;                 // 0x38
  };
  union {
    f32 source_inner_intensity; // 0x3c
    i32 w15;                    // 0x3c
  };
  union {
    f32 source_outer_radius; // 0x40
    i32 w16;                 // 0x40
  };
  union {
    f32 source_outer_intensity; // 0x44
    i32 w17;                    // 0x44
  };
  union {
    f32 source_falloff_power; // 0x48
    i32 w18;                  // 0x48
  };
  union {
    f32 source_fade_start; // 0x4c
    i32 w19;               // 0x4c
  };
  union {
    f32 source_fade_end; // 0x50
    i32 w20;             // 0x50
  };
} BURN_PARAMETERS;

struct InstSurfSlots {
  InstSurfSlot *first;     // 0x0
  InstSurfSlot *items[32]; // 0x4
  i32 count;               // 0x84
  void Reset();
  bool AddLight(InstSurfSlot *slot);
};

typedef struct NUANGVEC { // size 0xc
  NUANG x;                // 0x0
  NUANG y;                // 0x4
  NUANG z;                // 0x8
} NUANGVEC;

typedef struct NUANIM_LEGACY_KEY { // size 0x10
  f32 time;                        // 0x0
  f32 reciprocal_span;             // 0x4
  f32 tangent;                     // 0x8
  f32 value;                       // 0xc
} NUANIM_LEGACY_KEY;

typedef struct NUANIM_LEGACY_CURVE { // size 0x10
  u8 key_mask[4];                    // 0x0
  NUANIM_LEGACY_KEY *keys;           // 0x4
  i32 key_count;                     // 0x8
  u32 flags;                         // 0xc
} NUANIM_LEGACY_CURVE;

typedef struct NUANIM_LEGACY_SET { // size 0x10
  u32 flags;                       // 0x0
  f32 *constants;                  // 0x4
  NUANIM_LEGACY_CURVE **curves;    // 0x8
  i8 curve_count;                  // 0xc
  u8 unknown_0d[3];                // 0xd
} NUANIM_LEGACY_SET;

typedef struct NUANIM_TIME2 { // size 0x18
  union {
    f32 time; // 0x0
    i32 a;    // 0x0
  };
  union {
    f32 time_offset; // 0x4
    i32 b;           // 0x4
  };
  i32 chunk; // 0x8
  union {
    u32 time_mask; // 0xc
    i32 d;         // 0xc
  };
  union {
    u32 time_byte; // 0x10
    i32 e;         // 0x10
  };
  i32 chunk_frame; // 0x14
} NUANIM_TIME2;

typedef struct NUHGOBJ_EVAL_JOINT { // size 0x60
  NUMTX bind_matrix;                // 0x00
  NUVEC pivot;                      // 0x40
  u8 unknown_4c_4f[4];              // 0x4c
  u8 parent_index;                  // 0x50
  u8 flags;                         // 0x51
  u8 unknown_52_5f[14];             // 0x52
} NUHGOBJ_EVAL_JOINT;

typedef struct NUHGOBJ_JOINT_OVERRIDE { // size 0x34
  NUVEC rotation;                       // 0x00
  NUVEC translation;                    // 0x0c
  NUVEC scale;                          // 0x18
  i16 rotation_max[3];                  // 0x24
  i16 rotation_min[3];                  // 0x2a
  u8 joint_index;                       // 0x30
  u8 flags;                             // 0x31
  u8 unknown_32[2];                     // 0x32
} NUHGOBJ_JOINT_OVERRIDE;

typedef struct NUHGOBJ_POI { // size 0x50
  NUMTX matrix;              // 0x00
  u8 unknown_40[4];          // 0x40
  u8 joint_index;            // 0x44
  u8 unknown_45[11];         // 0x45
} NUHGOBJ_POI;

typedef struct NUHGOBJ_TEXTURE_ANIM { // size 0x20
  char *name;                         // 0x00
  u32 unknown_04;                     // 0x04
  i16 *frames;                        // 0x08
  i16 frame_count;                    // 0x0c
  i16 unknown_0e;                     // 0x0e
  struct numtl_s *material;           // 0x10
  u8 unknown_14[12];                  // 0x14
} NUHGOBJ_TEXTURE_ANIM;

struct NuDataPortEntry {
  void *value; // 0x00
  i32 hash;    // 0x04, of the name
  i32 refs;    // 0x08
  NuDataPortEntry();
  ~NuDataPortEntry();
};

struct NuDataPortManager {
  NuDataPortEntry ports[256]; // 0x0
  NuDataPortManager();
  ~NuDataPortManager();
  i32 registerPort(const char *name, void *value);
  i32 FUN_00702340(const char *name);
};

struct NuDynamicLight {
  union {
    unsigned int data[0x12f0 / 4]; // 0x0
    i32 i0;                        // 0x0
    struct {
      u8 pad_0[0x4 - 0x0];
      u8 f4; // 0x4
      u8 b5; // 0x5
      u8 b6; // 0x6
      u8 pad_7[0x10 - 0x7];
      f32 a[4]; // 0x10
      f32 b[4]; // 0x20
      f32 f30;  // 0x30
      f32 f34;  // 0x34
      f32 f38;  // 0x38
      u8 pad_3c[0x40 - 0x3c];
      f32 f40; // 0x40
      u8 pad_44[0x48 - 0x44];
      i32 v48[3]; // 0x48
    };
    struct {
      u8 pad_0_[0x48 - 0x0];
      nuvec_s c48; // 0x48
    };
  };

  NuDynamicLight();
  ~NuDynamicLight();
  static void destroy(NuDynamicLight *light);
  void SetPos(const f32 *v);
  void SetFromSin(f32 s);
};

struct NuInstSurfGeom {
  u8 pad_0x0[0x1];
  static i32 Destroy();
  static i32 DestroyPS();
  static void SetSkinUpdate(i32 value);
  static void SetRenderDetail(i32 value);
  static i32 GetSkinUpdate();
  static i32 GetRenderDetail();
  static void Initialise();
};

struct TexAnmNode712620;
typedef struct PC_TEXTURE_ANIM_LIST { // size 0xc
  union {
    void *first;            // 0x0
    TexAnmNode712620 *head; // 0x0
  };
  struct PC_TEXTURE_ANIM_LIST *next;     // 0x4
  struct PC_TEXTURE_ANIM_LIST *previous; // 0x8
} PC_TEXTURE_ANIM_LIST;

struct ShaderLexicalSlice { // size 0x8
  const char *begin;        // 0x0
  i32 length;               // 0x4

  ShaderLexicalSlice(const char *text, i32 size) : begin(text), length(size) {}

  bool Equals(const char *text);
  bool StartsWith(const char *text);
  char *HeapCopy();
  char *ArenaCopy(VirtualStackAllocator *arena);
  i32 AsInteger(i32 skipped_prefix);
  const char *GetBegin();
  const char *At(i32 offset);
  bool NotEquals(const char *text);
};

struct StringBuffer {
  char *data;     // 0x0
  i32 len;        // 0x4
  iptr cap;       // 0x8
  u8 owns_memory; // 0xc
  void append(const char *s);
  void append(const char *, i32);
  StringBuffer(i32 size, bool owns);
  StringBuffer(VirtualStackAllocator &memory, i32 size);
  ~StringBuffer();
  char *CopyTerminated();
  void Resize(i32 size);
  i32 Find(const char *text, i32 start);
  bool MatchesAt(i32 start, const char *text);
  void OverwriteText(i32 start, const char *text);
  void WriteBytes(i32 offset, const void *source, i32 count);
  void AppendText(const char *);
  StringBuffer &AppendStr(const char *str);
  StringBuffer &operator<<(const char *);
  StringBuffer &operator<<(i32);
  void AppendInt(i32);
  void AppendSlice(const ShaderLexicalSlice &slice);
  StringBuffer &operator<<(const ShaderLexicalSlice &slice);
  void AppendChar(char value);
  char *TerminatedText();
  void SetLength(i32 new_length);
  i32 GetLength() { return len; }
  char *GetData() { return data; }
  void Clear() { len = 0; }
  void append(i32 v);
  StringBuffer &FUN_00697bb0(i32 v);
};

typedef struct vucharidx_s { // size 0x4
  u16 unicode;               // 0x0
  u16 index;                 // 0x2
} VUCHARIDX;

struct OcclusionManager;
struct numtx_s;
typedef float f32;
typedef struct numtx_s NUMTX;
typedef unsigned int u32;
#ifndef IPTR_DEFINED
#define IPTR_DEFINED
// Integers that hold an address: 32 bits in the original.
#ifdef _WIN64
typedef long long iptr;
typedef unsigned long long uptr;
#else
typedef int iptr;
typedef unsigned int uptr;
#endif
#endif
typedef unsigned short u16;

extern NUMTX g_unk009a6fd0;
extern OcclusionManager g_OcclusionManager;
extern PC_TEXTURE_ANIM_LIST *ntal_first;
extern const char g_str00851479[];
extern const char g_str00859b14[];
extern const char g_str0086fb14[];
extern const char g_str0086fb18[];
extern f32 zx;
extern f32 zy;
extern i32 numtl_renderplane;
