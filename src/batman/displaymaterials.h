#pragma once

#include "../nu2api/nucore/common.h"

struct WORLDINFO_s;
struct numtl_s;

class DynamicMaterialManager {
public:
  static DynamicMaterialManager *Unk_00512cc0();
  static void InitializePerm(variptr_u *buf, variptr_u *end);
  static u32 StringToHash(char const *str);
  static i32 IsDynamicMaterial(numtl_s *mtl);
  static numtl_s *GetMaterial(char const *a, char const *b, i32 plane);
  numtl_s *GetMaterial_Internal(char const *a, char const *b, i32 plane);

  static DynamicMaterialManager m_oSingleton;

  numtl_s *mtls[0x20]; // 0x000
  u32 hashes_a[0x40];  // 0x080
  u32 hashes_b[0x40];  // 0x180
};

struct HiresTexture {
  HiresTexture() : tid(0), name(0) {}

  WORLDINFO_s *world; // 0x0
  i32 tid;            // 0x4
  char *name;         // 0x8
};

class HiresTextureManager {
public:
  static HiresTextureManager *FUN_00512f70();
  static void InitializePerm(variptr_u *buf, variptr_u *end);
  static i32 GetTexture(char *name, WORLDINFO_s *world);
  i32 IsLoaded(char *name, WORLDINFO_s *world);
  i32 GetTexture_Internal(char *name, WORLDINFO_s *world);
  static void DumpLevel(WORLDINFO_s *world);

  static HiresTextureManager m_oSingleton;

  HiresTexture *textures[0x10]; // 0x00
};
