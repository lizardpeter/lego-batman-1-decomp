// batman/, file unknown: DynamicMaterialManager and HiresTextureManager
// (Mac: StringToHash, IsDynamicMaterial, GetMaterial_Internal, IsLoaded,
// GetTexture_Internal, DumpLevel), 0x67a810..0x67abc8.

#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "displaymaterials.h"
#include "worldinfo_unk.h"
#include <new>

#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nu3d/nu3d_pc_includes_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0067a7f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x00ad2af8
DynamicMaterialManager DynamicMaterialManager::m_oSingleton;
// GLOBAL: LEGOBATMAN 0x00ad2d78
HiresTextureManager HiresTextureManager::m_oSingleton;

// FUNCTION: LEGOBATMAN 0x0067a810
u32 DynamicMaterialManager::StringToHash(char const *str) {
  u32 hash = 0x811c9dc5;
  while (*str != 0) {
    hash = (hash ^ *str) * 0x199933;
    str++;
  }
  return hash;
}

// FUNCTION: LEGOBATMAN 0x0067a840
i32 DynamicMaterialManager::IsDynamicMaterial(numtl_s *mtl) {
  if (mtl != 0) {
    for (i32 i = 0; i < 0x20; i++) {
      if (m_oSingleton.mtls[i] == mtl)
        return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0067a870
numtl_s *DynamicMaterialManager::GetMaterial_Internal(char const *a,
                                                      char const *b,
                                                      i32 plane) {
  u32 hash_b = 1;
  u32 hash_a = 1;
  if (a != 0 && b != 0) {
    hash_b = StringToHash(b);
    hash_a = StringToHash(a);
  }
  i32 free_slot = 0x20;
  for (i32 i = 0; i < 0x20; i++) {
    numtl_s *m = mtls[i];
    if (m == 0) {
      if (free_slot == 0x20)
        free_slot = i;
    } else if (m->sort_layer == plane) {
      for (i32 j = 0; j < 2; j++) {
        if (hashes_b[i * 2 + j] == hash_b && hashes_a[i * 2 + j] == hash_a)
          return mtls[i];
      }
      if (hashes_b[i * 2] != 1 && hash_b != 1 && hashes_b[i * 2] != hash_b &&
          hashes_b[i * 2 + 1] <= 0) {
        hashes_b[i * 2 + 1] = hash_b;
        hashes_a[i * 2 + 1] = hash_a;
        return mtls[i];
      }
    }
  }
  if (free_slot >= 0x20)
    return 0;
  numtl_s *m = NuMtlCreateEx3D(1, plane);
  mtls[free_slot] = m;
  mtls[free_slot]->diffuse_r = 0.0f;
  mtls[free_slot]->diffuse_g = 0.0f;
  mtls[free_slot]->diffuse_b = 0.0f;
  mtls[free_slot]->attribs.word &= 0xffff3fff;
  mtls[free_slot]->attribs.word =
      (mtls[free_slot]->attribs.word & 0xfffffff1) | 1;
  mtls[free_slot]->attribs.word =
      (mtls[free_slot]->attribs.word & 0xffffffef) | 0x20;
  mtls[free_slot]->tex_id = 0;
  NuMtlUpdate(mtls[free_slot]);
  hashes_b[free_slot * 2] = hash_b;
  hashes_a[free_slot * 2] = hash_a;
  return mtls[free_slot];
}

// FUNCTION: LEGOBATMAN 0x0067aa00
void NuSevereWarning(...) {}

// FUNCTION: LEGOBATMAN 0x0067aa40
i32 HiresTextureManager::IsLoaded(char *name, WORLDINFO_s *world) {
  for (i32 i = 0; i < 0x10; i++) {
    HiresTexture *tex = textures[i];
    if (tex != 0 && tex->world == world && tex->tid > 0 &&
        NuStrICmp(tex->name, name) == 0)
      return tex->tid;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0067aaa0
void HiresTextureManager::DumpLevel(WORLDINFO_s *world) {
  for (i32 i = 0; i < 0x10; i++) {
    HiresTexture *tex = m_oSingleton.textures[i];
    if (tex != 0 && tex->world == world) {
      if (tex->tid != 0)
        NuTexDestroy(tex->tid);
      m_oSingleton.textures[i] = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0067aae0
i32 HiresTextureManager::GetTexture_Internal(char *name, WORLDINFO_s *world) {
  if (name == 0 || NuStrLen(name) == 0)
    return 0;
  i32 tid = IsLoaded(name, world);
  if (tid != 0)
    return tid;
  variptr_u *buf = &world->buf104;
  void *saved = buf->void_ptr;
  HiresTexture *tex;
  i32 slot = -1;
  for (i32 i = 0; i < 0x10; i++) {
    tex = textures[i];
    if (tex == 0) {
      slot = i;
      break;
    }
  }
  if (tex == 0) {
    buf->addr = (buf->addr + 0xf) & ~0xf;
    tex = new (buf->void_ptr) HiresTexture;
    textures[slot] = tex;
    buf->addr += sizeof(HiresTexture);
    tex->world = 0;
    tex->tid = 0;
    tex->name = "";
    tid = NuTexRead(name, buf, world->bufEnd108);
    tex->tid = tid;
    if (tid != 0) {
      tex->name = name;
      tex->world = world;
    } else {
      buf->void_ptr = saved;
      textures[slot] = 0;
    }
    return tid;
  }
  NuSevereWarning(name);
  return 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0067a810(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}
