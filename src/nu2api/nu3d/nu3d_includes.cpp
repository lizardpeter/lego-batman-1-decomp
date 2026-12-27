// nu2api/nu3d/nu3d_includes.cpp: NuSpecial* handle API, between the
// nuanim_gen.cpp (0x0070b350) and nu3d_includes.cpp (0x00711580) anchors.
// Carries NuSpecialFindDisplay (0x0070eda0, static, only the 0x70ee40 caller
// below reaches it here) and NuSpecialFind (0x0070ee40), moved in from their
// nuanim_gen.cpp model stubs so the same-TU static call matches the original.

#include "nu3d_includes_api.h"

#include "../nu2api_types.h"
#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../nucore/nuthread.h"
#include "../numath/numtx_identity.h"
#include "../numath/nuvec_api.h"
#include "nu3d_types.h"
#include "nuqfnt.h"
#include "nurndrstat.h"
#include "nuspecial.h"
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../nucore/numem_unk_api.h"
#include "../nucore/nupad_gen_api.h"
#include "numainfilter_gen_unk_api.h"
#include "pc/NuMovieGrab_PC_api.h"
#include "unk_006f3b70_api.h"
#include "nu3d_includes_vars.h"

extern int special_debug;

// 0x006fced0 again: static and empty, but called with a pointer argument, so
// VC8 keeps the call and knows it clobbers nothing (matches the original's
// register allocation around the guard below).
static void NuDebugUnk006fced0(...) {}

// FUNCTION: LEGOBATMAN 0x0070eda0
// Merged from nuanim_gen.cpp as a static so the 0x70ee40 caller below makes a
// direct same-TU call (the original is static; the extern decl was removed).
// The guard's empty debug hook is the static NuDebugUnk006fced0 above: VC8
// keeps the call and knows it clobbers nothing, so it holds the zero in eax
// across it -- matching the original's register allocation byte for byte.
static i32 NuSpecialFindDisplay(nugscn_s *scene, nuhspecial_s *handle,
                                char *name, i32 report_missing) {
  NUDISPLAYSPECIAL *special;
  i32 index;
  if (scene == NULL) {
    return 0;
  }
  special = scene->display_list->specials;
  for (index = 0; index < scene->display_list->nspecials; ++index, ++special) {
    if (NuStrICmp(name, special->name) == 0) {
      handle->scene = scene;
      handle->display_special = special;
      handle->special = NULL;
      return 1;
    }
  }
  if (report_missing != 0 && special_debug != 0) {
    NuDebugUnk006fced0(name);
  }
  handle->scene = NULL;
  handle->special = NULL;
  handle->display_special = NULL;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070ee40
extern "C" int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name,
                             i32) {
  int i;
  nuspecial_s *sp;
  if (!scene || !name) {
    out->scene = 0;
    out->special = 0;
    out->display_special = 0;
    return 0;
  }
  if (scene->display_list)
    return NuSpecialFindDisplay(scene, out, name, 1);
  sp = scene->specials;
  for (i = 0; i < scene->numspecial; i++, sp++) {
    if (NuStrICmp(name, sp->name) == 0) {
      out->scene = scene;
      out->special = sp;
      out->display_special = 0;
      return 1;
    }
  }
  out->scene = 0;
  out->special = 0;
  out->display_special = 0;
  return 0;
}

extern int special_debug;

// FUNCTION: LEGOBATMAN 0x0070eee0
static int NuSpecialFindMultiWC(nuhspecial_s *dest, nugscn_s *scene,
                                char (*wildcards)[20], char *pattern,
                                int capacity, int flags) {
  int count = 0;
  int index = 0;
  NUDISPLAYSPECIAL *special = scene->display_list->specials;
  for (; index < scene->display_list->nspecials; index++, special++) {
    int result;
    if (wildcards != NULL) {
      result = NuStrICmpWC(pattern, special->name, *wildcards);
    } else {
      result = NuStrICmpWC(pattern, special->name, NULL);
    }
    if (result == 0) {
      if (dest != NULL) {
        dest->scene = scene;
        dest->display_special = special;
        dest->special = NULL;
        dest++;
      }
      if (wildcards != NULL) {
        wildcards++;
      }
      if (++count >= capacity)
        return count;
    }
  }
  if (flags != 0 && special_debug != 0)
    Unk_006fced0(pattern);
  return count;
}
// FUNCTION: LEGOBATMAN 0x0070efa0
int NuSpecialFindWildcards(nugscn_s *scene, nuhspecial_s *dest,
                           char (*wildcards)[20], char *pattern, int capacity,
                           int flags) {
  int count;
  NUDISPLAYSPECIAL *display_special = NULL;
  if (scene != NULL) {
    nuspecial_s *special;
    int index;
    if (scene->display_list != NULL)
      return NuSpecialFindMultiWC(dest, scene, wildcards, pattern, capacity,
                                  flags);
    special = scene->specials;
    count = 0;
    for (index = 0; index < scene->numspecial;
         ++index, ++special, ++display_special) {
      int result;
      if (wildcards != NULL) {
        result = NuStrICmpWC(pattern, special->name, *wildcards);
      } else {
        result = NuStrICmpWC(pattern, special->name, NULL);
      }
      if (result == 0) {
        if (dest != NULL) {
          dest->scene = scene;
          dest->special = special;
          dest->display_special =
              scene->display_list != NULL ? display_special : NULL;
          ++dest;
        }
        if (wildcards != NULL) {
          ++wildcards;
        }
        if (++count >= capacity)
          return count;
      }
    }
    if (flags != 0 && special_debug != 0)
      Unk_006fced0(pattern);
    return count;
  }
  Unk_006fced0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f0a0
static int NuSpecialFindMulti(nuhspecial_s *dest, nugscn_s *scene,
                              char *pattern, int capacity, int flags) {
  int count = 0;
  int index = 0;
  NUDISPLAYSPECIAL *special = scene->display_list->specials;
  for (; index < scene->display_list->nspecials; index++, special++) {
    if (NuStrIStr(special->name, pattern) != NULL) {
      dest->scene = scene;
      dest->display_special = special;
      dest->special = NULL;
      count++;
      dest++;
      if (count >= capacity)
        return count;
    }
  }
  if (flags != 0 && special_debug != 0)
    Unk_006fced0(pattern);
  return count;
}

// FUNCTION: LEGOBATMAN 0x0070f130
int NuSpecialFindSubstr(nugscn_s *scene, nuhspecial_s *dest, char *pattern,
                        int capacity, int flags) {
  int count;
  NUDISPLAYSPECIAL *display_special = NULL;
  if (scene != NULL) {
    nuspecial_s *special;
    int index;
    if (scene->display_list != NULL)
      return NuSpecialFindMulti(dest, scene, pattern, capacity, flags);
    special = scene->specials;
    count = 0;
    for (index = 0; index < scene->numspecial;
         ++index, ++special, ++display_special) {
      if (NuStrIStr(special->name, pattern) != NULL) {
        dest->scene = scene;
        dest->special = special;
        dest->display_special =
            scene->display_list != NULL ? display_special : NULL;
        ++dest;
        if (++count >= capacity)
          return count;
      }
    }
    if (flags != 0 && special_debug != 0)
      Unk_006fced0(pattern);
    return count;
  }
  Unk_006fced0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f210
i32 NuSpecialTestAnim(nuhspecial_s *special) {
  if (special->display_special != NULL) {
    if (special->display_special->instance_animation != (nuinstanim_s *)-1 &&
        special->display_special->instance_animation != NULL) {
      return 1;
    }
  } else if (special->special != NULL &&
             special->special->instance->animation != NULL) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f250
extern "C" nuvec_s *NuSpecialGetPos(nuhspecial_s *sp) {
  if (sp->display_special)
    return (nuvec_s *)&sp->display_special->instance_mtx.m30;
  if (sp->special)
    return &sp->special->pos;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f270
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp) {
  nuinstance_s *info;
  nuinstanim_s *anim;
  if (sp->display_special) {
    anim = sp->display_special->instance_animation;
    if (anim != (nuinstanim_s *)-1 && anim)
      return (nuvec_s *)&anim->mtx.m30;
    return (nuvec_s *)&sp->display_special->draw_mtx.m30;
  }
  if (sp->special) {
    info = sp->special->instance;
    if (info->animation)
      return (nuvec_s *)&info->animation->mtx.m30;
    return (nuvec_s *)&info->mtx.m30;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f2b0
extern "C" numtx_s *NuSpecialGetMtx(nuhspecial_s *sp) {
  if (sp->display_special != 0)
    return (numtx_s *)sp->display_special;
  return (numtx_s *)sp->special;
}

// FUNCTION: LEGOBATMAN 0x0070f2c0
void NuSpecialSetMtx(nuhspecial_s *sp, numtx_s *matrix) {
  if (sp->display_special != 0)
    sp->display_special->instance_mtx = *matrix;
  else
    *(numtx_s *)sp->special = *matrix;
}

// FUNCTION: LEGOBATMAN 0x0070f2e0
void *NuSpecialGetAppData(nuhspecial_s *sp) {
  if (sp->display_special != 0)
    return sp->display_special->app_data;
  return sp->special->app_data;
}

// FUNCTION: LEGOBATMAN 0x0070f300
void NuSpecialSetAppData(nuhspecial_s *sp, void *data) {
  if (sp->display_special != 0)
    sp->display_special->app_data = data;
  else
    sp->special->app_data = data;
}

// FUNCTION: LEGOBATMAN 0x0070f330
extern "C" char *NuSpecialGetName(nuhspecial_s *sp) {
  if (sp == 0)
    return 0;
  if (sp->display_special != 0)
    return sp->display_special->name;
  return sp->special != 0 ? sp->special->name : 0;
}

// GLOBAL: LEGOBATMAN 0x029f3f1c
void *nuspecial_vertex_states;



// FUNCTION: LEGOBATMAN 0x0070f360
void NuSpecialVertexStates(void *states) {
  nuspecial_vertex_states = states;
  ++render_state.global_id;
  ++render_state.vertex_groups_id;
}

// GLOBAL: LEGOBATMAN 0x029f3f18
unsigned int nuspecial_vertex_offsets;

// GLOBAL: LEGOBATMAN 0x029f3f14
int nuspecial_vertex_noffsets;

// FUNCTION: LEGOBATMAN 0x0070f380
void NuSpecialVertexOffsets(int count, unsigned int offsets) {
  nuspecial_vertex_offsets = offsets;
  nuspecial_vertex_noffsets = count;
}

// FUNCTION: LEGOBATMAN 0x0070f3a0
extern "C" int NuSpecialExistsFn(nuhspecial_s *sp) {
  if (sp && (sp->special || sp->display_special))
    return 1;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x029f3f10
extern unsigned int nuspecial_draw_state;

struct Unk73a000Material;
// GLOBAL: LEGOBATMAN 0x029f3f68
Unk73a000Material **nurndr_forced_mtl_table;

// GLOBAL: LEGOBATMAN 0x029f3f6c
extern int nurndr_nforced_mtls;

// FUNCTION: LEGOBATMAN 0x0070f3c0
void NuSpecialMtlMap(int count, void **materials) {
  if (count == 0) {
    (*(void ***)&nurndr_forced_mtl_table) = 0;
    nuspecial_draw_state &= ~4;
  } else {
    nuspecial_draw_state |= 4;
    (*(void ***)&nurndr_forced_mtl_table) = materials;
    nurndr_nforced_mtls = count;
  }
}

// GLOBAL: LEGOBATMAN 0x029f3f64
void *nurndr_forced_mtl;

// FUNCTION: LEGOBATMAN 0x0070f3f0
void NuSpecialForceMtl(void *material) {
  if (material != 0) {
    nuspecial_draw_state |= 8;
    nurndr_forced_mtl = material;
  } else {
    nuspecial_draw_state &= ~8;
    nurndr_forced_mtl = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0070f420
void NuSpecialMtl(void *material) { nurndr_forced_mtl = material; }

// GLOBAL: LEGOBATMAN 0x009a247c
float nuspecial_const_alpha = 1.0f;

// GLOBAL: LEGOBATMAN 0x009a2480
nuvec_s nuspecial_const_tint = {1.0f, 1.0f, 1.0f};

// GLOBAL: LEGOBATMAN 0x029f3f08
int nuspecial_const_alpha_enabled;

// GLOBAL: LEGOBATMAN 0x029f3f0c
int nuspecial_const_tint_enabled;

// FUNCTION: LEGOBATMAN 0x0070f430
void NuSpecialConstAlpha(int enabled, float alpha) {
  if (enabled != 0) {
    nuspecial_const_alpha = alpha;
    nuspecial_draw_state |= 1;
  } else {
    enabled = 0;
    nuspecial_draw_state &= ~1;
  }
  nuspecial_const_alpha_enabled = enabled;
  RndrStateSetConstAlphaTint(
      nuspecial_const_alpha_enabled, nuspecial_const_tint_enabled,
      nuspecial_const_alpha, (f32 *)&nuspecial_const_tint);
}

// FUNCTION: LEGOBATMAN 0x0070f480
// one swap: orig zeroes ecx before the draw_state &= ~2, ours after.
extern "C" void NuSpecialConstTint(int enabled, nuvec_s *tint) {
  if (enabled != 0) {
    nuspecial_const_tint_enabled = enabled;
    nuspecial_const_tint = *tint;
    nuspecial_draw_state |= 2;
  } else {
    nuspecial_const_tint_enabled = 0;
    nuspecial_draw_state &= ~2;
  }
  RndrStateSetConstAlphaTint(
      nuspecial_const_alpha_enabled, nuspecial_const_tint_enabled,
      nuspecial_const_alpha, (f32 *)&nuspecial_const_tint);
}

void RndrStateSetReflection(i32 reflection);
// GLOBAL: LEGOBATMAN 0x029f3f20
extern i32 g_nuRndrUnk029f3f20;

// FUNCTION: LEGOBATMAN 0x0070f4f0
extern "C" void NuSpecialReflection(i32 reflection) {
  g_nuRndrUnk029f3f20 = reflection;
  RndrStateSetReflection(reflection);
}

// from saga nu2api/nu3d/nuspecial.cpp
// FUNCTION: LEGOBATMAN 0x0070f510
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible) {
  nuhspecial_s *special = (nuhspecial_s *)special_ptr;
  if (special == NULL || special->scene == NULL)
    return;
  if (special->special != NULL) {
    if (special->special->instance != NULL)
      special->special->instance->visible = visible;
    if (visible != 0)
      special->special->flags |= 0x200;
    else
      special->special->flags &= ~0x200;
    return;
  }
  NUDISPLAYSPECIAL *display = special->display_special;
  if (display == NULL)
    return;
  if (visible != 0) {
    display->flags |= 0x202;
    if (special->scene->display_list->instance_visibility_enabled & 1)
      special->scene->display_list->visibility_flags[display->instance_ix] |= 1;
  } else {
    special->display_special->flags &= ~2;
    special->display_special->flags &= ~0x200;
    if (special->scene->display_list->instance_visibility_enabled & 1)
      special->scene->display_list->visibility_flags[display->instance_ix] &=
          ~1;
  }
}

// FUNCTION: LEGOBATMAN 0x0070f5d0
void NuSpecialSetCollision(nuhspecial_s *sp, int on) {
  if (sp && sp->scene) {
    if (sp->special) {
      if (on)
        sp->special->flags |= 0x200;
      else
        sp->special->flags &= ~0x200;
    } else if (sp->display_special) {
      if (on)
        sp->display_special->flags |= 0x200;
      else
        sp->display_special->flags &= ~0x200;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0070f630
int NuSpecialGetCollision(nuhspecial_s *sp) {
  if (sp && sp->scene) {
    if (sp->special)
      return sp->special->flags & 0x200;
    if (sp->display_special)
      return sp->display_special->flags & 0x200;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f670
extern "C" int NuSpecialGetVisibilityFn(nuhspecial_s *sp) {
  if (sp->scene) {
    if (sp->special)
      return sp->special->instance->flags & 1;
    if (sp->display_special)
      return (sp->display_special->flags >> 1) & 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f6a0
void NuSpecialSetNoVisiTest(nuhspecial_s *special, int enabled) {
  if (special->scene == 0)
    return;
  if (special->special != 0) {
    special->special->instance->no_visibility_test = enabled;
    return;
  }
  if (special->display_special == 0)
    return;
  if (enabled != 0)
    special->display_special->flags |= 0x80;
  else
    special->display_special->flags &= ~0x80;
}

// FUNCTION: LEGOBATMAN 0x0070f6f0
int NuSpecialGetNoVisiTestFn(nuhspecial_s *special) {
  if (special->scene == 0)
    return 0;
  if (special->special != 0)
    return special->special->instance->no_visibility_test;
  NUDISPLAYSPECIAL *display = special->display_special;
  return display != 0 ? display->flags & 0x80 : 0;
}

// FUNCTION: LEGOBATMAN 0x0070f730
void NuSpecialSetOnScreen(nuhspecial_s *special, int enabled) {
  if (special->scene == 0)
    return;
  if (special->special != 0) {
    special->special->instance->on_screen = enabled;
    return;
  }
  if (special->display_special == 0)
    return;
  if (enabled != 0)
    special->display_special->flags |= 4;
  else
    special->display_special->flags &= ~4;
}

// FUNCTION: LEGOBATMAN 0x0070f780
extern "C" int NuSpecialGetOnScreenFn(nuhspecial_s *special) {
  if (special->scene) {
    if (special->special)
      return special->special->instance->on_screen;
    if (special->display_special)
      return 1;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0070f7b0
int NuSpecialGetNumSpecials(nugscn_s *scene) {
  if (scene->numspecial != 0)
    return scene->numspecial;
  if (scene->display_list != 0 && scene->display_list->nspecials != 0)
    return scene->display_list->nspecials;
  return 0;
}

// 0x006fced0 is a lone `ret` (debug report compiled out); extern here keeps
// the call (the static copy below is only seen after this function).

// FUNCTION: LEGOBATMAN 0x0070f7d0
int NuSpecialGetFirst(nugscn_s *scene, nuhspecial_s *special, int flags) {
  if (scene->specials != 0) {
    special->scene = scene;
    special->special = scene->specials;
    special->display_special = 0;
    return 1;
  }
  if (scene->display_list->nspecials != 0) {
    special->scene = scene;
    special->special = 0;
    special->display_special = scene->display_list->specials;
    return 1;
  }
  special->scene = 0;
  special->special = 0;
  special->display_special = 0;
  if (flags != 0)
    Unk_006fced0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f830
void NuSpecialGetNext(nuhspecial_s *special) {
  if (special->special != 0)
    special->special++;
  else if (special->display_special != 0)
    special->display_special++;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070f860
extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *handle) {
  i32 i;
  if (handle->special != NULL) {
    for (i = 0; i < handle->scene->instance_count; ++i) {
      if (&handle->scene->instances[i] ==
          ((nuspecial_s *)handle->special)->instance) {
        return i;
      }
    }
    return -1;
  }
  if (handle->display_special != NULL) {
    return handle->display_special->instance_ix;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0070f8b0
int NuSpecialNumMtls(nuhspecial_s *special) {
  int count = 0;
  nuspecial_s *legacy = special->special;
  if (legacy != 0) {
    nugobject_s *object =
        special->scene->objects[legacy->instance->object_index];
    while (object->next != 0)
      object = object->next;
    for (numtllink_s *link = object->materials; link != 0; link = link->next)
      ++count;
    return count;
  }
  if (special->display_special != 0) {
    NUDISPLAYSPECIAL *display = special->display_special;
    int level = 0;
    while (display->clip_range[level] != 0.0f)
      ++level;
    return display->clip_objects[level].f0;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f930
extern "C" numtl_s *NuSpecialGetMtl(nuhspecial_s *special, i32 index) {
  nuspecial_s *legacy = special->special;
  if (legacy != 0) {
    nugobject_s *object =
        special->scene->objects[legacy->instance->object_index];
    while (object->next != 0)
      object = object->next;
    numtllink_s *link = object->materials;
    while (index != 0) {
      if (link == 0)
        return 0;
      --index;
      link = link->next;
    }
    return link->material;
  } else if (special->display_special != 0) {
    NUDISPLAYSPECIAL *display = special->display_special;
    int level = 0;
    while (display->clip_range[level] != 0.0f)
      ++level;
    return special->scene->display_list
        ->mtls[display->clip_objects[level].material_ids[index]];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f9e0
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max) {
  if (special->special != 0) {
    nugobject_s *object =
        special->scene->objects[special->special->instance->object_index];
    while (object->next != 0)
      object = object->next;
    *min = object->min;
    *max = object->max;
  } else if (special->display_special != 0) {
    min->x = special->display_special->min.x;
    min->y = special->display_special->min.y;
    min->z = special->display_special->min.z;
    max->x = special->display_special->max.x;
    max->y = special->display_special->max.y;
    max->z = special->display_special->max.z;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070fa90
extern "C" void NuSpecialSetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max) {
  if (special->special != 0) {
    nugobject_s *object;
    for (object =
             special->scene->objects[special->special->instance->object_index];
         object != 0; object = object->next) {
      object->min = *min;
      object->max = *max;
    }
  } else {
    special->display_special->min = *min;
    special->display_special->max = *max;
  }
}

// FUNCTION: LEGOBATMAN 0x0070fb20
extern "C" void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center,
                                   float *radius) {
  nuvec_s *c;
  if (sp->special) {
    *radius = sp->scene->objects[sp->special->instance->object_index]->radius;
    c = &sp->scene->objects[sp->special->instance->object_index]->center;
    *center = *c;
  } else {
    c = &sp->display_special->center;
    *center = *c;
    *radius = sp->display_special->radius;
  }
}

// FUNCTION: LEGOBATMAN 0x0070fba0
extern "C" float NuSpecialGetOriginRadius(nuhspecial_s *sp) {
  if (sp->special)
    return sp->scene->objects[sp->special->instance->object_index]
        ->origin_radius;
  return NuVecMag(&sp->display_special->center) + sp->display_special->radius;
}

// FUNCTION: LEGOBATMAN 0x0070fbf0
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp) {
  nuinstanim_s *anim;
  if (sp->special) {
    anim = sp->special->instance->animation;
    if (anim)
      return &anim->mtx;
    return &sp->special->instance->mtx;
  }
  if (sp->display_special) {
    anim = sp->display_special->instance_animation;
    if (anim != (nuinstanim_s *)-1 && anim)
      return &anim->mtx;
    return &sp->display_special->draw_mtx;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070fc30
numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special) {
  if (special->special != 0)
    return (numtx_s *)special->special->instance;
  if (special->display_special != 0)
    return &special->display_special->draw_mtx;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070fc50
void NuSpecialSetInstanceMtx(nuhspecial_s *special, numtx_s *matrix) {
  if (special != 0 && special->scene != 0 && special->special != 0)
    *(numtx_s *)special->special->instance = *matrix;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070fc80
i32 NuSpecialClipTestExtents(nuhspecial_s *special, numtx_s *matrix) {
  if (special->special != NULL) {
    return NuCameraClipTestExtents(
        &special->scene->objects[special->special->instance->object_index]->min,
        &special->scene->objects[special->special->instance->object_index]->max,
        matrix, 0.0f, 0);
  }
  return NuCameraClipTestExtents(&special->display_special->min,
                                 &special->display_special->max, matrix, 0.0f,
                                 0);
}

// FUNCTION: LEGOBATMAN 0x0070fce0
extern "C" nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp) {
  nuinstanim_s *anim;
  if (sp->special)
    return sp->special->instance->animation;
  if (sp->display_special) {
    anim = sp->display_special->instance_animation;
    if (anim != (nuinstanim_s *)-1 && anim)
      return anim;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070fd10
extern "C" int NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b) {
  if (a->special && a->special == b->special)
    return 1;
  if (a->display_special && a->display_special == b->display_special)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070fd40
void NuSpecialClear(nuhspecial_s *special) {
  special->scene = 0;
  special->special = 0;
  special->display_special = 0;
}

// GLOBAL: LEGOBATMAN 0x009a248c
int nuspecial_clip_state = -1;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nuprim_vertex_group_source_s { // size 0x8
  u8 count;                                   // 0x0
  u8 block_count;                             // 0x1
  u8 flags;                                   // 0x2
  u8 unknown_03;                              // 0x3
  i8 *values;                                 // 0x4
} NUPRIM_VERTEX_GROUP_SOURCE;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070fd50
NUPRIM_VERTEX_GROUP_SOURCE *NuVertexStatesCreate(VARIPTR *buffer, i32 count) {
  NUPRIM_VERTEX_GROUP_SOURCE *states;
  i32 blocks;
  i32 size;
  i32 i;
  states = (NUPRIM_VERTEX_GROUP_SOURCE *)((buffer->addr + 3) & ~3);
  buffer->addr = ((buffer->addr + 3) & ~3) + sizeof(NUPRIM_VERTEX_GROUP_SOURCE);
  states->count = (u8)count;
  states->flags = 0;
  blocks = count / 16;
  if (count % 16 != 0) {
    ++blocks;
  }
  states->block_count = (u8)blocks;
  states->values = (i8 *)((buffer->addr + 15) & ~15);
  size = blocks * 16;
  buffer->addr = ((buffer->addr + 15) & ~15) + size;
  for (i = 0; i < size; ++i) {
    states->values[i] = 0;
  }
  return states;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070fdd0
void NuVertexStatesSetGroupState(NUPRIM_VERTEX_GROUP_SOURCE *states, i32 group,
                                 i32 value) {
  states->values[group] = (i8)value;
}

// FUNCTION: LEGOBATMAN 0x0070fdf0
int NuSpecialSetClipping(int enabled, int state) {
  int previous = nuspecial_clip_state;
  if (enabled == 0)
    nuspecial_clip_state = -1;
  else
    nuspecial_clip_state = state;
  return previous;
}

struct nulight_s {
  unsigned char pad0[4];
  unsigned char enabled; // 0x04
  unsigned char pad5;
  unsigned char casts_shadow; // 0x06
  unsigned char pad7[0x12e0 - 7];
  int shadow_active; // 0x12e0
};


// GLOBAL: LEGOBATMAN 0x029e6514
extern int nuspecial_nshadowlights;

// GLOBAL: LEGOBATMAN 0x029edc84
extern nulight_s *nuspecial_shadowlights[4];

// GLOBAL: LEGOBATMAN 0x029f1964
extern int nuspecial_shadowLightHaveClipOverrides;

// GLOBAL: LEGOBATMAN 0x029ee850
extern int nuspecial_shadowLightClipOverrides[4];

// FUNCTION: LEGOBATMAN 0x0070fe20
void NuSpecialAddShadowLight(nulight_s *light) {
  if (nuspecial_nshadowlights < 4 && light->enabled != 0 &&
      light->shadow_active == 0 && light->casts_shadow != 0) {
    light->shadow_active = 1;
    nuspecial_shadowlights[nuspecial_nshadowlights++] = light;
    nuspecial_shadowLightHaveClipOverrides = 0;
    (*(InstSurfSlots *)&g_unk029e6380).AddLight((InstSurfSlot *)light);
  }
}

// GLOBAL: LEGOBATMAN 0x029df970
extern unsigned char g_dynamicLightUsed[20];

// GLOBAL: LEGOBATMAN 0x029f8ef0
extern NuDynamicLight g_dynamicLights[20];

static inline nulight_s *Unk_GetDynamicLight(int i) {
  return g_dynamicLightUsed[i] ? (nulight_s *)&g_dynamicLights[i] : 0;
}

// FUNCTION: LEGOBATMAN 0x0070fe80
void Unk_0070fe80(void) {
  for (int i = 0; i != 20; i++) {
    nulight_s *light = Unk_GetDynamicLight(i);
    if (light != 0 && light->enabled != 0 && light->casts_shadow != 0)
      NuSpecialAddShadowLight(light);
  }
}

// FUNCTION: LEGOBATMAN 0x0070fed0
void NuSpecialClearShadowLights(void) {
  for (int i = 0; i != nuspecial_nshadowlights; i++)
    nuspecial_shadowlights[i]->shadow_active = 0;
  nuspecial_shadowLightHaveClipOverrides = 0;
  nuspecial_nshadowlights = 0;
}

// FUNCTION: LEGOBATMAN 0x0070ff10
int NuSpecialGetActiveShadowLights(void) { return nuspecial_nshadowlights; }

// FUNCTION: LEGOBATMAN 0x0070ff20
int NuSpecialHasActiveShadowLights(void) { return nuspecial_nshadowlights > 0; }

// FUNCTION: LEGOBATMAN 0x0070ff30
nulight_s *NuSpecialGetShadowLight(int index) {
  return nuspecial_shadowlights[index];
}

// FUNCTION: LEGOBATMAN 0x0070ff40
int NuSpecialHaveShadowClipTestResults(void) {
  return nuspecial_shadowLightHaveClipOverrides;
}

// FUNCTION: LEGOBATMAN 0x0070ff50
int NuSpecialGetShadowClipTestResult(int index) {
  if (nuspecial_shadowLightHaveClipOverrides == 0)
    return -1;
  return nuspecial_shadowLightClipOverrides[index];
}

// FUNCTION: LEGOBATMAN 0x0070ff70
void NuSpecialClearShadowClipTestResults(void) {
  nuspecial_shadowLightHaveClipOverrides = 0;
}

// FUNCTION: LEGOBATMAN 0x0070ff80
void NuSpecialSetShadowClipTestResultsOff(void) {
  nuspecial_shadowLightHaveClipOverrides = 1;
  nuspecial_shadowLightClipOverrides[0] = 0;
  nuspecial_shadowLightClipOverrides[1] = 0;
  nuspecial_shadowLightClipOverrides[2] = 0;
  nuspecial_shadowLightClipOverrides[3] = 0;
}

// FUNCTION: LEGOBATMAN 0x0070ffb0
void NuSplineList(nugscn_s *scene) {
  if (scene != 0) {
    nugspline_s *spline = scene->splines;
    for (int i = 0; i < scene->numsplines; i++, spline++)
      NuDebugUnk006fced0(i, spline->name);
  }
}

// FUNCTION: LEGOBATMAN 0x0070ffe0
extern "C" nugspline_s *NuSplineFind(nugscn_s *scene, char *name) {
  int i;
  nugspline_s *s;
  if (scene) {
    s = scene->splines;
    for (i = 0; i < scene->numsplines; i++, s++) {
      if (NuStrICmp(name, s->name) == 0)
        return s;
    }
  }
  return 0;
}

int NuStrNICmp(const char *a, const char *b, int n);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710030
i32 NuSplineFindAllSub(nugscn_s *scene, char *name, nugspline_s **results,
                       i32 capacity) {
  i32 count;
  nugspline_s *spline;
  i32 index;
  if (capacity <= 0 || scene == NULL) {
    return 0;
  }
  count = 0;
  spline = scene->splines;
  for (index = 0; index < scene->numsplines; ++spline, ++index) {
    if (NuStrIStr(spline->name, name) != NULL) {
      results[count++] = spline;
      if (count >= capacity) {
        return count;
      }
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x00710090
int NuSplineFindAllBeg(nugscn_s *scene, char *name, nugspline_s **results,
                       int capacity) {
  if (capacity <= 0 || scene == 0)
    return 0;
  int count = 0;
  nugspline_s *spline = scene->splines;
  for (int i = 0; i < scene->numsplines; spline++, i++) {
    if (NuStrNICmp(name, spline->name, -1) == 0) {
      results[count++] = spline;
      if (count >= capacity)
        break;
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x007100f0
nugspline_s *NuSplineFindNextBeg(nugscn_s *scene, char *name,
                                 nugspline_s *previous) {
  if (scene == 0)
    return 0;
  nugspline_s *spline = previous + 1;
  if (previous == 0)
    spline = scene->splines;
  nugspline_s *end = scene->splines + scene->numsplines;
  for (; spline < end; spline++) {
    if (NuStrNICmp(name, spline->name, -1) == 0)
      return spline;
  }
  return 0;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710150
void NuSplineGetRandomPoint(nugspline_s *spline, nuvec_s *point) {
  i32 index = rand() % spline->length;
  i32 next_index = (index + 1) % spline->length;
  nuvec_s *start = &spline->pts[index * spline->pt_size];
  nuvec_s *end = &spline->pts[next_index * spline->pt_size];
  NuVecLerp(point, start, end, (f32)((rand() & 0x7fff) * (1.0 / 32768.0)));
}




// FUNCTION: LEGOBATMAN 0x007101c0
void Unk_007101c0(i32 value) { (*(i32 *)&NuQFntMode) = value; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007101d0
extern "C" void NuQFntPushPrintMode(u32 mode) {
  if (NuQFntModeStackIndex < 16) {
    ((u32 *)&NuQFntModeStack)[NuQFntModeStackIndex++] = NuQFntMode;
  }
  NuQFntMode = mode;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710210
extern "C" void NuQFntPopPrintMode(void) {
  if (NuQFntModeStackIndex > 0) {
    NuQFntMode = ((u32 *)&NuQFntModeStack)[--NuQFntModeStackIndex];
  }
}

// FUNCTION: LEGOBATMAN 0x00710230
i32 Unk_00710230(void) { return (*(i32 *)&NuQFntMode); }

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710240
void NuQFntSetICGap(VUFNT *font, f32 ic_gap) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    font->ic_gap = ic_gap;
  }
}

extern f32 nuqfnt_space_width;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710260
void NuQFntSetSpaceWidth(VUFNT *font, f32 width) { nuqfnt_space_width = width; }

#define NUQFNT_CS_UNIT_Y_DOWN 4 /* unit scale, y down */

#define NUQFNT_CS_640X224                                                      \
  3 /* a 640 by 224 screen, y down from the top left                           \
     */

#define NUQFNT_CS_HALF_HEIGHT 2 /* unit width, half height */

f32 qfnt_height_scale = 1.0f;

f32 qfnt_len_scale = 1.0f;

extern f32 qfnt_offscale_y;

extern f32 qfnt_offscale_x;

f32 qfnt_rezscale_h = 1.0f;

f32 qfnt_rezscale_w = 1.0f;

extern i32 nuqfnt_cs_mode;

// FUNCTION: LEGOBATMAN 0x00710270
float NuQFntGetLengthScale(void) { return qfnt_len_scale; }

// FUNCTION: LEGOBATMAN 0x00710280
float NuQFntGetHeightScale(void) { return qfnt_height_scale; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710290
i32 NuQFntSetCoordinateSystem(i32 mode) {
  i32 previous = nuqfnt_cs_mode;
  nuqfnt_cs_mode = mode;
  switch (mode) {
  case NUQFNT_CS_HALF_HEIGHT:
    qfnt_rezscale_w = 1.0f;
    qfnt_rezscale_h = 0.5f;
    qfnt_offscale_x = 1.0f;
    qfnt_offscale_y = 1.0f;
    qfnt_len_scale = 1.0f;
    qfnt_height_scale = 1.0f;
    break;
  case NUQFNT_CS_640X224:
    qfnt_rezscale_w = 320.0f;
    qfnt_rezscale_h = -112.0f;
    qfnt_offscale_x = 320.0f;
    qfnt_offscale_y = 112.0f;
    qfnt_len_scale = 0.003125f;
    qfnt_height_scale = -0.008928572f;
    break;
  case NUQFNT_CS_UNIT_Y_DOWN:
    qfnt_rezscale_w = 1.0f;
    qfnt_rezscale_h = 1.0f;
    qfnt_offscale_x = 0.0f;
    qfnt_offscale_y = 0.0f;
    qfnt_len_scale = 1.0f;
    qfnt_height_scale = -1.0f;
    break;
  default:
    qfnt_rezscale_w = 0.0625f;
    qfnt_rezscale_h = 0.0625f;
    qfnt_offscale_x = 0.0f;
    qfnt_offscale_y = 0.0f;
    qfnt_len_scale = 16.0f;
    qfnt_height_scale = 16.0f;
    break;
  }
  return previous;
}

extern i32 NuQFntCSModeStack[16];

extern i32 NuQFntCSModeStackIndex;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710390
extern "C" void NuQFntPushCoordinateSystem(i32 mode) {
  if (NuQFntCSModeStackIndex < 16) {
    NuQFntCSModeStack[NuQFntCSModeStackIndex++] = nuqfnt_cs_mode;
  }
  NuQFntSetCoordinateSystem(mode);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007103c0
extern "C" void NuQFntPopCoordinateSystem(void) {
  if (NuQFntCSModeStackIndex > 0) {
    NuQFntSetCoordinateSystem(NuQFntCSModeStack[--NuQFntCSModeStackIndex]);
  }
}

// FUNCTION: LEGOBATMAN 0x007103e0
i32 Unk_007103e0(void) { return nuqfnt_cs_mode; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007103f0
extern "C" u16 UnicodeToIndexFast(VUCHARIDX *map, i32 count, u16 unicode) {
  i32 middle = count / 2;
  i32 low;
  i32 high;
  if (unicode > map[count - 1].unicode) {
    return 0xffff;
  }
  low = 0;
  high = count - 1;
  while (map[middle].unicode != unicode) {
    if (high == low + 1) {
      if (map[high].unicode == unicode) {
        return map[high].index;
      }
      if (map[low].unicode == unicode) {
        return map[low].index;
      }
      return 0xffff;
    }
    if (map[middle].unicode > unicode) {
      high = middle;
      middle = (low + high) >> 1;
    } else if (map[middle].unicode < unicode) {
      low = middle;
      middle = (low + high) >> 1;
    } else if (high == low) {
      return 0xffff;
    }
  }
  return map[middle].index;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710490
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return 0xffff;
  }
  return UnicodeToIndexFast(font->unicode_map, font->unicode_count, character);
}

unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007104c0
void NuQFntEncodeUnicodeString(VUFNT *font, u16 *text) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    while (*text != 0) {
      *text = UnicodeToIndexFast(font->unicode_map, font->unicode_count, *text);
      if (*text == 0xffff) {
        *text = '?';
      }
      ++text;
    }
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710510
void NuQFntUTF8toQCode(VUFNT *font, char *text, u16 *encoded) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return;
  }
  while (*text != '\0') {
    u16 character;
    text = (char *)NuUnicodeCharFromUTF8(&character, (u8 *)text);
    *encoded = NuQFntEncodeUnicodeChar(font, character);
    if (*encoded == 0xffff) {
      *encoded = NuQFntEncodeUnicodeChar(font, '?');
    }
    ++encoded;
  }
  *encoded = 0;
}

struct vufnt_s;
extern vufnt_s *system_qfont;
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);

// FUNCTION: LEGOBATMAN 0x007105a0
extern "C" f32 NuQFntPrintLenW(QFntViewUnk *font, u16 *str) {
  VUFNT *vufnt;
  f32 length;
  f32 x_scale;
  u16 c;
  f32 width;
  if (font == NULL) {
    font = (QFntViewUnk *)system_qfont;
    if (font == NULL) {
      return 0.0f;
    }
  }
  vufnt = (VUFNT *)font;
  length = 0.0f;
  x_scale = *vufnt->x_scale;
  while (*str != 0) {
    c = *str++;
    switch (c) {
    case ' ':
      if (nuqfnt_space_width != 0.0f) {
        width = nuqfnt_space_width;
        break;
      }
      width = vufnt->glyphs[c].width;
      break;
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
      if (((*(i32 *)&NuQFntMode) & 1) != 0) {
        width = vufnt->glyphs[NuQFntEncodeUnicodeChar(vufnt, '0')].width;
      } else {
        width = vufnt->glyphs[c].width;
      }
      break;
    case 0xffff:
      width = 0.0f;
      break;
    default:
      width = vufnt->glyphs[c].width;
      break;
    }
    length += width + vufnt->ic_gap;
  }
  return length * qfnt_len_scale * x_scale;
}

struct QFntUtf8Unk {
  char pad0[0x10];
  i32 unicode_count; // 0x10
  char pad14[0x24 - 0x14];
  f32 spacing; // 0x24
  char pad28[4];
  f32 *x_scale; // 0x2c
  char pad30[4];
  VUFNTCHAR *glyphs;      // 0x34
  VUCHARIDX *unicode_map; // 0x38
};

// FUNCTION: LEGOBATMAN 0x007106b0
f32 NuQFntStringWidthUTF8Unk(QFntUtf8Unk *font, char *str) {
  VUFNT *vufnt;
  f32 length;
  f32 x_scale;
  if (font == NULL) {
    font = (QFntUtf8Unk *)system_qfont;
    if (font == NULL) {
      return 0.0f;
    }
  }
  vufnt = (VUFNT *)font;
  length = 0.0f;
  x_scale = *vufnt->x_scale;
  while (*str != 0) {
    u16 c;
    u16 idx;
    f32 w;
    str = (char *)NuUnicodeCharFromUTF8(&c, (u8 *)str);
    idx = NuQFntEncodeUnicodeChar(vufnt, c);
    if (idx == 0xffff) {
      idx = NuQFntEncodeUnicodeChar(vufnt, '?');
    }
    switch (c) {
    case 0x20:
      if (nuqfnt_space_width != 0.0f) {
        w = nuqfnt_space_width;
        break;
      }
      w = vufnt->glyphs[idx].width;
      break;
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
      if (((*(i32 *)&NuQFntMode) & 1) != 0) {
        idx = NuQFntEncodeUnicodeChar(vufnt, '0');
        w = vufnt->glyphs[idx].width;
      } else {
        w = vufnt->glyphs[idx].width;
      }
      break;
    default:
      w = vufnt->glyphs[idx].width;
      break;
    }
    length += w + vufnt->ic_gap;
  }
  return length * qfnt_len_scale * x_scale;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007107d0
extern "C" f32 NuQFntHeight(VUFNT *font) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return 0.0f;
  }
  return *font->y_scale * font->height * qfnt_height_scale;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710800
extern "C" f32 NuQFntBaseline(VUFNT *font) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return 0.0f;
  }
  return *font->y_scale * font->baseline * qfnt_height_scale;
}

f32 qfnt_justify_stretch = 1.0f;

f32 qfnt_justify_squash = 1.0f;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710830
void NuQFntSetJustifiedTolerances(f32 squash, f32 stretch) {
  qfnt_justify_squash = 1.0f > squash ? 1.0f : squash;
  qfnt_justify_stretch = 1.0f > stretch ? 1.0f : stretch;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710880
void NuQFntSetRS(void *stream, VUFNT *font) { font->mode = 1; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710890
void NuQFntSetMtxRS(void *stream, VUFNT *font, NUMTX *matrix) {
  font->platform_data->matrix = *matrix;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007108b0
void NuQFntSetScaleRS(void *stream, VUFNT *font, f32 x_scale, f32 y_scale) {
  *font->x_scale = x_scale;
  if ((NuQFntMode & 4) != 0) {
    *font->y_scale = y_scale;
    return;
  }
  *font->y_scale = (f32)(y_scale * 0.5);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007108f0
void NuQFntSetColourRS(void *stream, VUFNT *font, u32 colour) {
  font->platform_data->colour = colour;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710900
extern "C" void NuQFntSet(VUFNT *font) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    font->mode = 1;
    nuqfnt_space_width = font->space_width;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710930
extern "C" void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    *font->x_scale = x_scale;
    if ((NuQFntMode & 4) != 0) {
      *font->y_scale = y_scale;
    } else {
      *font->y_scale = (f32)(y_scale * 0.5);
    }
  }
}

typedef void NUQFNT;

typedef struct rndrstream_s RNDRSTREAM;

void NuQFntSetMtxRS(RNDRSTREAM *stream, NUQFNT *font, NUMTX *mtx);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710980
void NuQFntSetMtx(VUFNT *font, NUMTX *mtx) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    font->platform_data->matrix = *mtx;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007109b0
extern "C" void NuQFntSetColour(VUFNT *font, u32 colour) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    font->platform_data->colour = colour;
  }
}

// FUNCTION: LEGOBATMAN 0x007109d0
extern "C" f32 NuQFntPrintLenV(vufnt_s *font_, const char *fmt, va_list args) {
  QFntUtf8Unk *font = (QFntUtf8Unk *)font_;
  char buf[1024];
  vsprintf(buf, fmt, args);
  return NuQFntStringWidthUTF8Unk(font, buf);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710a30
extern "C" void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z) {
  if (nuqfnt_cs_mode != 4) {
    x = x * qfnt_rezscale_w + qfnt_offscale_x;
    y = y * qfnt_rezscale_h + qfnt_offscale_y - font->baseline * *font->y_scale;
  }
  font->platform_data->x = x;
  font->platform_data->y = y;
  font->platform_data->z = z;
}

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h
struct TEXTURE_ANIM_PROGRAM {     // size 0x1bc
  TEXTURE_ANIM_PROGRAM *next;     // 0x000
  TEXTURE_ANIM_PROGRAM *previous; // 0x004
  char name[32];                  // 0x008
  i32 on_signal[32];              // 0x028
  i32 off_signal[32];             // 0x0a8
  u32 on_mask;                    // 0x128
  u32 off_mask;                   // 0x12c
  i16 label_ids[32];              // 0x130
  i16 label_offsets[32];          // 0x170
  i32 label_count;                // 0x1b0
  i16 instruction_count;          // 0x1b4
  i16 flags;                      // 0x1b6
  u16 mask;                       // 0x1b8
  i16 instructions[1];            // 0x1ba
};

#define NUQFNT_MODE_2D 0x2

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710a90
void NuAccumulateDifference(i32 a, i32 b, i32 *total) { *total += a - b; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710aa0
void NuQFntWrite(char *path, VUFNT *font) {
  char text[256];
  i32 i;
  int file;
  sprintf(text, "%s.qfn", path);
  file = NuFileOpen(text, 1);
  if (file != 0) {
    VUFNTCHAR **glyphs = &font->glyphs;
    VUCHARIDX **unicode_map = &font->unicode_map;
    *glyphs = (VUFNTCHAR *)((u32)*glyphs - (u32)font);
    *unicode_map = (VUCHARIDX *)((u32)*unicode_map - (u32)font);
    NuFileWrite(file, font, font->size);
    *glyphs = (VUFNTCHAR *)((u32)*glyphs + (u32)font);
    *unicode_map = (VUCHARIDX *)((u32)*unicode_map + (u32)font);
    NuFileClose(file);
  }

  sprintf(text, "%s.htm", path);
  file = NuFileOpen(text, 1);
  if (file != 0) {
    sprintf(text, "<HTML><BODY><font face = courier><H2>Font name: %s</H2>\n",
            path);
    NuFileWrite(file, text, strlen(text));
    sprintf(text, "<P>Internal char list: (%d entries)\n<P>\n",
            font->glyph_count);
    NuFileWrite(file, text, strlen(text));
    for (i = 0; i < font->glyph_count; i++) {
      sprintf(text, "%.3d ('%c'): u=%.3d v=%.3d w=%.3d<BR>\n", i,
              (u8)(i < 32 ? 1 : i), (i32)(font->glyphs[i].x),
              (i32)(font->glyphs[i].y), (i32)(font->glyphs[i].width));
      NuFileWrite(file, text, strlen(text));
    }
    sprintf(text, "<P>Lookup table:\n<P>\n");
    NuFileWrite(file, text, strlen(text));
    for (i = 0; i < font->unicode_count; i++) {
      sprintf(text, "%.4d ('%c'): char=%.3d<BR>\n",
              font->unicode_map[i].unicode, (u8)font->unicode_map[i].unicode,
              font->unicode_map[i].index);
      NuFileWrite(file, text, strlen(text));
    }
    sprintf(text, "<P></BODY></HTML>");
    NuFileWrite(file, text, strlen(text));
    NuFileClose(file);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710d20
void NuQFntWriteUniversalFont(char *path, VUFNT *font, char *texture_path) {
  char filename[256];
  char buffer[1024];
  int file;
  int texture_file;
  i32 remaining;
  i32 size;
  sprintf(filename, "%s.ufn", path);
  file = NuFileOpen(filename, 1);
  texture_file = NuFileOpen(texture_path, 0);
  if (file != 0 && texture_file != 0) {
    VUFNTCHAR **glyphs = &font->glyphs;
    VUCHARIDX **unicode_map = &font->unicode_map;
    *glyphs = (VUFNTCHAR *)((u32)*glyphs - (u32)font);
    *unicode_map = (VUCHARIDX *)((u32)*unicode_map - (u32)font);
    NuFileWrite(file, font, font->size);
    *glyphs = (VUFNTCHAR *)((u32)*glyphs + (u32)font);
    *unicode_map = (VUCHARIDX *)((u32)*unicode_map + (u32)font);
    remaining = NuFileOpenSize(texture_file);
    while (remaining != 0) {
      size =
          NuFileRead(texture_file, buffer, remaining < 1024 ? remaining : 1024);
      NuFileWrite(file, buffer, size);
      remaining -= size;
    }
    NuFileClose(texture_file);
    NuFileClose(file);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710e10
void NuQFntSet2d(VUFNT *font) {
  NuQFntPushPrintMode(NUQFNT_MODE_2D);
  NuQFntSet(font);
  NuQFntPopPrintMode();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710e80
extern "C" void NuQFntSetScale2d(VUFNT *font, f32 x_scale, f32 y_scale) {
  NuQFntPushPrintMode(NUQFNT_MODE_2D);
  NuQFntSetScale(font, x_scale, y_scale);
  NuQFntPopPrintMode();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710f10
void NuQFntSetColour2d(VUFNT *font, u32 colour) {
  NuQFntPushPrintMode(NUQFNT_MODE_2D);
  NuQFntSetColour(font, colour);
  NuQFntPopPrintMode();
}

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h

void NuQFntSetMtx(VUFNT *font, NUMTX *mtx);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710f80
void NuQFntSetMtx2d(VUFNT *font, NUMTX *matrix) {
  NuQFntPushPrintMode(NUQFNT_MODE_2D);
  NuQFntSetMtx(font, matrix);
  NuQFntPopPrintMode();
}

// TCS layout, from saga-pc nu2api/numath/nurand.h
typedef struct nunrand_s { // size 0x4
  i32 value;               // 0x0
} NURAND;

nunrand_s texanim_rand;

static u32 nta_sig_on = 0;

static u32 nta_sig_off = 0;

static u32 nta_sig_old = 0;

static i32 xdeflabtabcnt = 0;

// GLOBAL: LEGOBATMAN 0x029f3f50
static PC_TEXTURE_ANIM_LIST *ntal_free = 0;

static PC_TEXTURE_ANIM_LIST TextureAnimationListBuffer[64] = {0};

// GLOBAL: LEGOBATMAN 0x029f3f48
static TEXTURE_ANIM_PROGRAM *GHGTextureProgramsPC = 0;

typedef struct PC_TEXTURE_ANIM_ENV { // size 0xec
  void *program;                     // 0x00
  i32 instruction_index;             // 0x04
  i32 loop_counts[16];               // 0x08
  i32 loop_starts[16];               // 0x48
  i32 loop_depth;                    // 0x88
  i32 return_stack[16];              // 0x8c
  i32 call_depth;                    // 0xcc
  i32 wait_base;                     // 0xd0
  i32 wait_random;                   // 0xd4
  i32 wait_remaining;                // 0xd8
  struct numtl_s *material;          // 0xdc
  u16 *texture_ids;                  // 0xe0
  i32 texture_index;                 // 0xe4
  u32 flags;                         // 0xe8
} PC_TEXTURE_ANIM_ENV;

// FUNCTION: LEGOBATMAN 0x00710ff0
void Unk_00710ff0(void) {}

// FUNCTION: LEGOBATMAN 0x00711000
void Unk_00711000(void) {}

// FUNCTION: LEGOBATMAN 0x00711010
u8 Unk_00711010(void) { return 32; }

// FUNCTION: LEGOBATMAN 0x00711020
u8 Unk_00711020(void) { return 32; }

// FUNCTION: LEGOBATMAN 0x00711030
void Unk_00711030(void) {}

// FUNCTION: LEGOBATMAN 0x00711040
void Unk_00711040(void) {}

// FUNCTION: LEGOBATMAN 0x00711050
void Unk_00711050(void) {}

// FUNCTION: LEGOBATMAN 0x00711060
i32 Unk_00711060(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711070
i32 Unk_00711070(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711080
i32 Unk_00711080(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711090
void Unk_00711090(i32) {}

// FUNCTION: LEGOBATMAN 0x007110a0
void Unk_007110a0(void) {}

// FUNCTION: LEGOBATMAN 0x007110b0
i32 Unk_007110b0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x007110c0
void Unk_007110c0(void) {}

// FUNCTION: LEGOBATMAN 0x007110d0
void Unk_007110d0(void) {}

// FUNCTION: LEGOBATMAN 0x007110e0
void Unk_007110e0(void) {}

// FUNCTION: LEGOBATMAN 0x007110f0
void Unk_007110f0(void) {}

// FUNCTION: LEGOBATMAN 0x00711100
i32 Unk_00711100(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711110
i32 Unk_00711110(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711120
i32 Unk_00711120(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711130
i32 Unk_00711130(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711140
i32 Unk_00711140(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711150
void Unk_00711150(void) {}

// FUNCTION: LEGOBATMAN 0x00711160
void Unk_00711160(void) {}

// FUNCTION: LEGOBATMAN 0x00711170
i32 Unk_00711170(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00711180
void Unk_00711180(void) {}

// FUNCTION: LEGOBATMAN 0x00711190
void Unk_00711190(void) {}

// FUNCTION: LEGOBATMAN 0x007111a0
i32 Unk_007111a0(void) { return 0; }

// GLOBAL: LEGOBATMAN 0x009a6ddc
extern i32 nutexanm_critical_section;

// FUNCTION: LEGOBATMAN 0x007111b0
void Unk_007111b0(void) {
  nutexanm_critical_section = NuThreadCreateCriticalSection();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007111c0
void NuTexAnimProgSysInit(void) {
  i32 i;
  GHGTextureProgramsPC = NULL;
  for (i = 0; i < 63; i++) {
    TextureAnimationListBuffer[i].next = &TextureAnimationListBuffer[i + 1];
  }
  TextureAnimationListBuffer[63].next = NULL;
  ntal_free = TextureAnimationListBuffer;
  ntal_first = NULL;
  xdeflabtabcnt = 0;
  nta_sig_old = 0;
  nta_sig_off = 0;
  nta_sig_on = 0;
  texanim_rand.value = 0;
}

// FUNCTION: LEGOBATMAN 0x00711220
void Unk_00711220(void) { GHGTextureProgramsPC = 0; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711230
TEXTURE_ANIM_PROGRAM *NuTexAnimProgFind(const char *name) {
  TEXTURE_ANIM_PROGRAM *program;
  for (program = GHGTextureProgramsPC; program != NULL;
       program = program->next) {
    if (NuStrICmp(name, program->name) == 0) {
      break;
    }
  }
  return program;
}

// FUNCTION: LEGOBATMAN 0x00711260
void _NuTexAnimProgDestroy(TEXTURE_ANIM_PROGRAM *program) {
  if (program->previous != NULL) {
    program->previous->next = program->next;
  } else {
    GHGTextureProgramsPC = program->next;
  }
  if (program->next != NULL) {
    program->next->previous = program->previous;
  }
  if ((program->flags & 1) != 0) {
    NuMemFreeFn(program,
                "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\"
                "nutexanm_gen.cpp",
                353);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007112b0
extern "C" void NuTexAnimProgInit(TEXTURE_ANIM_PROGRAM *program) {
  i32 i;
  if (program == NULL) {
    return;
  }
  for (i = 0; i < 32; ++i) {
    program->off_signal[i] = -1;
    program->on_signal[i] = -1;
  }
  program->instruction_count = 0;
  program->on_mask = 0;
  program->off_mask = 0;
  program->name[0] = 0;
  program->label_count = 0;
  program->flags &= ~1;
  program->mask = 1;
}

#define TEXANIM_OP_XREF 17

#define TEXANIM_OP_END 16

#define TEXANIM_OP_UNTILTEX 15

#define TEXANIM_OP_REPEND 14

#define TEXANIM_OP_REPEAT 13

#define TEXANIM_OP_RET 12

#define TEXANIM_OP_BTEX 11

#define TEXANIM_OP_GOSUB 10

#define TEXANIM_OP_GOTO 9

#define TEXANIM_OP_RATE 7

#define TEXANIM_OP_WAIT 4

#define TEXANIM_OP_TEXADJR 3

#define TEXANIM_OP_TEXADJ 2

#define TEXANIM_OP_TEXR 1

#define TEXANIM_OP_TEX 0

static i32 TextureAnimationLabelOffsetsPrivate[64] = {0};

// TCS layout, from saga-pc nu2api/nufile/nufile.h
typedef i32 NUFILE;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711320
TEXTURE_ANIM_PROGRAM *NuTexAnimProgCreate(VARIPTR *buffer, i32 extra_bytes,
                                          const char *name) {
  TEXTURE_ANIM_PROGRAM *program;
  if (buffer != NULL) {
    program = (TEXTURE_ANIM_PROGRAM *)buffer->addr;
    buffer->addr += sizeof(*program) + extra_bytes;
  } else {
    program = (TEXTURE_ANIM_PROGRAM *)NuMemAllocFn(
        sizeof(*program) + extra_bytes,
        "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\"
        "nutexanm_gen.cpp",
        402);
  }
  if (program != NULL) {
    NuTexAnimProgInit(program);
    if (buffer == NULL) {
      program->flags |= 1;
    }
    if (name != NULL) {
      NuStrCpy(program->name, name);
    }
  }
  return program;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711390
void NuTexAnimProgWrite(char *path, TEXTURE_ANIM_PROGRAM *program) {
  NUFILE file = NuFileOpen(path, 1);
  if (file != 0) {
    NuFileWrite(file, program,
                sizeof(*program) + program->instruction_count * 2);
    NuFileClose(file);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007113d0
TEXTURE_ANIM_PROGRAM *NuTexAnimProgRead(VARIPTR *buffer, char *path) {
  TEXTURE_ANIM_PROGRAM *program = NULL;
  TEXTURE_ANIM_PROGRAM *head;
  NUFILE file = NuFileOpen(path, 0);
  if (file != 0) {
    u32 size = NuFileOpenSize(file);
    if (buffer != NULL) {
      buffer->addr = (buffer->addr + 3) & ~3u;
      program = (TEXTURE_ANIM_PROGRAM *)buffer->addr;
      buffer->addr += size;
    } else {
      program = (TEXTURE_ANIM_PROGRAM *)NuMemAllocFn(
          size,
          "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\"
          "nutexanm_gen.cpp",
          460);
    }
    NuFileRead(file, program, size);
    NuFileClose(file);
    head = GHGTextureProgramsPC;
    program->next = head;
    if (head != NULL) {
      head->previous = program;
    }
    program->previous = NULL;
    GHGTextureProgramsPC = program;
    if (buffer != NULL) {
      program->flags &= ~1;
    } else {
      program->flags |= 1;
    }
  }
  return program;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711480
extern "C" void NuTexAnimProgAssembleEnd(TEXTURE_ANIM_PROGRAM *program) {
  i16 index = 0;
  while (index < program->instruction_count) {
    switch (program->instructions[index]) {
    case TEXANIM_OP_TEX:
      index += 2;
      break;
    case TEXANIM_OP_TEXR:
      index += 2;
      break;
    case TEXANIM_OP_TEXADJ:
      index += 4;
      break;
    case TEXANIM_OP_TEXADJR:
      index += 5;
      break;
    case TEXANIM_OP_WAIT:
      index += 3;
      break;
    case TEXANIM_OP_RATE:
      index += 3;
      break;
    case TEXANIM_OP_GOTO:
      program->instructions[index + 1] = (i16)
          TextureAnimationLabelOffsetsPrivate[program->instructions[index + 1]];
      index += 2;
      break;
    case TEXANIM_OP_GOSUB:
      program->instructions[index + 1] = (i16)
          TextureAnimationLabelOffsetsPrivate[program->instructions[index + 1]];
      index += 2;
      break;
    case TEXANIM_OP_BTEX:
      program->instructions[index + 3] = (i16)
          TextureAnimationLabelOffsetsPrivate[program->instructions[index + 3]];
      index += 4;
      break;
    case TEXANIM_OP_RET:
      ++index;
      break;
    case TEXANIM_OP_REPEAT:
      index += 3;
      break;
    case TEXANIM_OP_REPEND:
      ++index;
      break;
    case TEXANIM_OP_UNTILTEX:
      index += 3;
      break;
    case TEXANIM_OP_END:
      ++index;
      break;
    case TEXANIM_OP_XREF:
      index += 2;
      break;
    }
  }
}

// TCS PC_TEXTURE_ANIM_ENV: only the flags are used here.

// FUNCTION: LEGOBATMAN 0x00711550
void _NuTexAnimEnvDestroy(PC_TEXTURE_ANIM_ENV *environment) {
  if ((environment->flags & 1) != 0) {
    NuMemFreeFn(environment,
                "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\"
                "nutexanm_gen.cpp",
                536);
  }
}

// nu2api/nu3d/nu3d_includes.cpp: certain range 0x00711580..0x00712030.
// Texture-animation script compiler: tokens from a NuParse stream become
// 16-bit opcodes in a program block.


#include "../nucore/common.h"
#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../nucore/nuthread.h"
#include "../nufile/nufpar.h"
#include "../numath/nufloat.h"
#include "../numath/nutrig.h"
#include "../numath/nuvec4_state.h"
#include "nu3d_types.h"
#include <string.h>

#include "../../batman/pcsettings.h"
#include "../nucore/numem_unk_api.h"
#include "../nucore/nupad_gen_api.h"
#include "../nufile/nufpar_com_unk_api.h"
#include "../nufile/nufpar_unk_api.h"
#include "../numath/nutrig_gen_api.h"
#include "../numath/nuvec4_unk_api.h"
#include "../numath/nuvec_unk_api.h"
#include "nuinstsurfgeom_gen_api.h"
#include "numainfilter_gen_unk_api.h"
#include "nurndrstat.h"
#include "nutex.h"
#include "unk_006f3b70_api.h"
#include "unk_006f3b70_vars.h"

// Not yet named (nupad_gen.cpp / numemblk_gen.cpp ranges).
// An empty inline function in TT.s build (0x006fceb0 is a lone `ret`): the
// compiler knows it clobbers nothing, so callers keep values in ecx across it.
static void NuErrorUnk006fceb0(...) {}

struct NuParse {
  unsigned char pad0[0x910];
  char *token;
  unsigned char pad1[0x91c - 0x914];
  int line;
};


struct NuTexAnm {
  int f0;
  int f4;
  unsigned char pad0[0x88 - 8];
  int f88;
  unsigned char pad1[0xcc - 0x8c];
  int fcc;
  int fd0;
  int fd4;
  int fd8;
  int fdc;
  int fe0;
  int fe4;
  int flags;
};

// GLOBAL: LEGOBATMAN 0x029f1888
TEXTURE_ANIM_PROGRAM *g_texAnmProg;
// GLOBAL: LEGOBATMAN 0x029f2d98
u32 g_unk029f2d98;
i32 NuLgtArcLaserFrame;
// GLOBAL: LEGOBATMAN 0x029f2d9c
u32 g_unk029f2d9c;
// GLOBAL: LEGOBATMAN 0x029f2da0
NUMTX VisibilityPrimaryAbsoluteMatrix;
// GLOBAL: LEGOBATMAN 0x029f2e4c
i16 NuPortalCameraRoom;
// GLOBAL: LEGOBATMAN 0x029edc70
int g_texAnmNumNames;
// GLOBAL: LEGOBATMAN 0x029f2e50
char g_texAnmNames[0x40][0x15];
// GLOBAL: LEGOBATMAN 0x029f3414
f32 zy;
// GLOBAL: LEGOBATMAN 0x029f3d18
variptr_u *NuDisplayListStreamCursor;
// GLOBAL: LEGOBATMAN 0x029f3d90
i32 g_unk029f3d90;
i32 NuPostEffectsRan;
u8 NuPostLastFrameEffect;
// GLOBAL: LEGOBATMAN 0x029f3e01
u8 ForcePlayEndFrame;
// GLOBAL: LEGOBATMAN 0x029f3e02
unsigned char ForceEulerToQuat;
// GLOBAL: LEGOBATMAN 0x029f3e03
u8 g_unk029f3e03;
// GLOBAL: LEGOBATMAN 0x029f3e28
u32 g_unk029f3e28;
// GLOBAL: LEGOBATMAN 0x029f3e30
nushaderprogram_s *g_unk029f3e30;
// GLOBAL: LEGOBATMAN 0x029f3e34
nushaderprogram_s *g_unk029f3e34;
// GLOBAL: LEGOBATMAN 0x029f3e38
nushaderprogram_s *g_unk029f3e38;
// GLOBAL: LEGOBATMAN 0x029f3e3c
i32 g_unk029f3e3c;
// GLOBAL: LEGOBATMAN 0x029f3e40
nushaderprogram_s *g_unk029f3e40;
// GLOBAL: LEGOBATMAN 0x029f3e44
nushaderprogram_s *g_unk029f3e44;
// GLOBAL: LEGOBATMAN 0x029f3e4c
nushaderprogram_s *g_unk029f3e4c;
// GLOBAL: LEGOBATMAN 0x029f3e50
nushaderprogram_s *g_unk029f3e50;
// GLOBAL: LEGOBATMAN 0x029f3e54
nushaderprogram_s *g_unk029f3e54;
// GLOBAL: LEGOBATMAN 0x029f3e60
struct numtl_s *g_unk029f3e60;
// GLOBAL: LEGOBATMAN 0x029f3e64
struct numtl_s *g_unk029f3e64;
// GLOBAL: LEGOBATMAN 0x029f3e68
struct numtl_s *g_unk029f3e68;
// GLOBAL: LEGOBATMAN 0x029f3e6c
struct numtl_s *g_unk029f3e6c;
// GLOBAL: LEGOBATMAN 0x029f3e70
nushaderprogram_s *g_unk029f3e70;
// GLOBAL: LEGOBATMAN 0x029f3e74
nushaderprogram_s *g_unk029f3e74;
// GLOBAL: LEGOBATMAN 0x029f3e78
nushaderprogram_s *g_unk029f3e78;
// GLOBAL: LEGOBATMAN 0x029f3e7c
nushaderprogram_s *g_unk029f3e7c;
// GLOBAL: LEGOBATMAN 0x029f3e80
nushaderprogram_s *g_unk029f3e80;
// GLOBAL: LEGOBATMAN 0x029f3e84
nushaderprogram_s *g_unk029f3e84;
// GLOBAL: LEGOBATMAN 0x029f3e88
nushaderprogram_s *g_unk029f3e88;
// GLOBAL: LEGOBATMAN 0x029f3e90
nushaderprogram_s *g_unk029f3e90;
// GLOBAL: LEGOBATMAN 0x029f3e94
nushaderprogram_s *g_unk029f3e94;
// GLOBAL: LEGOBATMAN 0x029f3e98
i32 g_unk029f3e98;
// GLOBAL: LEGOBATMAN 0x029f3ec0
i32 g_unk029f3ec0;
// GLOBAL: LEGOBATMAN 0x029f3ec8
i32 g_unk029f3ec8;
// GLOBAL: LEGOBATMAN 0x029f3ed0
void *g_nuInstSurfGeomUnk029f3ed0;
// GLOBAL: LEGOBATMAN 0x029f3ed4
i32 g_unk029f3ed4;
// GLOBAL: LEGOBATMAN 0x029f3edc
void *g_nuInstSurfGeomUnk029f3edc;
i32 NuAnimDataBitCountInitialized;
// GLOBAL: LEGOBATMAN 0x029f3ee0
i32 g_unk029f3ee0;
// GLOBAL: LEGOBATMAN 0x029f3ee4
f32 nu2api_paused;
// GLOBAL: LEGOBATMAN 0x029f3ee8
i32 MaxAnimJoints;
// GLOBAL: LEGOBATMAN 0x029f3f00
int NumQuatPushes;
// GLOBAL: LEGOBATMAN 0x029f3f04
i32 special_debug;
// GLOBAL: LEGOBATMAN 0x029f3f10
unsigned int nuspecial_draw_state;
f32 qfnt_offscale_y;
// GLOBAL: LEGOBATMAN 0x029f3f28
f32 g_unk029f3f28;
f32 nuqfnt_space_width;
// GLOBAL: LEGOBATMAN 0x029f3f30
vufnt_s *system_qfont;
i32 nuqfnt_cs_mode;
// GLOBAL: LEGOBATMAN 0x029f3f34
i32 g_unk029f3f34;
// GLOBAL: LEGOBATMAN 0x029f3f3c
i32 NuQFntCSModeStackIndex;
// GLOBAL: LEGOBATMAN 0x029de428
char g_texAnmVars[0x100][0x15];

// Line number of the allocation in TT's file is 564; it is an immediate.
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711580
NuTexAnm *NuTexAnimEnvCreate(int *heap, int p2, int p3, int p4) {
  NuTexAnm *anm;
  if (heap != NULL) {
    *heap = (*heap + 3) & ~3u;
    anm = (NuTexAnm *)*heap;
    *heap += sizeof(NuTexAnm);
  } else {
    anm = (NuTexAnm *)NuMemAllocFn(sizeof(NuTexAnm), __FILE__, 564);
  }
  if (anm != NULL) {
    anm->f0 = p4;
    anm->f4 = 0;
    anm->f88 = 0;
    anm->fcc = 0;
    anm->fd0 = 0;
    anm->fd4 = 0;
    anm->fd8 = 0;
    anm->fdc = p2;
    anm->fe0 = p3;
    anm->fe4 = 0;
    if (heap != NULL) {
      anm->flags &= ~1u;
    } else {
      anm->flags |= 1;
    }
  }
  return anm;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711620
void NuTexAnimEnvReset(NuTexAnm *anm) {
  if (anm != NULL) {
    anm->f4 = 0;
    anm->f88 = 0;
    anm->fcc = 0;
    anm->fd0 = 0;
    anm->fd4 = 0;
    anm->fd8 = 0;
    anm->fe4 = 0;
  }
}

// The condition is the operator index ParGetCC returns.
// FUNCTION: LEGOBATMAN 0x00711660
static i32 EvalVars(i32 condition, i32 texture, i32 value) {
  switch (condition) {
  case 0:
    if (texture == value) {
      return 1;
    }
    break;
  case 1:
    if (texture < value) {
      return 1;
    }
    break;
  case 2:
    if (texture > value) {
      return 1;
    }
    break;
  case 3:
    if (texture <= value) {
      return 1;
    }
    break;
  case 4:
    if (texture >= value) {
      return 1;
    }
    break;
  case 5:
    if (texture != value) {
      return 1;
    }
    break;
  }
  return 0;
}

// Keeps EvalVars alive and static until its callers
// (0x007126c0, 0x007127b0) are in this file.
i32 Unk_InlineUser_00711660(const i16 *code, const i32 *reg) {
  i32 n = 0;
  if (EvalVars(code[0], *reg, code[1])) {
    n++;
  }
  if (EvalVars(code[2], *reg, code[3])) {
    n++;
  }
  return n;
}

// 0 '=', 1 '<', 2 '>', 3 '<=', 4 '>=', 5 '!=' or '<>'.
// FUNCTION: LEGOBATMAN 0x007116d0
static int ParGetCC(NuParse *p) {
  char *t;
  NuFParGetWord((nufpar_s *)p);
  t = p->token;
  switch (t[0]) {
  case '<':
    switch (t[1]) {
    case '=':
      return 3;
    case '>':
      goto not_equal;
    }
    return 1;
  case '>':
    return t[1] == '=' ? 4 : 2;
  case '!':
  not_equal:
    return 5;
  case '=':
    return 0;
  default:
    NuErrorUnk006fceb0(t, p->line);
    return 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00711770
int LabTabFind(char *name) {
  int i;
  if (strlen(name) >= 0x15)
    name[0x14] = 0;
  for (i = 0; i < g_texAnmNumNames; i++) {
    if (NuStrICmp(g_texAnmNames[i], name) == 0)
      return i;
  }
  if (g_texAnmNumNames >= 0x40)
    NuErrorUnk006fceb0();
  NuStrCpy(g_texAnmNames[g_texAnmNumNames++], name);
  return g_texAnmNumNames - 1;
}

// FUNCTION: LEGOBATMAN 0x00711800
int XDefLabTabFind(char *name) {
  int i;
  if (strlen(name) >= 0x15)
    name[0x14] = 0;
  for (i = 0; i < xdeflabtabcnt; i++) {
    if (NuStrICmp(g_texAnmVars[i], name) == 0)
      return i;
  }
  if (xdeflabtabcnt >= 0x100)
    NuErrorUnk006fceb0();
  NuStrCpy(g_texAnmVars[xdeflabtabcnt++], name);
  return xdeflabtabcnt - 1;
}

// FUNCTION: LEGOBATMAN 0x00711890
void pftaScriptMask(NuParse *p) {
  g_texAnmProg->mask = (unsigned short)NuFParGetInt((nufpar_s *)p);
}

// FUNCTION: LEGOBATMAN 0x007118b0
void pftaTex(NuParse *p) {
  int a = NuFParGetInt((nufpar_s *)p);
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 0;
  prog->instructions[prog->instruction_count++] = (short)a;
}

// FUNCTION: LEGOBATMAN 0x00711900
void pftaTexR(NuParse *p) {
  int a = NuFParGetInt((nufpar_s *)p);
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 1;
  prog->instructions[prog->instruction_count++] = (short)a;
}

// FUNCTION: LEGOBATMAN 0x00711950
void pftaTexAdj(NuParse *p) {
  int a = NuFParGetInt((nufpar_s *)p);
  int b = NuFParGetInt((nufpar_s *)p);
  int c = NuFParGetInt((nufpar_s *)p);
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 2;
  prog->instructions[prog->instruction_count++] = (short)a;
  prog->instructions[prog->instruction_count++] = (short)b;
  prog->instructions[prog->instruction_count++] = (short)c;
}

// FUNCTION: LEGOBATMAN 0x007119f0
void pftaTexAdjR(NuParse *p) {
  int a = NuFParGetInt((nufpar_s *)p);
  int b = NuFParGetInt((nufpar_s *)p);
  int c = NuFParGetInt((nufpar_s *)p);
  int d = NuFParGetInt((nufpar_s *)p);
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 3;
  prog->instructions[prog->instruction_count++] = (short)a;
  prog->instructions[prog->instruction_count++] = (short)b;
  prog->instructions[prog->instruction_count++] = (short)c;
  prog->instructions[prog->instruction_count++] = (short)d;
}

// FUNCTION: LEGOBATMAN 0x00711ab0
void pftaWait(NuParse *p) {
  int a = NuFParGetInt((nufpar_s *)p);
  int b = NuFParGetInt((nufpar_s *)p);
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 4;
  prog->instructions[prog->instruction_count++] = (short)(int)(a * (1.0f / 60.0f) * 4096.0f);
  prog->instructions[prog->instruction_count++] = (short)(int)(b * (1.0f / 60.0f) * 4096.0f);
}

// FUNCTION: LEGOBATMAN 0x00711b50
void pftaRate(NuParse *p) {
  int a = NuFParGetInt((nufpar_s *)p);
  int b = NuFParGetInt((nufpar_s *)p);
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 7;
  prog->instructions[prog->instruction_count++] = (short)(int)(a * (1.0f / 60.0f) * 4096.0f);
  prog->instructions[prog->instruction_count++] = (short)(int)(b * (1.0f / 60.0f) * 4096.0f);
}

// FUNCTION: LEGOBATMAN 0x00711bf0
void pftaOn(NuParse *p) {
  int signal = NuFParGetInt((nufpar_s *)p);
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->on_signal[signal] = prog->instruction_count;
  prog->on_mask |= 1 << signal;
}

// FUNCTION: LEGOBATMAN 0x00711c20
void pftaOff(NuParse *p) {
  int signal = NuFParGetInt((nufpar_s *)p);
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->off_signal[signal] = prog->instruction_count;
  prog->off_mask |= 1 << signal;
}

// FUNCTION: LEGOBATMAN 0x00711c60
void pftaLabel(NuParse *p) {
  int name;
  NuFParGetWord((nufpar_s *)p);
  name = LabTabFind(p->token);
  TextureAnimationLabelOffsetsPrivate[name] = g_texAnmProg->instruction_count;
}

// FUNCTION: LEGOBATMAN 0x00711c90
void pftaXDef(NuParse *p) {
  int var;
  TEXTURE_ANIM_PROGRAM *prog;
  NuFParGetWord((nufpar_s *)p);
  var = XDefLabTabFind(p->token);
  prog = g_texAnmProg;
  prog->label_ids[prog->label_count] = (short)var;
  prog->label_offsets[prog->label_count] = prog->instruction_count;
  prog->label_count++;
}

// FUNCTION: LEGOBATMAN 0x00711ce0
void pftaGoto(NuParse *p) {
  int name;
  TEXTURE_ANIM_PROGRAM *prog;
  NuFParGetWord((nufpar_s *)p);
  name = LabTabFind(p->token);
  prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 9;
  prog->instructions[prog->instruction_count++] = (short)name;
}

// FUNCTION: LEGOBATMAN 0x00711d40
void pftaXRef(NuParse *p) {
  int var;
  TEXTURE_ANIM_PROGRAM *prog;
  NuFParGetWord((nufpar_s *)p);
  var = XDefLabTabFind(p->token);
  prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 0x11;
  prog->instructions[prog->instruction_count++] = (short)var;
}

// FUNCTION: LEGOBATMAN 0x00711da0
void pftaBtex(NuParse *p) {
  int op = ParGetCC(p);
  int value = NuFParGetInt((nufpar_s *)p);
  int name;
  NuFParGetWord((nufpar_s *)p);
  name = LabTabFind(p->token);
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 0xb;
  prog->instructions[prog->instruction_count++] = (short)op;
  prog->instructions[prog->instruction_count++] = (short)value;
  prog->instructions[prog->instruction_count++] = (short)name;
}

// FUNCTION: LEGOBATMAN 0x00711e40
void pftaGosub(NuParse *p) {
  int name;
  TEXTURE_ANIM_PROGRAM *prog;
  NuFParGetWord((nufpar_s *)p);
  name = LabTabFind(p->token);
  prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 0xa;
  prog->instructions[prog->instruction_count++] = (short)name;
}

// FUNCTION: LEGOBATMAN 0x00711ea0
void pftaRet(NuParse *p) {
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 0xc;
}

// FUNCTION: LEGOBATMAN 0x00711ec0
void pftaRepeat(NuParse *p) {
  int count = NuFParGetInt((nufpar_s *)p);
  if (count == 0)
    count = 0x7fffffff;
  int b = NuFParGetInt((nufpar_s *)p);
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 0xd;
  prog->instructions[prog->instruction_count++] = (short)count;
  prog->instructions[prog->instruction_count++] = (short)b;
}

// FUNCTION: LEGOBATMAN 0x00711f40
void pftaRepend(NuParse *p) {
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 0xe;
}

// FUNCTION: LEGOBATMAN 0x00711f60
void pftaUntiltex(NuParse *p) {
  int op = ParGetCC(p);
  int value = NuFParGetInt((nufpar_s *)p);
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 0xf;
  prog->instructions[prog->instruction_count++] = (short)op;
  prog->instructions[prog->instruction_count++] = (short)value;
}

// FUNCTION: LEGOBATMAN 0x00711fd0
void pftaEnd(NuParse *p) {
  TEXTURE_ANIM_PROGRAM *prog = g_texAnmProg;
  prog->instructions[prog->instruction_count++] = 0x10;
}

// FUNCTION: LEGOBATMAN 0x00711ff0
void pftaScriptname(NuParse *p) {
  char *dst;
  NuFParGetWord((nufpar_s *)p);
  dst = g_texAnmProg->name;
  p->token[0x20] = 0;
  strcpy(dst, p->token);
}

// Not yet named (nufpar / numemblk ranges); saga names in comments.

// GLOBAL: LEGOBATMAN 0x009a6de0
nufpcomjmp_s g_texAnmComTab[22] = {{"scriptmask", (void (*)(NUFPAR *))pftaScriptMask}, {"tex", (void (*)(NUFPAR *))pftaTex}, {"texr", (void (*)(NUFPAR *))pftaTexR}, {"texadj", (void (*)(NUFPAR *))pftaTexAdj}, {"texadjr", (void (*)(NUFPAR *))pftaTexAdjR}, {"wait", (void (*)(NUFPAR *))pftaWait}, {"rate", (void (*)(NUFPAR *))pftaRate}, {"on", (void (*)(NUFPAR *))pftaOn}, {"off", (void (*)(NUFPAR *))pftaOff}, {"label", (void (*)(NUFPAR *))pftaLabel}, {"goto", (void (*)(NUFPAR *))pftaGoto}, {"btex", (void (*)(NUFPAR *))pftaBtex}, {"gosub", (void (*)(NUFPAR *))pftaGosub}, {"ret", (void (*)(NUFPAR *))pftaRet}, {"repeat", (void (*)(NUFPAR *))pftaRepeat}, {"repend", (void (*)(NUFPAR *))pftaRepend}, {"untiltex", (void (*)(NUFPAR *))pftaUntiltex}, {"end", (void (*)(NUFPAR *))pftaEnd}, {"scriptname", (void (*)(NUFPAR *))pftaScriptname}, {"xdef", (void (*)(NUFPAR *))pftaXDef}, {"xref", (void (*)(NUFPAR *))pftaXRef}};

// FUNCTION: LEGOBATMAN 0x00712030
TEXTURE_ANIM_PROGRAM *NuTexAnimProgParseFile(int file, VARIPTR *buffer, VARIPTR end,
                                     int p4) {
  TEXTURE_ANIM_PROGRAM *prog;
  TEXTURE_ANIM_PROGRAM *head;
  NuParse *p;
  i32 len;
  TEXTURE_ANIM_PROGRAM *result;
  if (buffer != NULL) {
    prog = (TEXTURE_ANIM_PROGRAM *)((buffer->addr + 3) & ~3u);
  } else {
    prog = (TEXTURE_ANIM_PROGRAM *)NuMemAllocFn(
        1024,
        "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\nutexanm_gen."
        "cpp",
        978);
    end.addr = (u32)prog + 1023;
  }
  memset(g_texAnmNames, 0, sizeof(g_texAnmNames));
  g_texAnmNumNames = 0;
  result = NULL;
  p = (NuParse *)NuFParOpen(file);
  if (p != NULL) {
    NuFParPushCom((nufpar_s *)p, g_texAnmComTab);
    if ((u32)(prog + 1) >= end.addr) {
      NuErrorUnk006fceb0();
    }
    NuTexAnimProgInit(prog);
    g_texAnmProg = prog;
    while (NuFParGetLine((nufpar_s *)p) != 0) {
      len = NuFParGetWord((nufpar_s *)p);
      if (len != 0 && NuFParInterpretWord((nufpar_s *)p) == 0 &&
          p->token[0] != 0 && p->token[len - 1] == ':') {
        i32 label;
        p->token[len - 1] = 0;
        label = LabTabFind(p->token);
        TextureAnimationLabelOffsetsPrivate[label] = g_texAnmProg->instruction_count;
      }
      if ((u32)(prog->instructions + prog->instruction_count) >= end.addr) {
        NuErrorUnk006fceb0();
      }
    }
    if (buffer != NULL) {
      buffer->addr = (u32)(prog->instructions + prog->instruction_count);
    }
    NuFParClose((nufpar_s *)p);
    NuTexAnimProgAssembleEnd(prog);
    head = GHGTextureProgramsPC;
    prog->next = head;
    if (head != NULL) {
      head->previous = prog;
    }
    prog->previous = NULL;
    GHGTextureProgramsPC = prog;
    result = prog;
  }
  return result;
}

void RndrStateSetReflection(i32 reflection);

// GLOBAL: LEGOBATMAN 0x029f3f20
i32 g_nuRndrUnk029f3f20;
// GLOBAL: LEGOBATMAN 0x029f3f24
f32 qfnt_offscale_x;

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h
struct TEXTURE_ANIMATION {          // size 0x20
  TEXTURE_ANIMATION *next;          // 0x00
  TEXTURE_ANIMATION *previous;      // 0x04
  u16 *texture_ids;                 // 0x08
  i16 texture_count;                // 0x0c
  u8 flags;                         // 0x0e
  u8 reserved_0f;                   // 0x0f
  struct numtl_s *material;         // 0x10
  PC_TEXTURE_ANIM_ENV *environment; // 0x14
  char *name;                       // 0x18
  char *program_name;               // 0x1c
};




u16 script_mask = 65535;

static u16 nta_script_mask = 0;

static i32 nta_iframetime = 0;

// FUNCTION: LEGOBATMAN 0x007121a0
extern "C" TEXTURE_ANIM_PROGRAM *NuTexAnimProgReadScript(char *path, VARIPTR *buffer,
                                                 VARIPTR end, i32 fps) {
  TEXTURE_ANIM_PROGRAM *program = 0;
  int file = NuFileOpen(path, 0);
  if (file != 0) {
    program = NuTexAnimProgParseFile(file, buffer, end, fps);
    NuFileClose(file);
  }
  return program;
}

void *NuFilePakLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                    i32 alignment);
i32 NuFilePakGetItem(void *hdr_ptr, char *item_name);
i32 NuFilePakGetItemInfo(void *hdr_ptr, i32 item_handle, void **addr,
                         i32 *size);
int NuMemFileOpen(void *buf, int buf_size, int mode);
char *NuStrRChr(char *s, char c);
struct NuPadUnk006dd5b0;
// 0x006fced0: empty, but called with an argument, so a variadic static.
// GLOBAL: LEGOBATMAN 0x009a6e90
i32 g_nuTexAnimUsePakFile = 1;
// GLOBAL: LEGOBATMAN 0x029f3f54
i32 g_unk029f3f54;

// FUNCTION: LEGOBATMAN 0x007121e0
// from saga-pc nu2api/nu3d_includes.cpp (NuTexAnimProgReadCFG)
i32 NuTexAnimProgReadCFG(char *path, VARIPTR *buffer, VARIPTR end) {
  VARIPTR cursor;
  if (g_nuTexAnimUsePakFile != 0) {
    char filename[128];
    NuStrCpy(filename, path);
    char *extension = NuStrRChr(filename, '.');
    if (extension != NULL) {
      *extension = '\0';
    }
    NuStrCat(filename, ".pak");
    i32 size = (i32)NuFileSize(filename);
    if (size == -1 || size == 0) {
      return -1;
    }
    VARIPTR list;
    list.addr = (end.addr - size) & ~15;
    cursor = list;
    void *pak = NuFilePakLoad(filename, &cursor, end, 16);
    if (pak != NULL) {
      char *name = NuStrRChr(path, '/');
      if (name == NULL) {
        name = NuStrRChr(path, '\\');
      }
      name = name == NULL ? path : name + 1;
      NuStrCpy(filename, name);
      extension = NuStrRChr(filename, '.');
      if (extension != NULL) {
        *extension = '\0';
      }
      NuStrCat(filename, ".cfg");

      i32 item = NuFilePakGetItem(pak, filename);
      if (item == 0) {
        extension = NuStrRChr(filename, '.');
        if (extension != NULL) {
          *extension = '\0';
        }
        NuStrCat(filename, ".txt");
        item = NuFilePakGetItem(pak, filename);
        if (item == 0) {
          NuErrorUnk006fceb0(filename);
        }
      }
      void *data;
      NuFilePakGetItemInfo(pak, item, &data, &size);
      int file = NuMemFileOpen(data, size, 0);
      if (file != 0) {
        NUFPAR *parser = NuFParOpen(file);
        if (parser != NULL) {
          *--list.char_ptr = '\0';
          while (NuFParGetLine(parser)) {
            NuFParGetWord(parser);
            if (*parser->word_buf == '\0') {
              NuErrorUnk006fceb0(parser->line_num);
            }
            name = NuStrRChr(parser->word_buf, '/');
            if (name == NULL) {
              name = NuStrRChr(parser->word_buf, '\\');
            }
            name = name == NULL ? parser->word_buf : name + 1;
            list.char_ptr -= NuStrLen(name) + 1;
            NuStrCpy(list.char_ptr, name);
          }
          NuFParClose(parser);
        }
        NuFileClose(file);
      }
      for (cursor = list; *cursor.char_ptr != '\0';
           cursor.char_ptr += NuStrLen(cursor.char_ptr) + 1) {
        item = NuFilePakGetItem(pak, cursor.char_ptr);
        if (item != 0) {
          NuFilePakGetItemInfo(pak, item, &data, &size);
          file = NuMemFileOpen(data, size, 0);
          if (file != 0) {
            if (NuTexAnimProgParseFile(file, buffer, list, 0) == 0) {
              NuDebugUnk006fced0(cursor.char_ptr);
            }
            NuFileClose(file);
          }
        } else {
          NuDebugUnk006fced0(cursor.char_ptr);
        }
      }
      return 0;
    }
    if (g_unk029f3f54 != 0) {
      NuErrorUnk006fceb0(path);
    } else {
      NuDebugUnk006fced0(path);
    }
    buffer->addr = (buffer->addr + 15) & ~15;
  }

  VARIPTR list;
  list.char_ptr = end.char_ptr - 1;
  NUFPAR *parser = NuFParCreate(path);
  if (parser != NULL) {
    *list.char_ptr = '\0';
    while (NuFParGetLine(parser)) {
      NuFParGetWord(parser);
      if (*parser->word_buf == '\0') {
        NuErrorUnk006fceb0(parser->line_num);
      }
      list.char_ptr -= NuStrLen(parser->word_buf) + 1;
      NuStrCpy(list.char_ptr, parser->word_buf);
    }
    NuFParDestroy((struct NuPadUnk006dd5b0 *)parser);
  }
  for (cursor = list; *cursor.char_ptr != '\0';
       cursor.char_ptr += NuStrLen(cursor.char_ptr) + 1) {
    if (NuTexAnimProgReadScript(cursor.char_ptr, buffer, list, 0) == 0) {
      NuDebugUnk006fced0(cursor.char_ptr);
    }
  }
  buffer->addr = (buffer->addr + 15) & ~15;
  return 0;
}

struct TexAnmDataB712620 {
  char pad0[0x130];
  i16 ids[0x20];
  i16 vals[0x20];
  i32 count;
};

struct TexAnmObj712620 {
  TexAnmDataB712620 *data;
  i32 f4;
  char pad8[0x80];
  i32 f88;
  char pad8c[0x40];
  i32 fcc;
  char padd0[8];
  i32 fd8;
};

struct TexAnmNode712620 {
  TexAnmNode712620 *next;
  char pad4[0x10];
  TexAnmObj712620 *obj;
};

struct TexAnmList712620 {
  TexAnmNode712620 *head;
  TexAnmList712620 *next;
};

PC_TEXTURE_ANIM_LIST *ntal_first;

// FUNCTION: LEGOBATMAN 0x00712620
void TexAnmResetByID_712620(i32 id, TexAnmObj712620 *skip) {
  for (TexAnmList712620 *l = ((TexAnmList712620 *)ntal_first); l; l = l->next) {
    for (TexAnmNode712620 *n = l->head; n; n = n->next) {
      TexAnmObj712620 *o = n->obj;
      if (o && o != skip) {
        TexAnmDataB712620 *d = o->data;
        if (d && d->count > 0) {
          for (i32 i = 0; i < d->count; i++) {
            if (d->ids[i] == id) {
              o->f4 = d->vals[i];
              o->fd8 = 0;
              o->fcc = 0;
              o->f88 = 0;
              break;
            }
          }
        }
      }
    }
  }
}

struct nunrand_s;
// GLOBAL: LEGOBATMAN 0x029ee874
extern nunrand_s texanim_rand;

struct Unk007126c0Material {
  u8 pad00[0x74];
  u16 tex_id; // 0x74
  u8 pad76[0xb8 - 0x76];
  i32 diffuse_map_tex_id; // 0xb8
};

#define UNK_007126C0_MAX(a, b) ((a) > (b) ? (a) : (b))
#define UNK_007126C0_MIN(a, b) ((a) < (b) ? (a) : (b))

// FUNCTION: LEGOBATMAN 0x007126c0
// from saga-pc nu2api/nu3d_includes.cpp (NuTexAnimEnvProc)
void NuTexAnimEnvProc(PC_TEXTURE_ANIM_ENV *env) {
  TEXTURE_ANIM_PROGRAM *program = (TEXTURE_ANIM_PROGRAM *)env->program;
  if (program == NULL || (program->mask & nta_script_mask) == 0) {
    return;
  }
  Unk007126c0Material *material = (Unk007126c0Material *)env->material;
  if ((nta_sig_off & program->off_mask) != 0) {
    for (i32 i = 0; i < 32; ++i) {
      if ((nta_sig_off & program->off_mask & (1 << i)) != 0) {
        env->instruction_index = program->off_signal[i];
        env->wait_remaining = 0;
        env->call_depth = 0;
        env->loop_depth = 0;
        break;
      }
    }
  }
  if ((nta_sig_on & program->on_mask) != 0) {
    for (i32 i = 0; i < 32; ++i) {
      if ((nta_sig_on & program->on_mask & (1 << i)) != 0) {
        env->instruction_index = program->on_signal[i];
        env->wait_remaining = 0;
        env->call_depth = 0;
        env->loop_depth = 0;
        break;
      }
    }
  }
  if (env->wait_remaining != 0) {
    env->wait_remaining -= nta_iframetime;
  }
  if (env->wait_remaining <= 0) {
    i32 done = 0;
    do {
      switch (program->instructions[env->instruction_index]) {
      case 7:
        env->wait_base = program->instructions[env->instruction_index + 1];
        env->wait_random = program->instructions[env->instruction_index + 2];
        env->instruction_index += 3;
        break;
      case 9:
        env->instruction_index = program->instructions[env->instruction_index + 1];
        break;
      case 11:
        if (EvalVars(program->instructions[env->instruction_index + 1],
                     env->texture_index,
                     program->instructions[env->instruction_index + 2])) {
          env->instruction_index = program->instructions[env->instruction_index + 3];
        } else {
          env->instruction_index += 4;
        }
        break;
      case 10:
        if (env->call_depth >= 16) {
          NuErrorUnk006fceb0(env->instruction_index);
        }
        env->return_stack[env->call_depth] = env->instruction_index + 2;
        ++env->call_depth;
        env->instruction_index = program->instructions[env->instruction_index + 1];
        break;
      case 12:
        if (env->call_depth == 0) {
          NuErrorUnk006fceb0(env->instruction_index);
        }
        --env->call_depth;
        env->instruction_index = env->return_stack[env->call_depth];
        break;
      case 13:
        if (env->loop_depth >= 16) {
          NuErrorUnk006fceb0(env->instruction_index);
        }
        env->loop_counts[env->loop_depth] =
            program->instructions[env->instruction_index + 1];
        if (program->instructions[env->instruction_index + 2] != 0) {
          env->loop_counts[env->loop_depth] +=
              NuRand((nurand_s *)&texanim_rand) %
              program->instructions[env->instruction_index + 2];
        }
        env->instruction_index += 3;
        env->loop_starts[env->loop_depth] = env->instruction_index;
        ++env->loop_depth;
        break;
      case 14:
        if (env->loop_depth == 0) {
          NuErrorUnk006fceb0(env->instruction_index);
        }
        if (env->loop_counts[env->loop_depth - 1] == 0) {
          --env->loop_depth;
          ++env->instruction_index;
        } else {
          env->instruction_index = env->loop_starts[env->loop_depth - 1];
          --env->loop_counts[env->loop_depth - 1];
        }
        break;
      case 15:
        if (env->loop_depth == 0) {
          NuErrorUnk006fceb0(env->instruction_index);
        }
        if (!EvalVars(program->instructions[env->instruction_index + 1],
                      env->texture_index,
                      program->instructions[env->instruction_index + 2]) &&
            env->loop_counts[env->loop_depth - 1] != 0) {
          env->instruction_index = env->loop_starts[env->loop_depth - 1];
          --env->loop_counts[env->loop_depth - 1];
        } else {
          env->instruction_index += 3;
          --env->loop_depth;
        }
        break;
      case 17:
        TexAnmResetByID_712620(program->instructions[env->instruction_index + 1],
                               (TexAnmObj712620 *)env);
        env->instruction_index += 2;
        break;
      case 0:
        env->texture_index = program->instructions[env->instruction_index + 1];
        material->tex_id = env->texture_ids[env->texture_index];
        material->diffuse_map_tex_id =
            env->texture_ids[env->texture_index] & 0x7fff;
        env->instruction_index += 2;
        env->wait_remaining += env->wait_base;
        if (env->wait_random != 0) {
          env->wait_remaining +=
              NuRand((nurand_s *)&texanim_rand) % env->wait_random;
        }
        done = 1;
        break;
      case 1:
        env->texture_index = NuRand((nurand_s *)&texanim_rand) %
                             program->instructions[env->instruction_index + 1];
        material->tex_id = env->texture_ids[env->texture_index];
        material->diffuse_map_tex_id =
            env->texture_ids[env->texture_index] & 0x7fff;
        env->instruction_index += 2;
        env->wait_remaining += env->wait_base;
        if (env->wait_random != 0) {
          env->wait_remaining +=
              NuRand((nurand_s *)&texanim_rand) % env->wait_random;
        }
        done = 1;
        break;
      case 2:
        env->texture_index = UNK_007126C0_MIN(
            program->instructions[env->instruction_index + 3],
            UNK_007126C0_MAX(program->instructions[env->instruction_index + 2],
                             env->texture_index +
                                 program->instructions[env->instruction_index + 1]));
        material->tex_id = env->texture_ids[env->texture_index];
        material->diffuse_map_tex_id =
            env->texture_ids[env->texture_index] & 0x7fff;
        env->instruction_index += 4;
        env->wait_remaining += env->wait_base;
        if (env->wait_random != 0) {
          env->wait_remaining +=
              NuRand((nurand_s *)&texanim_rand) % env->wait_random;
        }
        done = 1;
        break;
      case 3: {
        i32 range = program->instructions[env->instruction_index + 2] -
                    program->instructions[env->instruction_index + 1] + 1;
        i32 texture = program->instructions[env->instruction_index + 1] +
                      NuRand((nurand_s *)&texanim_rand) % range;
        env->texture_index = UNK_007126C0_MIN(
            program->instructions[env->instruction_index + 4],
            UNK_007126C0_MAX(program->instructions[env->instruction_index + 3],
                             env->texture_index + texture));
        material->tex_id = env->texture_ids[env->texture_index];
        material->diffuse_map_tex_id =
            env->texture_ids[env->texture_index] & 0x7fff;
        env->instruction_index += 5;
        env->wait_remaining += env->wait_base;
        if (env->wait_random != 0) {
          env->wait_remaining +=
              NuRand((nurand_s *)&texanim_rand) % env->wait_random;
        }
        done = 1;
        break;
      }
      case 4:
        env->wait_remaining += program->instructions[env->instruction_index + 1];
        if (program->instructions[env->instruction_index + 2] != 0) {
          env->wait_remaining += NuRand((nurand_s *)&texanim_rand) %
                                 program->instructions[env->instruction_index + 2];
        }
        env->instruction_index += 3;
        done = 1;
        break;
      case 16:
        done = 1;
        break;
      default:
        break;
      }
    } while (!done);
  }
  if (env->wait_remaining < 0) {
    env->wait_remaining = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712c70
void NuTexAnimSetSignals(u32 signals) {
  u32 changed = nta_sig_old ^ signals;
  nta_sig_on = changed & signals;
  nta_sig_off = changed & ~signals;
  nta_sig_old = signals;
}

void NuTexAnimEnvProc(PC_TEXTURE_ANIM_ENV *environment);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712ca0
void NuTexAnimProcessList(TEXTURE_ANIMATION *animation) {
  while (animation != NULL) {
    if (animation->environment != NULL) {
      NuTexAnimEnvProc(animation->environment);
    }
    animation = animation->next;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712cd0
void NuTexAnimResetList(TEXTURE_ANIMATION *animation) {
  while (animation != NULL) {
    PC_TEXTURE_ANIM_ENV *environment = animation->environment;
    if (environment != NULL) {
      environment->instruction_index = 0;
      environment->loop_depth = 0;
      environment->call_depth = 0;
      environment->wait_base = 0;
      environment->wait_random = 0;
      environment->wait_remaining = 0;
      environment->texture_index = 0;
    }
    animation = animation->next;
  }
}

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h

void NuTexAnimEnvProc(PC_TEXTURE_ANIM_ENV *environment);

i32 nutexanm_critical_section = -1;


// GLOBAL: LEGOBATMAN 0x029f3f4c
struct PC_TEXTURE_ANIM_LIST;
extern PC_TEXTURE_ANIM_LIST *ntal_first;

static __forceinline void NuTexAnimWarning(const char *message) {}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712d20
void NuTexAnimAddList(void *animation) {
  if (animation == NULL) {
    return;
  }
  NuThreadCriticalSectionBegin(nutexanm_critical_section);
  if (ntal_free != NULL) {
    PC_TEXTURE_ANIM_LIST *node = ntal_free;
    if (ntal_free->next == NULL) {
      NuTexAnimWarning("Ran out of texture anim slots!");
    }
    ntal_free = ntal_free->next;
    node->next = ntal_first;
    node->previous = NULL;
    node->first = animation;
    if (node->next != NULL) {
      node->next->previous = node;
    }
    ntal_first = node;
  }
  NuThreadCriticalSectionEnd(nutexanm_critical_section);
}
// FUNCTION: LEGOBATMAN 0x00712d80
void FUN_00712d80(i32 key) {
  NuThreadCriticalSectionBegin(nutexanm_critical_section);
  PC_TEXTURE_ANIM_LIST *n = ntal_first;
  while (n != 0) {
    if ((i32)n->first == key) {
      if (n->next != 0) {
        n->next->previous = n->previous;
      }
      if (n->previous != 0) {
        n->previous->next = n->next;
      } else {
        ntal_first = n->next;
      }
      n->next = ntal_free;
      ntal_free = n;
      NuThreadCriticalSectionEnd(nutexanm_critical_section);
      return;
    }
    n = n->next;
  }
  NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

// FUNCTION: LEGOBATMAN 0x00712e00
void SetUnk009a6dd8(u16 v) { script_mask = v; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712e10
void NuTexAnimProcess(f32 frame_time) {
  PC_TEXTURE_ANIM_LIST *list;
  NuThreadCriticalSectionBegin(nutexanm_critical_section);
  nta_iframetime = (i32)(frame_time * 4096.0);
  nta_script_mask = script_mask;
  for (list = ntal_first; list != NULL; list = list->next) {
    TEXTURE_ANIMATION *animation = (TEXTURE_ANIMATION *)list->first;
    while (animation != NULL) {
      if (animation->environment != NULL) {
        NuTexAnimEnvProc(animation->environment);
      }
      animation = animation->next;
    }
  }
  NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

#include "nuspecial.h"

#include "../numath/numtx_api.h"
#include "../numath/nuvec.h"

#include "../numath/numtx.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_CHUNK { // size 0xc
  i32 node_count;                    // 0x0
  u32 unknown_04;                    // 0x4
  NUANIM_LEGACY_SET **curve_sets;    // 0x8
} NUANIM_LEGACY_CHUNK;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

#include "nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_HEADER {  // size 0x10
  f32 duration;                        // 0x0
  u32 unknown_04;                      // 0x4
  i32 chunk_count;                     // 0x8
  struct NUANIM_LEGACY_CHUNK **chunks; // 0xc
} NUANIM_LEGACY_HEADER;

void NuAnimCurveSetApplyBlendToJoint2(NUANIM_LEGACY_SET *, NUANIM_TIME2 *,
                                      NUANIM_LEGACY_SET *, NUANIM_TIME2 *, f32,
                                      NUHGOBJ_EVAL_JOINT *, NUVEC *, NUVEC *,
                                      NUMTX *, NUHGOBJ_JOINT_OVERRIDE *);

static void NuAnimDataCalcTime(NUANIM_LEGACY_HEADER *animation, f32 frame,
                               NUANIM_TIME2 *time);

i32 ddmaxjoints;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712e90
void NuTexAnimRestart(void) {
  PC_TEXTURE_ANIM_LIST *list;
  for (list = ntal_first; list != NULL; list = list->next) {
    NuTexAnimResetList((TEXTURE_ANIMATION *)list->first);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712ec0
TEXTURE_ANIMATION *NuTexAnimFind(TEXTURE_ANIMATION *animation,
                                 const char *name) {
  while (animation != NULL) {
    if (NuStrICmp(animation->name, name) == 0) {
      return animation;
    }
    animation = animation->next;
  }
  return NULL;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712f00
void NuTexAnimDestroy(TEXTURE_ANIMATION *animation) {
  if (animation->environment != NULL && (animation->environment->flags & 1)) {
    NuMemFreeFn(animation->environment, __FILE__, 0x218);
  }
  if (animation->flags != 0) {
    NuMemFreeFn(animation, __FILE__, 0x6ca);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712f50
TEXTURE_ANIMATION *NuTexAnimCreate(VARIPTR *buffer, void *program,
                                   struct numtl_s *material, u16 *texture_ids,
                                   i32 texture_count) {
  TEXTURE_ANIMATION *animation;
  if (buffer != NULL) {
    animation = (TEXTURE_ANIMATION *)((buffer->addr + 3) & ~3u);
    buffer->addr = (u32)(animation + 1) + texture_count * 2;
  } else {
    animation = (TEXTURE_ANIMATION *)NuMemAllocFn(
        sizeof(*animation) + texture_count * 2, __FILE__, 0x6e8);
  }
  animation->previous = NULL;
  animation->next = NULL;
  animation->texture_ids = (u16 *)(animation + 1);
  animation->texture_count = (i16)texture_count;
  animation->material = material;
  animation->name = NULL;
  memcpy(animation->texture_ids, texture_ids, texture_count * 2);
  animation->environment = (PC_TEXTURE_ANIM_ENV *)NuTexAnimEnvCreate(
      (int *)buffer, (int)material, (int)animation->texture_ids, (int)program);
  return animation;
}

// As NuTexAnimProcess, with the script mask passed in.
// FUNCTION: LEGOBATMAN 0x00712fe0
void NuTexAnimProcessMask(f32 frame_time, u16 mask) {
  PC_TEXTURE_ANIM_LIST *list;
  NuThreadCriticalSectionBegin(nutexanm_critical_section);
  nta_iframetime = (i32)(frame_time * 4096.0);
  nta_script_mask = mask;
  for (list = ntal_first; list != NULL; list = list->next) {
    TEXTURE_ANIMATION *animation = (TEXTURE_ANIMATION *)list->first;
    while (animation != NULL) {
      if (animation->environment != NULL) {
        NuTexAnimEnvProc(animation->environment);
      }
      animation = animation->next;
    }
  }
  NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

void NuMtxSetRotateXYZVU0(NUMTX *m, NUANGVEC *angles);
// GLOBAL: LEGOBATMAN 0x029f3eec
Unk_029f3eec_s g_unk029f3eec;

// FUNCTION: LEGOBATMAN 0x00713060
// from saga-pc nu2api/nu3d_includes.cpp (NuHGobjEval)
extern "C" void NuHGobjEval(NUHGOBJ_EVAL *object, i32 override_count,
                            NUHGOBJ_JOINT_OVERRIDE *override_data,
                            NUMTX *matrices) {
  NUHGOBJ_JOINT_OVERRIDE *overrides = (NUHGOBJ_JOINT_OVERRIDE *)override_data;
  NUHGOBJ_JOINT_OVERRIDE *override_by_joint[256];
  u8 i;
  if (override_count != 0) {
    memset(override_by_joint, 0,
           object->joint_count * sizeof(override_by_joint[0]));
    for (i = 0; i < override_count; ++i) {
      if (overrides[i].joint_index < object->joint_override_map_count) {
        u8 joint = object->joint_override_map[overrides[i].joint_index];
        if (joint != 0xff) {
          override_by_joint[joint] = &overrides[i];
        }
      }
    }
  }
  for (i = 0; i < object->joint_count; ++i) {
    NUMTX *output = &matrices[i];
    NUMTX *local;
    NUMTX transformed;
    NUMTX rotation;
    NUHGOBJ_JOINT_OVERRIDE *item =
        override_count != 0 ? override_by_joint[i] : NULL;
    if (item != NULL) {
      NUANGVEC angles;
      f64 angle = item->rotation.x * 10430.3779296875;
      transformed = object->bind_matrices[i];
      local = &transformed;
      angles.x = (i32)angle;
      angle = item->rotation.y * 10430.3779296875;
      angles.y = (i32)angle;
      angle = item->rotation.z * 10430.3779296875;
      angles.z = (i32)angle;
      NuMtxSetRotateXYZVU0(&rotation, &angles);
      NuMtxTranslate(&rotation, &item->translation);
      NuMtxMulVU0(local, &rotation, local);
    } else {
      local = &object->bind_matrices[i];
    }
    if (object->joints[i].parent_index == 0xff) {
      *output = *local;
    } else {
      NuMtxMulVU0(output, local, &matrices[object->joints[i].parent_index]);
    }
  }
  (*(NUANGVEC *)&g_unk029f3eec).x = 0;
  (*(NUANGVEC *)&g_unk029f3eec).y = 0;
  (*(NUANGVEC *)&g_unk029f3eec).z = 0;
}

struct DwaTime {
  i32 a, b, c, d, e, f;
};
union DwaCell {
  f32 constant;
  void *encoded;
};
struct DwaAnim {
  char pad0[6];
  i16 curve_count;
  char pad1[4];
  DwaCell *curves;
  signed char *types;
};
struct DwaAnimHeader {
  u32 magic;
  u16 node_count;
};
struct DwaWeightBlock {
  u32 unknown_00[2];
  f32 values[128];
};
extern void *NuRndrAllocDWABlock(i32 count);
extern void **NuRndrCreateBlendShapeDWAPointers(i32 count);
// Stand-in for 0x0070af80 (lives in nuinstsurfgeom_gen.cpp), as below.
static void NuAnimDataCalcTime(NUANIM_LEGACY_HEADER *animation, f32 frame,
                               NUANIM_TIME2 *time) {
  i32 chunk_frame;
  u32 shift;
  if (frame >= animation->duration) {
    if (animation->duration == 1.0f) {
      time->time = 1.0f;
      time->chunk = 0;
      time->time_byte = 0;
      time->time_mask = 1;
      return;
    }
    time->time = animation->duration - (f64)0.01f;
  } else if (frame < 1.0f) {
    time->time = 1.0f;
  } else {
    time->time = frame;
  }
  time->chunk = ((i32)time->time - 1) >> 5;
  if (time->chunk >= animation->chunk_count) {
    time->chunk = animation->chunk_count - 1;
  }
  time->time_offset = time->time - (i32)((u32)time->chunk << 5);
  chunk_frame = (i32)NuFloorF(time->time_offset) - 1;
  time->chunk_frame = chunk_frame;
  time->time_byte = (u8)(chunk_frame / 8);
  shift = (u32)(chunk_frame % 8 + 1);
  time->time_mask = (u8)((1 << shift) - 1);
}
void (*Unk_CalcTimeUser_00713250(void))(NUANIM_LEGACY_HEADER *, f32,
                                        NUANIM_TIME2 *) {
  return NuAnimDataCalcTime;
}

extern u8 NuAnimDataBitCount[256];

// Stand-in for 0x0070a550 (lives in nuinstsurfgeom_gen.cpp): with a visible
// callee body NuHGobjEvalDwa rereads the chunk and the curves as the original
// does.
static f32 NuAnimCurveCalcVal2(NUANIM_LEGACY_CURVE *curve, NUANIM_TIME2 *time) {
  i32 key = 0;
  NUANIM_LEGACY_KEY *first;
  f32 t;
  f32 span;
  f32 tangent0;
  f32 tangent1;
  f32 polynomial;
  f32 result;
  f64 delta;
  switch (time->time_byte) {
  case 0:
    key = NuAnimDataBitCount[curve->key_mask[0] & time->time_mask];
    break;
  case 1:
    key = NuAnimDataBitCount[curve->key_mask[1] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  case 2:
    key = NuAnimDataBitCount[curve->key_mask[2] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[1]] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  case 3:
    key = NuAnimDataBitCount[curve->key_mask[3] & time->time_mask] +
          NuAnimDataBitCount[curve->key_mask[2]] +
          NuAnimDataBitCount[curve->key_mask[1]] +
          NuAnimDataBitCount[curve->key_mask[0]];
    break;
  }
  first = &curve->keys[key - 1];
  if (curve->flags & 1) {
    if ((curve->flags & 2) && key - 1 < curve->key_count &&
        (f64)time->time - first->time > (f64)first[1].time - time->time) {
      result = first[1].value;
    } else {
      result = first->value;
    }
    return result;
  }
  t = (time->time - first->time) * first->reciprocal_span;
  span = first[1].time - first->time;
  tangent0 = first->tangent * span;
  tangent1 = first[1].tangent * span;
  delta = first->value - first[1].value;
  polynomial = (delta * 2.0 + tangent0 + tangent1) * t - delta * 3.0 -
               tangent0 * 2.0 - tangent1;
  result = (polynomial * (f64)t + tangent0) * t + first->value;
  return result;
}

void Unk_006fceb0(...);

// FUNCTION: LEGOBATMAN 0x00713240
void Unk_00713240(void) { Unk_006fceb0(); }

// Its address taken, the stand-in keeps the stack arguments of 0x0070a550.
f32 (*Unk_CurveEvalUser_00713250(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *) {
  return NuAnimCurveCalcVal2;
}

// from saga-pc nu2api/nu3d_includes.cpp (NuHGobjEvalDwa)
// FUNCTION: LEGOBATMAN 0x00713250
void **NuHGobjEvalDwa(i32 render_count, i16 *render_indices,
                      NUANIM_LEGACY_HEADER *animation, f32 frame) {
  NUANIM_TIME2 time;
  void **weights_by_render = NULL;
  i32 render;
  if (animation != NULL && render_count != 0) {
    NuAnimDataCalcTime(animation, frame, &time);
    if (render_indices == NULL) {
      render_count = 1;
    }
    weights_by_render = NuRndrCreateBlendShapeDWAPointers(render_count);
    memset(weights_by_render, 0,
           ((u32)render_count * sizeof(void *) + 15) >> 4);
    if (weights_by_render != NULL) {
      for (render = 0; render < render_count; ++render) {
        i32 node;
        DwaWeightBlock *weights;
        i32 curve_count;
        i32 curve;
        if (render_indices != NULL) {
          node = render_indices[render];
          if (node < 0) {
            continue;
          }
          if (node >= animation->chunks[time.chunk]->node_count) {
            weights_by_render[render] = NuRndrAllocDWABlock(0);
            continue;
          }
        } else {
          node = 0;
        }
        if (animation->chunks[time.chunk]->curve_sets[node] != NULL) {
          curve_count =
              animation->chunks[time.chunk]->curve_sets[node]->curve_count;
        } else {
          weights_by_render[render] = NuRndrAllocDWABlock(0);
          continue;
        }
        weights = (DwaWeightBlock *)NuRndrAllocDWABlock(curve_count);
        weights_by_render[render] = weights;
        if (weights == NULL) {
          continue;
        }
        for (curve = 0; curve < curve_count; ++curve) {
          NUANIM_LEGACY_SET *set =
              animation->chunks[time.chunk]->curve_sets[node];
          if (set->curves[curve] != NULL) {
            weights->values[curve] =
                NuAnimCurveCalcVal2(set->curves[curve], &time);
          } else {
            weights->values[curve] = set->constants[curve];
          }
        }
      }
    }
  }
  return weights_by_render;
}
// Stand-in for 0x0070b930 (lives in nuanim_gen.cpp): lets the blend
// evaluators keep values in edx across the call. Unnamed namespace, not static:
// static would pass the argument in eax.
namespace {
__declspec(noinline) int NuAnimNumNodes(void *animation) {
  DwaAnimHeader *header = (DwaAnimHeader *)animation;
  if ((header->magic & 0xffffff00) == 0x414e4900)
    return header->node_count;
  return *(short *)((unsigned char *)animation + 4);
}
} // namespace

// FUNCTION: LEGOBATMAN 0x007133c0
void **NuHGobjEvalDwaBlend(i32 count, i16 *indices, DwaAnim *animation,
                           f32 frame) {
  DwaTime time;
  void **result = NULL;
  i32 render;
  if (animation != NULL && count != 0) {
    NuAnimData2CalcTime((AnimHdrView *)animation, frame, (NUANIM_TIME2 *)&time);
    if (indices == NULL) {
      count = 1;
    }
    result = NuRndrCreateBlendShapeDWAPointers(count);
    if (result != NULL) {
      memset(result, 0, ((u32)count * 4 + 15u) >> 4);
      for (render = 0; render < count; ++render) {
        i32 node;
        i32 curve_count;
        i32 curve;
        DwaWeightBlock *weights;
        DwaCell *cells;
        signed char *types;
        if (indices != NULL) {
          node = indices[render];
          if (node < 0) {
            continue;
          }
          if (node >= NuAnimNumNodes(animation)) {
            result[render] = NuRndrAllocDWABlock(0);
            continue;
          }
        } else {
          node = 0;
        }
        curve_count = animation->curve_count;
        weights = (DwaWeightBlock *)NuRndrAllocDWABlock(curve_count);
        result[render] = weights;
        cells = &animation->curves[animation->curve_count * node];
        types = &animation->types[animation->curve_count * node];
        if (weights == NULL) {
          continue;
        }
        for (curve = 0; curve < curve_count; ++curve) {
          f32 value =
              types[curve] == 0
                  ? cells[curve].constant
                  : NuAnimCurve2CalcValEx((DWA_CURVE_CELL *)&cells[curve],
                                          (NUANIM_TIME2 *)&time, types[curve]);
          weights->values[curve] = value;
        }
      }
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x00713520
extern "C" void **NuHGobjEvalDwaBlend2(i32 count, i16 *indices,
                                       DwaAnim *animation_a, f32 frame_a,
                                       DwaAnim *animation_b, f32 frame_b,
                                       f32 blend) {
  DwaTime time_a;
  DwaTime time_b;
  DwaWeightBlock **result = NULL;
  DwaCell *cells_a = NULL;
  DwaCell *cells_b = NULL;
  signed char *types_a = NULL;
  signed char *types_b = NULL;
  i32 render;
  if ((animation_a != NULL || animation_b != NULL) && count != 0) {
    if (animation_a != NULL) {
      NuAnimData2CalcTime((AnimHdrView *)animation_a, frame_a,
                          (NUANIM_TIME2 *)&time_a);
    }
    if (animation_b != NULL) {
      NuAnimData2CalcTime((AnimHdrView *)animation_b, frame_b,
                          (NUANIM_TIME2 *)&time_b);
    }
    if (indices == NULL) {
      count = 1;
    }
    result = (DwaWeightBlock **)NuRndrCreateBlendShapeDWAPointers(count);
    memset(result, 0, ((u32)count * 4 + 15u) >> 4);
    if (result != NULL) {
      for (render = 0; render < count; ++render) {
        i32 node;
        i32 count_a;
        i32 count_b;
        i32 curves;
        i32 curve;
        DwaWeightBlock *weights;
        if (indices != NULL) {
          node = indices[render];
          if (node < 0) {
            continue;
          }
        } else {
          node = 0;
        }
        if (animation_a != NULL && node < NuAnimNumNodes(animation_a)) {
          count_a = animation_a->curve_count;
          cells_a = &animation_a->curves[count_a * node];
          types_a = &animation_a->types[count_a * node];
        } else {
          count_a = 0;
        }
        if (animation_b != NULL && node < NuAnimNumNodes(animation_b)) {
          count_b = animation_b->curve_count;
          cells_b = &animation_b->curves[count_b * node];
          types_b = &animation_b->types[count_b * node];
        } else {
          count_b = 0;
        }
        curves = count_a > count_b ? count_a : count_b;
        weights = (DwaWeightBlock *)NuRndrAllocDWABlock(curves);
        result[render] = weights;
        if (weights == NULL) {
          continue;
        }
        for (curve = 0; curve < curves; ++curve) {
          f32 value_a;
          f32 value_b;
          if (curve < count_a) {
            value_a = types_a[curve] == 0
                          ? cells_a[curve].constant
                          : NuAnimCurve2CalcValEx(
                                (DWA_CURVE_CELL *)&cells_a[curve],
                                (NUANIM_TIME2 *)&time_a, types_a[curve]);
          } else {
            value_a = 0.0f;
          }
          if (curve < count_b) {
            value_b = types_b[curve] == 0
                          ? cells_b[curve].constant
                          : NuAnimCurve2CalcValEx(
                                (DWA_CURVE_CELL *)&cells_b[curve],
                                (NUANIM_TIME2 *)&time_b, types_b[curve]);
          } else {
            value_b = 0.0f;
          }
          weights->values[curve] = value_b * blend + value_a * (1.0f - blend);
        }
      }
    }
  }
  return (void **)result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007137c0
void NuHGobjEvalAnimBlend(NUHGOBJ_EVAL *object,
                          NUANIM_LEGACY_HEADER *animation_a, f32 frame_a,
                          NUANIM_LEGACY_HEADER *animation_b, f32 frame_b,
                          f32 blend, i32 override_count,
                          NUHGOBJ_JOINT_OVERRIDE *overrides, NUMTX *matrices) {
  NUVEC scales[256];
  NUHGOBJ_JOINT_OVERRIDE *joint_overrides[256];
  NUMTX local_matrix;
  NUANIM_TIME2 time_a;
  NUANIM_TIME2 time_b;
  NUANIM_LEGACY_CHUNK *chunk_a;
  NUANIM_LEGACY_CHUNK *chunk_b;
  u8 index;
  if (object->joint_count > ddmaxjoints) {
    ddmaxjoints = object->joint_count;
  }
  scales[255].x = 1.0f;
  scales[255].y = 1.0f;
  scales[255].z = 1.0f;
  NuAnimDataCalcTime(animation_a, frame_a, &time_a);
  chunk_a = animation_a->chunks[time_a.chunk];
  NuAnimDataCalcTime(animation_b, frame_b, &time_b);
  chunk_b = animation_b->chunks[time_b.chunk];
  if (override_count != 0) {
    memset(joint_overrides, 0,
           object->joint_count * sizeof(joint_overrides[0]));
    for (index = 0; index < override_count; ++index) {
      u8 override_index = overrides[index].joint_index;
      if (override_index < object->joint_override_map_count) {
        u8 joint_index = object->joint_override_map[override_index];
        if (joint_index != 0xff) {
          joint_overrides[joint_index] = &overrides[index];
        }
      }
    }
  }
  for (index = 0; index < object->joint_count; ++index) {
    NUMTX *output = &matrices[index];
    NUHGOBJ_JOINT_OVERRIDE *joint_override =
        override_count != 0 ? joint_overrides[index] : NULL;
    NUMTX *local;
    if (chunk_a->curve_sets[index] != NULL &&
        chunk_b->curve_sets[index] != NULL) {
      NuAnimCurveSetApplyBlendToJoint2(
          chunk_a->curve_sets[index], &time_a, chunk_b->curve_sets[index],
          &time_b, blend, &object->joints[index], &scales[index],
          &scales[object->joints[index].parent_index], &local_matrix,
          joint_override);
      local = &local_matrix;
    } else {
      local = &object->bind_matrices[index];
    }
    if (object->joints[index].parent_index == 0xff) {
      *output = *local;
    } else {
      NuMtxMulVU0(output, local, &matrices[object->joints[index].parent_index]);
    }
  }
}

#include "nucamera.h"

extern NUVEC NuRndrDebRangeInv;

extern NUVEC NuRndrDebRange;

extern NUVEC NuRndrDebBase;

NUVEC debris_box_corners[8] = {{-0.2f, -0.2f, -0.05f}, {0.2f, -0.2f, -0.05f},
                               {-0.2f, 0.2f, -0.05f},  {0.2f, 0.2f, -0.05f},
                               {-0.5f, -0.5f, 0.8f},   {0.5f, -0.5f, 0.8f},
                               {-0.5f, 0.5f, 0.8f},    {0.5f, 0.5f, 0.8f}};

extern NUCAMERA global_camera;

NUMTX debris_box_camera_cache;

extern i32 NuRndrStopUpdate;

i32 g_nuTexAnmUnk009a6ea4 = 1;

// FUNCTION: LEGOBATMAN 0x007139f0
void SetUnk009a6ea4(i32 v) { g_nuTexAnmUnk009a6ea4 = v; }

// FUNCTION: LEGOBATMAN 0x00713a00
i32 NuTexAnm_GetUnk009a6ea4(void) { return g_nuTexAnmUnk009a6ea4; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00713ac0
void NuRndrSetDebrisRange(NUVEC *base, NUVEC *range) {
  NuRndrDebBase = *base;
  NuRndrDebRange = *range;
  NuRndrDebRangeInv.x = 1.0f / NuRndrDebRange.x;
  NuRndrDebRangeInv.y = 1.0f / NuRndrDebRange.y;
  NuRndrDebRangeInv.z = 1.0f / NuRndrDebRange.z;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00713b30
void NuRndrSetDebBox(NUVEC *range) {
  NUVEC size;
  NUVEC corners[8];
  NUVEC minimum;
  NUVEC maximum;
  NUVEC base;
  i32 i;
  if (NuRndrStopUpdate == 0) {
    debris_box_camera_cache = global_camera.mtx;
  }
  size = *range;
  minimum.x = (f32)(((debris_box_corners[0].x *
                          ((f64)size.x * debris_box_camera_cache.m00) +
                      debris_box_camera_cache.m30) +
                     debris_box_corners[0].y *
                         ((f64)size.y * debris_box_camera_cache.m10)) +
                    debris_box_corners[0].z *
                        ((f64)size.z * debris_box_camera_cache.m20));
  maximum.x = minimum.x;
  minimum.y = (f32)(((debris_box_corners[0].x *
                          ((f64)size.x * debris_box_camera_cache.m01) +
                      debris_box_camera_cache.m31) +
                     debris_box_corners[0].y *
                         ((f64)size.y * debris_box_camera_cache.m11)) +
                    debris_box_corners[0].z *
                        ((f64)size.z * debris_box_camera_cache.m21));
  maximum.y = minimum.y;
  minimum.z = (f32)(((debris_box_corners[0].x *
                          ((f64)size.x * debris_box_camera_cache.m02) +
                      debris_box_camera_cache.m32) +
                     debris_box_corners[0].y *
                         ((f64)size.y * debris_box_camera_cache.m12)) +
                    debris_box_corners[0].z *
                        ((f64)size.z * debris_box_camera_cache.m22));
  maximum.z = minimum.z;
  for (i = 1; i < 8; ++i) {
    corners[i].x = (f32)(((debris_box_corners[i].x *
                               ((f64)size.x * debris_box_camera_cache.m00) +
                           debris_box_camera_cache.m30) +
                          debris_box_corners[i].y *
                              ((f64)size.y * debris_box_camera_cache.m10)) +
                         debris_box_corners[i].z *
                             ((f64)size.z * debris_box_camera_cache.m20));
    corners[i].y = (f32)(((debris_box_corners[i].x *
                               ((f64)size.x * debris_box_camera_cache.m01) +
                           debris_box_camera_cache.m31) +
                          debris_box_corners[i].y *
                              ((f64)size.y * debris_box_camera_cache.m11)) +
                         debris_box_corners[i].z *
                             ((f64)size.z * debris_box_camera_cache.m21));
    corners[i].z = (f32)(((debris_box_corners[i].x *
                               ((f64)size.x * debris_box_camera_cache.m02) +
                           debris_box_camera_cache.m32) +
                          debris_box_corners[i].y *
                              ((f64)size.y * debris_box_camera_cache.m12)) +
                         debris_box_corners[i].z *
                             ((f64)size.z * debris_box_camera_cache.m22));
    if (corners[i].x < minimum.x) {
      minimum.x = corners[i].x;
    }
    if (corners[i].y < minimum.y) {
      minimum.y = corners[i].y;
    }
    if (corners[i].z < minimum.z) {
      minimum.z = corners[i].z;
    }
    if (corners[i].x > maximum.x) {
      maximum.x = corners[i].x;
    }
    if (corners[i].y > maximum.y) {
      maximum.y = corners[i].y;
    }
    if (corners[i].z > maximum.z) {
      maximum.z = corners[i].z;
    }
  }
  base.x = (f32)((maximum.x + minimum.x) * 0.5 - size.x * 0.5);
  base.y = (f32)((maximum.y + minimum.y) * 0.5 - size.y * 0.5);
  base.z = (f32)((maximum.z + minimum.z) * 0.5 - size.z * 0.5);
  NuRndrDebBase = base;
  NuRndrDebRange = size;
  NuRndrDebRangeInv.x = 1.0f / size.x;
  NuRndrDebRangeInv.y = 1.0f / size.y;
  NuRndrDebRangeInv.z = 1.0f / size.z;
}

// GLOBAL: LEGOBATMAN 0x029f3f90
i32 g_nuRndrUnk029f3f90;

// FUNCTION: LEGOBATMAN 0x00713e40
extern "C" void NuRndrStartReflectionRender(i32 value) {
  g_nuRndrUnk029f3f90 = value;
  g_nuRndrUnk029f3f20 = 1;
  RndrStateSetReflection(1);
}

// name is a Mac pairing hint (gapfill): verify
// from saga nu2api/nu3d/nurndr_plain.cpp
// FUNCTION: LEGOBATMAN 0x00713e60
extern "C" void NuRndrEndReflectionRender(void) {
  g_nuRndrUnk029f3f20 = 0;
  RndrStateSetReflection(0);
}

extern f32 NuTrigTable[32768];

// GLOBAL: LEGOBATMAN 0x00adf694
extern f32 g_unk00adf694;

#include "../numath/nutrig_unk.h"

// GLOBAL: LEGOBATMAN 0x009a6e98
f32 global_windspeed = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a6ea8
i32 g_unk009a6ea8 = 1;

// GLOBAL: LEGOBATMAN 0x009a6e94
f32 global_windscale = 1.0f;

static __inline f32 Unk00713f50Phase(u32 seed) {
  return NuRandFloatSeeded(&seed) * 3.142f * 2.0;
}

// GLOBAL: LEGOBATMAN 0x029f3f88
i32 g_unk029f3f88;

// FUNCTION: LEGOBATMAN 0x00713e80
i32 Unk_00713e80(void) { return g_unk029f3f88; }

// FUNCTION: LEGOBATMAN 0x00713e90
i32 Unk_00713e90(void) { return g_nuRndrUnk029f3f90; }

// GLOBAL: LEGOBATMAN 0x029f3f8c
i32 g_unk029f3f8c;

// FUNCTION: LEGOBATMAN 0x00713ea0
void Unk_00713ea0(void) { g_unk029f3f8c = 1; }

// FUNCTION: LEGOBATMAN 0x00713eb0
void Unk_00713eb0(void) { g_unk029f3f8c = 0; }

// FUNCTION: LEGOBATMAN 0x00713ec0
i32 Unk_00713ec0(void) { return g_unk029f3f8c; }

// FUNCTION: LEGOBATMAN 0x00713f10
void Unk_00713f10(void) {}

// FUNCTION: LEGOBATMAN 0x00713f20
i32 Unk_00713f20(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00713f30
void Unk_00713f30(f32 wind_speed, f32 wind_scale) {
  global_windspeed = wind_speed;
  global_windscale = wind_scale;
}

// A scale of one in retail: without it each halved term is stored only once.
static const f32 kWindShearScale = 1.0f;

// FUNCTION: LEGOBATMAN 0x00713f50
static void WindShearComponentsPC(f32 *shear_x, f32 *shear_z, i32 wind_scale,
                                  i32 wind_speed) {
  f32 amplitude = (f32)(((f64)wind_scale / 65535.0) * global_windscale);
  f32 speed = (f32)(((f64)wind_speed / 65535.0) * global_windspeed);
  f32 random_phase = Unk00713f50Phase(wind_speed);
  f32 phase = (f32)(g_unk00adf694 * 30.0) * speed + random_phase;
  f32 sin_half = (f32)((f32)(NuSinApprox((i32)(((f32)(phase * (f64)2.1f)) *
                                               10430.3779296875)) *
                             0.5) *
                       kWindShearScale);
  f64 sin_sum = sin_half + NuSinApprox((i32)(phase * 10430.3779296875));
  *shear_x =
      (f32)((sin_sum + (f32)(NuSinApprox((i32)(((f32)(phase * (f64)4.2f)) *
                                               10430.3779296875)) *
                             0.25)) *
            amplitude);
  f32 cos_half =
      (f32)((f32)(NuSinApprox(0x4000 - (i32)(((f32)(phase * (f64)2.3f)) *
                                             -10430.3779296875)) *
                  0.5) *
            kWindShearScale);
  f64 cos_sum = NuSinApprox(0x4000 - (i32)(((f32)(phase * (f64)1.1f)) *
                                           -10430.3779296875)) +
                cos_half;
  *shear_z =
      (f32)((cos_sum +
             (f32)(NuSinApprox(0x4000 - (i32)(((f32)(phase * (f64)4.4f)) *
                                              -10430.3779296875)) *
                   0.25)) *
            amplitude);
}

struct Blk8 {
  i32 v[8];
};
i32 g_unk029f2b18;

// FUNCTION: LEGOBATMAN 0x00713ed0
i32 SetRndrBlock(Blk8 *src, i32 value) {
  (*(Blk8 *)&g_unk029f1920) = *src;
  g_unk029f2b18 = value;
  render_state.global_id += 1;
  (*(i16 *)&render_state.id_020) += 1;
  render_state.value_298 = 0;
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714110
void WindShear(NUMTX *output, NUMTX *input, i32 wind_scale, i32 wind_speed) {
  f32 shear_x;
  f32 shear_z;
  WindShearComponentsPC(&shear_x, &shear_z, wind_scale, wind_speed);
  *output = *input;
  output->m10 = input->m00 * shear_x + input->m10 + input->m20 * shear_z;
  output->m11 = input->m01 * shear_x + input->m11 + input->m21 * shear_z;
  output->m12 = input->m02 * shear_x + input->m12 + input->m22 * shear_z;
  output->m13 = shear_x * input->m03 + input->m13 + shear_z * input->m23;
}

i32 g_unk029f3f84;

// GLOBAL: LEGOBATMAN 0x029f3f80
i32 g_unk029f3f80;

// FUNCTION: LEGOBATMAN 0x007141a0
i32 Unk_007141a0(void) { return g_unk029f3f80; }

// FUNCTION: LEGOBATMAN 0x007141b0
void SetUnk029f3f84(i32 v) { g_unk029f3f84 = v; }

extern "C" void NuVec4MtxTransformVU0(void *out, void *in, void *m);

struct Unk7142e0Mtx {
  f32 t[3];
  f32 r[3][3];
};

// FUNCTION: LEGOBATMAN 0x007141c0
void FUN_007141c0(f32 *out, void *vu0m, Unk7142e0Mtx *m) {
  f32 v[3];
  f32 len;
  f32 inv;
  v[0] = (f32)(NuWindRand() - 32768.0);
  v[1] = (f32)(NuWindRand() - 32768.0);
  v[2] = (f32)(NuWindRand() - 32768.0);
  len = v[1] * v[1] + v[0] * v[0] + v[2] * v[2];
  inv = 1.0f / NuFsqrt(len);
  v[0] *= inv;
  v[1] *= inv;
  v[2] *= inv;
  out[0] = m->r[0][0] * v[0] + m->r[1][0] * v[1] + m->r[2][0] * v[2] + m->t[0];
  out[1] = m->r[0][1] * v[0] + m->r[1][1] * v[1] + m->r[2][1] * v[2] + m->t[1];
  out[2] = m->r[0][2] * v[0] + m->r[1][2] * v[1] + m->r[2][2] * v[2] + m->t[2];
  out[3] = 1.0f;
  NuVec4MtxTransformVU0(out, out, vu0m);
}

// FUNCTION: LEGOBATMAN 0x007142e0
void FUN_007142e0(f32 *out, void *vu0m, Unk7142e0Mtx *m) {
  f32 v[3];
  f32 len;
  f32 inv;
  v[0] = (f32)((NuWindRand() - 0x8000) * 3.0517578125e-05);
  v[1] = (f32)(NuWindRand() - 32768.0);
  v[2] = (f32)(NuWindRand() - 32768.0);
  len = v[1] * v[1] + v[2] * v[2];
  inv = 1.0f / NuFsqrt(len);
  v[1] *= inv;
  v[2] *= inv;
  out[0] = m->r[0][0] * v[0] + m->r[1][0] * v[1] + m->r[2][0] * v[2] + m->t[0];
  out[1] = m->r[0][1] * v[0] + m->r[1][1] * v[1] + m->r[2][1] * v[2] + m->t[1];
  out[2] = m->r[0][2] * v[0] + m->r[1][2] * v[1] + m->r[2][2] * v[2] + m->t[2];
  out[3] = 1.0f;
  NuVec4MtxTransformVU0(out, out, vu0m);
}

struct PC_HG_SHADOW_ELLIPSE { // size 0x30
  u8 pad00[4];
  i32 flags; // 0x04
  u8 pad08[0x30 - 8];
};
struct PC_HG_SHADOW_CYLINDER { // size 0x40
  u8 pad00[4];
  i32 flags; // 0x04
  u8 pad08[0x40 - 8];
};
struct PC_HG_SHADOW_GROUP { // size 0x10
  PC_HG_SHADOW_ELLIPSE *ellipses;
  PC_HG_SHADOW_CYLINDER *cylinders;
  u8 pad08[4];
  u8 ellipse_count;
  u8 cylinder_count;
  u8 pad0e;
  u8 joint_index;
};
// GLOBAL: LEGOBATMAN 0x009a7750
i32 g_unk009a7750 = 1; // saga: PCShadowSurfaceSamplingEnabled

// FUNCTION: LEGOBATMAN 0x007143f0
// from saga-pc nu2api/nu3d_includes.cpp (NuHGobjRndrRandShadowSurfacePoints)
i32 FUN_007143f0(NUHGOBJ_EVAL *object, NUMTX *world, NUMTX *joints, i32 count,
                 NUVEC *positions, i32 exclusion_mask) {
  i32 i;
  i32 total;
  PC_HG_SHADOW_GROUP *group;
  i16 counts[256];
  i32 index;
  NUMTX combined;
  f32 point[4];

  if (g_unk009a7750 == 0) {
    return 0;
  }
  if (NuCameraClipTestExtents(&object->bounds_min, &object->bounds_max, world,
                              0.0f, 0) == 0) {
    return 0;
  }
  group = object->shadow_groups;
  if (group != NULL && object->suppress_shadow_points == 0) {
    total = 0;
    for (; group->joint_index != 255; ++group) {
      for (i = 0; i < group->ellipse_count; ++i) {
        if ((group->ellipses[i].flags & 1) == 0) {
          ++total;
        }
      }
      for (i = 0; i < group->cylinder_count; ++i) {
        if ((group->cylinders[i].flags & 1) == 0) {
          ++total;
        }
      }
    }
    if (total == 0) {
      return 1;
    }
    for (i = 0; i < total; ++i) {
      counts[i] = 0;
    }
    for (i = 0; i < count; ++i) {
      ++counts[(NuWindRand() >> 8) % total];
    }
    index = 0;
    for (group = object->shadow_groups; group->joint_index != 255; ++group) {
      i32 matrix_ready;

      if (count == 0) {
        continue;
      }
      matrix_ready = 0;
      for (i = 0; i < group->ellipse_count; ++i) {
        i32 j;

        if (exclusion_mask != 0 &&
            (group->ellipses[i].flags & exclusion_mask) != 0) {
          continue;
        }
        if (counts[index] != 0) {
          if (matrix_ready == 0) {
            NuMtxMulVU0(&combined, &joints[group->joint_index], world);
            matrix_ready = 1;
          }
          for (j = 0; j < counts[index]; ++j) {
            FUN_007141c0(point, &combined, (Unk7142e0Mtx *)&group->ellipses[i]);
            --count;
            positions[count] = *(NUVEC *)point;
          }
        }
        ++index;
      }
      for (i = 0; i < group->cylinder_count; ++i) {
        i32 j;

        if (exclusion_mask != 0 &&
            (group->ellipses[i].flags & exclusion_mask) != 0) {
          continue;
        }
        if (counts[index] != 0) {
          if (matrix_ready == 0) {
            NuMtxMulVU0(&combined, &joints[group->joint_index], world);
            matrix_ready = 1;
          }
          for (j = 0; j < counts[index]; ++j) {
            FUN_007142e0(point, &combined,
                         (Unk7142e0Mtx *)&group->cylinders[i]);
            --count;
            positions[count] = *(NUVEC *)point;
          }
        }
        ++index;
      }
    }
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714770
void NuRndrAnglesZX(NUVEC *direction, NUVEC *angles) {
  NUVEC rotated;
  angles->x = NuAtan2D(direction->z, direction->y);
  NuVecRotateX(&rotated, direction, -(i32)angles->x);
  angles->z = -(f32)NuAtan2D(rotated.x, rotated.y);
}

struct Unk714980Block {
  u32 enabled; // 0x00
  u8 pad4[0x10 - 4];
  f32 f10;
  f32 f14;
  u8 pad18[0x24 - 0x18];
  f32 f24;
  u8 pad28[0x54 - 0x28];
};

// GLOBAL: LEGOBATMAN 0x029f2b30
Unk_029f2b30_s g_unk029f2b30;

// FUNCTION: LEGOBATMAN 0x007147f0
void Unk_007147f0(void) {
  if ((*(Unk714980Block *)((u8 *)&g_unk029f2b30 + 0x58)).f14 == 0.0f || (*(Unk714980Block *)((u8 *)&g_unk029f2b30 + 0x58)).f10 == 0.0f ||
      (*(Unk714980Block *)((u8 *)&g_unk029f2b30 + 0x58)).f24 == 1.0f) {
    (*(Unk714980Block *)((u8 *)&g_unk029f2b30 + 0x58)).enabled = 0;
  }
}

struct Unk714a70Block {
  i32 enabled;
  f32 f4;
  f32 f8;
  f32 fc;
  i32 f10;
  i32 f14;
};

// FUNCTION: LEGOBATMAN 0x00714840
void Unk_00714840(void) {
  if ((f32)(*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).f10 == 0.0f || (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).f4 == 0.0f ||
      (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).f8 == 0.0f) {
    (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).enabled = 0;
  }
}

#include "../numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NU_POST_SPEED_PARAMETERS { // size 0x8c
  i32 enabled;                            // 0x00
  NUMTX previous;                         // 0x04
  NUMTX current;                          // 0x44
  f32 frame_time;                         // 0x84
  f32 scale;                              // 0x88
} NU_POST_SPEED_PARAMETERS;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc legoapi/render/fx/game_deb.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
#include "nupostfilter.h"

typedef struct nurndrlibscene_s { // size 0x218
  i32 scene_id;                   // 0x000
  u32 clear_flags;                // 0x004
  u32 clear_flags_08;             // 0x008
  i32 bg_colour;                  // 0x00c
  f32 clear_alpha;                // 0x010
  f32 viewport_x;                 // 0x014
  f32 viewport_y;                 // 0x018
  f32 calc_1c;                    // 0x01c
  f32 calc_20;                    // 0x020
  u32 render_frame_flags;         // 0x024
  u32 burnout_enabled;            // 0x028
  u8 burnout_intensity;           // 0x02c
  f32 burnout_flare;              // 0x030
  f32 burnout_threshold;          // 0x034
  i32 dyn_light_count;            // 0x038
  void *dyn_light_ptr;            // 0x03c
  f32 shadow_coefficients[3];     // 0x040
  u8 opaque_4c_58[0xc];           // 0x04c

  union { // size 0x54

    struct {                 // size 0x54
      u32 bloom_enabled;     // 0x058
      u8 opaque_5c_ac[0x50]; // 0x05c
    };

    BURN_PARAMETERS burnout_parameters;
  }; // 0x058

  NU_POST_DOF_PARAMETERS dof;          // 0x0ac
  u32 texture_blend_enabled;           // 0x0c4
  i32 texture_blend_arg0;              // 0x0c8
  i32 texture_blend_arg1;              // 0x0cc
  NUVEC4 texture_blend_parameters;     // 0x0d0
  u32 motion_params_set;               // 0x0e0
  u32 motion_effect_set;               // 0x0e4
  NUMTX motion_previous;               // 0x0e8
  NUMTX motion_current;                // 0x128
  f32 motion_scale;                    // 0x168
  f32 motion_maximum;                  // 0x16c
  f32 motion_falloff;                  // 0x170
  u32 accumulation_params_set;         // 0x174
  u32 accumulation_effect_set;         // 0x178
  i32 accumulation_frames;             // 0x17c
  f32 accumulation_mode;               // 0x180
  f32 accumulation_blend;              // 0x184
  i32 accumulation_speed_enabled;      // 0x188
  NU_POST_SPEED_PARAMETERS speed_blur; // 0x18c
} NURNDRLIBSCENE;


// name is a pairing hint (saga-pc twin)
// FUNCTION: LEGOBATMAN 0x00714890
extern "C" void NuLightBurnoutEffect(i32 unused, f32 threshold, f32 intensity,
                                     f32 flare) {
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_enabled = 1;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_intensity =
      intensity <= 2.0f ? (u8)(127.0 * intensity) : 255;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_flare = flare;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_threshold = threshold;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_parameters.enabled = 1;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_parameters.intensity_mode = 0;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_parameters.source_available = 0;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_parameters.start_angle = 0.0f;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_parameters.min_intensity = 0.0f;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_parameters.end_angle = 180.0f;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_parameters.max_intensity = intensity;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_parameters.intensity = 1.0f;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_parameters.dispersion = flare;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_parameters.fragment_glow = 0.0f;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_parameters.threshold = threshold;
  if (intensity == 0.0f || threshold == 1.0f) {
    (*(NURNDRLIBSCENE *)&g_unk029f2b30).burnout_parameters.enabled = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00714980
void Unk_SetPostBlock(void *unused, Unk714980Block *src) {
  (*(Unk714980Block *)((u8 *)&g_unk029f2b30 + 0x58)) = *src;
  if ((*(Unk714980Block *)((u8 *)&g_unk029f2b30 + 0x58)).f14 == 0.0f || (*(Unk714980Block *)((u8 *)&g_unk029f2b30 + 0x58)).f10 == 0.0f ||
      (*(Unk714980Block *)((u8 *)&g_unk029f2b30 + 0x58)).f24 == 1.0f) {
    (*(Unk714980Block *)((u8 *)&g_unk029f2b30 + 0x58)).enabled = 0;
  }
}

i32 NuRndrDoingScreenGrab;

// FUNCTION: LEGOBATMAN 0x007149e0
void Unk_007149e0(Unk714a70Block *src) {
  (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)) = *src;
  if ((f32)(*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).f10 == 0.0f || (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).f4 == 0.0f ||
      (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).f8 == 0.0f) {
    (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).enabled = 0;
  }
  if (NuRndrDoingScreenGrab != 0) {
    (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).enabled = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00714a70
void Unk_SetFogParams(f32 a, f32 b, f32 c) {
  (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).f4 = a;
  (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).enabled = 1;
  (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).f14 = 0;
  (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).f8 = b;
  (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).f10 = 3;
  (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).fc = c;
  if (a == 0.0f || b == 0.0f) {
    (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).enabled = 0;
  }
  if (NuRndrDoingScreenGrab != 0) {
    (*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)).enabled = 0;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714ae0
void Unk_00714ae0(f32 near_distance, f32 far_distance) {
  f32 ratio = near_distance / (near_distance + far_distance);
  near_distance = (far_distance - near_distance) * ratio + near_distance;
  Unk_SetFogParams(1.0f,
                   (far_distance * near_distance) /
                       ((far_distance - near_distance) + far_distance),
                   near_distance);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714b40
void Unk_00714b40(f32 near_distance, f32 far_distance, f32 strength) {
  f32 ratio = near_distance / (near_distance + far_distance);
  near_distance = (far_distance - near_distance) * ratio + near_distance;
  Unk_SetFogParams(strength,
                   (far_distance * near_distance) /
                       ((far_distance - near_distance) + far_distance),
                   near_distance);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714ba0
extern "C" void NuTextureBlendEffect(i32 arg0, i32 arg1, NUVEC4 *parameters) {
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).texture_blend_arg0 = arg0;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).texture_blend_enabled = 1;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).texture_blend_arg1 = arg1;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).texture_blend_parameters = *parameters;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714bf0
extern "C" void NuCameraMotionBlurParams(const NUMTX *current) {
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).motion_params_set = 1;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).motion_current = *current;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714c10
extern "C" void NuCameraMotionBlurEffect(const NUMTX *previous,
                                         const NUMTX *current, f32 scale,
                                         f32 maximum, f32 falloff) {
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).motion_effect_set = 1;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).motion_previous = *previous;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).motion_current = *current;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).motion_scale = scale;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).motion_maximum = maximum;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).motion_falloff = falloff;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714c60
extern "C" void NuAccumulationMotionBlurParams(i32 frames, f32 blend,
                                               f32 mode) {
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).accumulation_blend = blend;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).accumulation_params_set = 1;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).accumulation_frames = frames;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).accumulation_mode = mode;
}

// GLOBAL: LEGOBATMAN 0x029f3f5c
i32 motionBlurAccumActiveThisFrame;
// GLOBAL: LEGOBATMAN 0x029f3f60
i32 g_unk029f3f60;
// GLOBAL: LEGOBATMAN 0x029f3f6c
int nurndr_nforced_mtls;
// GLOBAL: LEGOBATMAN 0x029f3f70
i32 g_unk029f3f70;
// GLOBAL: LEGOBATMAN 0x029f3f78
i32 PS2_REZ_H;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714c90
extern "C" void NuAccumulationMotionBlurEffect(i32 frames, f32 blend, f32 mode,
                                               i32 speed_enabled) {
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).accumulation_blend = blend;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).accumulation_params_set = 1;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).accumulation_effect_set = 1;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).accumulation_frames = frames;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).accumulation_mode = mode;
  (*(NURNDRLIBSCENE *)&g_unk029f2b30).accumulation_speed_enabled = speed_enabled;
  motionBlurAccumActiveThisFrame = 1;
}


// FUNCTION: LEGOBATMAN 0x00714cd0
void UpdateShadowFlag(void) {
  if ((g_PCSettings.shadow_method == 2 &&
       ((char)g_PCSettings.shadows_enabled)) ||
      g_PCSettings.dynamic_light_quality == 2) {
    g_unk029f2b30.f_3c = 1;
  } else {
    g_unk029f2b30.f_3c = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714d10
extern "C" void NuRndrSetShadowCoefficient(i32 index, f32 value) {
  switch (index) {
  case 0:
    (*(NURNDRLIBSCENE *)&g_unk029f2b30).shadow_coefficients[0] = value;
    break;
  case 1:
    (*(NURNDRLIBSCENE *)&g_unk029f2b30).shadow_coefficients[1] = value;
    break;
  case 2:
    (*(NURNDRLIBSCENE *)&g_unk029f2b30).shadow_coefficients[2] = value;
    break;
  default:
    Unk_006fceb0();
    break;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714d50
extern "C" void NuDynamicLightingGetParameterfv(i32 parameter, f32 *out) {
  switch (parameter) {
  case 0:
    *out = (*(NURNDRLIBSCENE *)&g_unk029f2b30).shadow_coefficients[0];
    break;
  case 1:
    *out = (*(NURNDRLIBSCENE *)&g_unk029f2b30).shadow_coefficients[1];
    break;
  case 2:
    *out = (*(NURNDRLIBSCENE *)&g_unk029f2b30).shadow_coefficients[2];
    break;
  default:
    Unk_006fceb0();
    break;
  }
}

struct Unk714d90Params {
  f32 v[7];
  i32 f1c;
  i32 enabled; // 0x20
};
// GLOBAL: LEGOBATMAN 0x009a6eac
i32 g_unk009a6eac = 1;

// FUNCTION: LEGOBATMAN 0x00714d90
void Unk_00714d90(Unk714d90Params *p) {
  if (g_unk009a6eac) {
    bool neutral = false;
    if (p->enabled && p->v[0] == 1.0f && p->v[1] == 1.0f && p->v[2] == 1.0f &&
        p->v[3] == 1.0f && p->v[4] == 0.5f && p->v[5] == 0.5f &&
        p->v[6] == 0.5f) {
      neutral = true;
    }
    (*(Unk714d90Params *)((u8 *)&g_unk029f2b30 + 0x218)) = *p;
    if (neutral) {
      (*(Unk714d90Params *)((u8 *)&g_unk029f2b30 + 0x218)).enabled = 0;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714e20
void NuLightSpeedBlurOldCameraPos(NUMTX *camera) {
  NU_POST_SPEED_PARAMETERS *parameters = &(*(NURNDRLIBSCENE *)&g_unk029f2b30).speed_blur;
  parameters->current = *camera;
  NuMtxInv(&parameters->current, &parameters->current);
}


struct Unk714e50Params {
  i32 v[7];
};

// FUNCTION: LEGOBATMAN 0x00714e50
void SetUnk029f2d6c(Unk714e50Params *p) {
  (*(Unk714e50Params *)((u8 *)&g_unk029f2b30 + 0x23c)) = *p;
  g_unk029f2b30.f_254 = 1;
}

// FUNCTION: LEGOBATMAN 0x00714e70
void SetUnk029f2d88(i32 v) { g_unk029f2b30.f_258 = v; }

struct Unk029f2cbcBlur;

// FUNCTION: LEGOBATMAN 0x00713a10
i32 FUN_00713a10(void) {
  g_unk029f2b30.f_8 = 0;
  g_unk029f2b30.f_40 = 0.0f;
  g_unk029f2b30.f_4 = 0;
  g_unk029f2b30.f_24 = 0;
  g_unk029f2b30.f_28 = 0;
  *(i32 *)&(*(Unk714980Block *)((u8 *)&g_unk029f2b30 + 0x58)) = 0;
  g_unk029f2b30.f_38 = 0;
  g_unk029f2b30.f_3c = 0;
  g_unk029f2b30.f_4c = 0;
  g_unk029f2b30.f_50 = 0;
  g_unk029f2b30.f_54 = 0;
  *(i32 *)&(*(Unk714a70Block *)((u8 *)&g_unk029f2b30 + 0xac)) = 0;
  g_unk029f2b30.f_c4 = 0;
  g_unk029f2b30.f_e4 = 0;
  g_unk029f2b30.f_e0 = 0;
  g_unk029f2b30.f_178 = 0;
  g_unk029f2b30.f_174 = 0;
  (*(i32 *)&(*(Unk029f2cbcBlur *)((u8 *)&g_unk029f2b30 + 0x18c))) = 0;
  g_unk029f2b30.f_238 = 0;
  g_unk029f2b30.f_254 = 0;
  g_unk029f2b30.f_258 = 0;
  g_unk029f2b30.f_0 = -1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00713a90
i32 NuRndrBeginScene(i32) { return FUN_00713a10(); }

// FUNCTION: LEGOBATMAN 0x00713aa0
i32 FUN_00713aa0(i32, i32, i32) { return FUN_00713a10(); }

// FUNCTION: LEGOBATMAN 0x00713ab0
void Unk_00713ab0(void) { g_unk029f2b30.f_24 = 1; }

// GLOBAL: LEGOBATMAN 0x009a6ea0
i32 g_unk009a6ea0 = 13;

// FUNCTION: LEGOBATMAN 0x00714e80
void Unk_00714e80(i32 value) { g_unk009a6ea0 = value; }

// GLOBAL: LEGOBATMAN 0x029f3f7c
f32 g_unk029f3f7c;

// FUNCTION: LEGOBATMAN 0x00714e90
void Unk_00714e90(f32 value) { g_unk029f3f7c = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714ea0
extern "C" f32 NuCeilf(f32 value) {
  f32 result = (i32)value;
  if (result < value) {
    result += 1.0f;
  }
  return result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714ee0
extern "C" f32 NuRndrClampf(f32 value, f32 minimum, f32 maximum) {
  return value < minimum ? minimum : (value > maximum ? maximum : value);
}

struct Unk714f20Cam {
  char pad0[0x40];
  u32 flags;
  char pad44[0x268 - 0x44];
  u8 lightBits;
};

struct Unk714f20Col {
  u32 r, g, b;
  f32 a;
};

struct Unk714f20Light {
  i32 type;
  u8 active;
  char pad5[0x1b];
  Unk714f20Col col;
  char pad30[0x10];
  f32 nearDist;
  f32 farDist;
  char pad48[0x9c - 0x48];
  f32 pos[3];
  f32 spot;
  char padac[0xe4 - 0xac];
  numtx_s mtx;
};

struct NuPostFilterGen;
NuPostFilterGen *g_unk029f3e08;

// stand-ins for the two in numainfilter_gen_unk.cpp: VC8 keeps ecx across them
static __declspec(noinline) i32 Unk_006ff520(void) {
  if (g_unk029f3e08 != 0)
    return *(i32 *)((char *)g_unk029f3e08 + 0x50);
  return 0;
}

static __declspec(noinline) Unk714f20Light **Unk_006ff530(void) {
  if (g_unk029f3e08 != 0)
    return *(Unk714f20Light ***)((char *)g_unk029f3e08 + 0x4c);
  return 0;
}

struct Unk714f20Vec {
  f32 x, y, z, w;
};
struct Unk714f20Spot {
  Unk714f20Vec pos;
  Unk714f20Col col;
  f32 extra[4];
  numtx_s mtx;
};
struct Unk714f20Buf {
  Unk714f20Vec pointPos[4];
  Unk714f20Col pointCol[4];
  f32 pointExtra[4];
  Unk714f20Spot spot;
};
// GLOBAL: LEGOBATMAN 0x02a10a60
Unk714f20Buf g_unk02a10a60;

// FUNCTION: LEGOBATMAN 0x00714f20
void FUN_00714f20(i32 a, f32 *v) {
  Unk714f20Cam *cam = (Unk714f20Cam *)a;
  if (cam != 0 && g_unk029dcc24 == 1 && (cam->flags & 0xf) != 0) {
    u32 mode = (cam->flags >> 14) & 3;
    if (mode != 0 && mode != 2) {
      i32 count = Unk_006ff520();
      Unk714f20Light **lights = Unk_006ff530();
      i32 nPoint = 0;
      i32 nSpot = 0;
      i32 maxPoint = (cam->lightBits >> 4) & 7;
      u8 spotBit = cam->lightBits & 0x80;
      i32 maxSpot = 0 < spotBit;
      memset(&g_unk02a10a60, 0, sizeof(g_unk02a10a60));
      for (i32 i = 0; i != count; i++) {
        Unk714f20Light *l = lights[i];
        if (l != 0 && l->active != 0) {
          if (l->type == 1) {
            if (nPoint < maxPoint) {
              g_unk02a10a60.pointPos[nPoint].x = l->pos[0];
              g_unk02a10a60.pointPos[nPoint].y = l->pos[1];
              g_unk02a10a60.pointPos[nPoint].z = l->pos[2];
              g_unk02a10a60.pointPos[nPoint].w = l->nearDist;
              g_unk02a10a60.pointCol[nPoint] = l->col;
              g_unk02a10a60.pointCol[nPoint].a =
                  1.0f / (l->farDist - l->nearDist);
              g_unk02a10a60.pointExtra[nPoint] = l->spot;
              nPoint++;
            }
          } else if (l->type == 2 && nSpot < maxSpot) {
            g_unk02a10a60.spot.pos.x = l->pos[0];
            g_unk02a10a60.spot.pos.y = l->pos[1];
            g_unk02a10a60.spot.pos.z = l->pos[2];
            g_unk02a10a60.spot.pos.w = l->nearDist;
            g_unk02a10a60.spot.col = l->col;
            g_unk02a10a60.spot.col.a = 1.0f / (l->farDist - l->nearDist);
            g_unk02a10a60.spot.extra[0] = l->spot;
            g_unk02a10a60.spot.mtx = l->mtx;
            nSpot++;
          }
        }
      }
      if (nPoint != 0)
        FUN_00692d10(0x65, &g_unk02a10a60);
      if (nSpot != 0)
        FUN_00692d10(0x69, &g_unk02a10a60.spot);
    }
  }
}

// nu2api/nu3d/nu3d_includes.cpp: placed by tools/new.py; file name unproven.


#include "../../batman/cnuconsole_unk_vars.h"
#include "../nucore/common.h"
#include "../nucore/nuthread.h"
#include "../nulgt_unk_vars.h"
#include "../numath/nufloat.h"
#include "../numath/nutrig.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4_state.h"
#include "nu3d_types.h"
#include <string.h>

#include "../../batman/cnuconsole_unk_api.h"
#include "../../batman/pc/d3dCore.h"
#include "../../batman/pcsettings.h"
#include "../gamelib/listman_gen_api.h"
#include "../nucore/numem_unk_api.h"
#include "../nucore/nupad_gen_api.h"
#include "../nucore/pc/nufile_pc_api.h"
#include "../nulgt_unk_api.h"
#include "../numath/nutrig_gen_api.h"
#include "../numath/nuvec4_unk_api.h"
#include "../numath/nuvec_unk_api.h"
#include "../nustreamprocess/nustreamprocess.h"
#include "../nuwin32/d3dCalls_unk_api.h"
#include "nuanim_gen_api.h"
#include "numtl.h"
#include "nurndrstat.h"
#include "nutex.h"
#include "pc/NuMovieGrab_PC_api.h"
#include "pc/nutex_pc_api.h"
#include "pc/nutex_pc_vars.h"
#include "unk_00528e10_api.h"
#include "unk_006f3b70_api.h"

#if 0
typedef int32_t i32;
typedef i32 NUCOLOUR32;

struct nushaderobject_s {
    NUSHADEROBJECTGLSL glsl;
    NUSHADERUSAGEMASK *usage_mask;
    i32 last_uniform_frame;   // 0x20
    void *last_light_packet;  // 0x24
    void *last_camera_packet; // 0x28
    GLSLParameter parameters[NUSHADEROBJECT_PARAMETERS_COUNT];
    // Present in both serialized objects and the original manager slot stride.
    u8 unknown_0x304[4];
};
typedef nushaderobject_s NUSHADEROBJECT;

struct nushaderobjectglsl_s {
    NUSHADEROBJECTBASE base;
    GLuint program;
    GLuint vertex_shader;
    GLuint fragment_shader;
};
typedef struct nushaderobjectglsl_s NUSHADEROBJECTGLSL;

struct GLSLParameter {
    i16 location;
    union {
        u8 element_count_and_setter;
        struct {
            u8 setter_class : 2;
            u8 element_count : 6;
        };
    };
    u8 array_size;
    u8 semantic;
    union {
        u8 type_and_flags;
        struct {
            u8 parameter_type : 4;
            u8 flags : 4;
        };
    };
    u8 reserved[2];

#ifdef __cplusplus
    void setElementsMatrix(i32 first_element, i32 count, const f32 *values) __attribute__((weak));
#endif
};

typedef struct nushadermtldesc_s {
    u32 flags; // 0x000

    i32 diffuse_map_tex_id[4];   // 0x004
    NUCOLOUR32 diffuse_color[4]; // 0x014

    f32 unknown_24;         // 0x024
    u8 unknown_28[0x0c];    // 0x028..0x033
    i32 lightmap_tex_id[2]; // 0x034
    u8 unknown_3c[0x08];    // 0x03C..0x043

    u8 blend_op2;  // 0x044 (0xff = no shader retrieval)
    u8 blend_op3;  // 0x045
    u8 blend_op4;  // 0x046
    u8 unknown_47; // 0x047

    i32 specular_map_tid;   // 0x048
    i32 normal_map_tid;     // 0x04C
    i32 envmap_cubic_tid;   // 0x050
    i32 shine_map_ps2_tid;  // 0x054
    i32 vtf_height_map_tid; // 0x058
    i32 vtf_normal_map_tid; // 0x05C

    u8 unknown_60[0x48]; // 0x060..0x0A7
    u8 unknown_a8;       // 0x0A8 (texture-count-ish, forced >= 1)
    u8 unknown_a9[0x63]; // 0x0A9..0x10B

    i32 tex_anim_data[4];       // 0x10C
    f32 tex_anim_offsets[4][2]; // 0x11C

    NUVERTEXDESCRIPTOR vtx_desc; // 0x13C

    union {
        struct {
            i16 shader_id;         // 0x140 - assigned by NuMtlUpdatePS
            i16 shader_variant_id; // 0x142 (-1 when unvarianted)
        };
        i16 shader_ids[2];
    };

    NUTEXANIMDATA tex_anim_desc[4]; // 0x144
    u8 unknown_194[4];              // 0x194..0x197
    i32 unknown_198;                // 0x198

    u8 unknown_19c[0x18]; // 0x19C..0x1B3
    u8 unknown_1b4;       // 0x1B4
    u8 filler_1b5[3];     // 0x1B5..0x1B7

    u8 flagsbits_1b8; // 0x1B8 (bitfield dword, accessed per-byte)
    u8 byte4;         // 0x1B9 (legacy name: alpha-test select bits)
    u8 flagsbits_1ba; // 0x1BA
    u8 flagsbits_1bb; // 0x1BB

    u32 field_1bc;        // 0x1BC
    u8 unknown_1c0[0x24]; // 0x1C0..0x1E3
    i32 field_1e4;        // 0x1E4
    i32 field_1e8;        // 0x1E8
    u8 unknown_1ec[0x1C]; // 0x1EC..0x207
} NUSHADERMTLDESC;

typedef struct nuvertexdescriptor_s {
    union {
        struct {
            u32 has_position : 1;

            u32 unknown_0_2 : 1;

            u32 has_normal : 1;
            u32 has_packed_normal : 1;
            u32 has_tangent : 1;
            u32 has_packed_tangent : 1;
            u32 has_binormal : 1;
            u32 has_packed_binormal : 1;

            u32 has_diffuse : 1;

            u32 unknown_1_2_4 : 2;
            u32 tex_coord_mode : 3;
            u32 unknown_1_64 : 1;
            u32 unknown_1_128 : 1;

            u32 unknown_2_1 : 1;
            u32 unknown_2_2 : 1;

            u32 has_no_transform : 1;

            u32 unknown_2_8 : 1;
            u32 unknown_2_16 : 1;
            u32 unknown_2_32 : 1;
            u32 unknown_2_64 : 1;
            u32 unknown_2_128 : 1;

            u32 unknown_3_1_2_3 : 3;
            u32 has_half_uvs : 1;
        };

        u32 flags;
    };
} NUVERTEXDESCRIPTOR;

struct nushaderobjectbase_s {
    i32 field0;
    i32 field1;
    u32 key;
    i32 field3;
};
typedef struct nushaderobjectbase_s NUSHADEROBJECTBASE;

typedef struct nutexanimdata_s {
    NUTEXANIM_MODE u_mode;
    NUTEXANIM_MODE v_mode;
    u8 padding_02[2];
    f32 u_amplitude;
    f32 v_amplitude;
    f32 u_frequency;
    f32 v_frequency;
} NUTEXANIMDATA;

enum NUTEXANIM_MODE : u8 {
    NUTEXANIM_MODE_NONE = 0,
    NUTEXANIM_MODE_LINEAR = 2,
    NUTEXANIM_MODE_SINE = 3,
    NUTEXANIM_MODE_COSINE = 4,
};

void NuShaderManagerReleaseShader(Unk00693010Shader *shader);

extern "C" NUSHADEROBJECT *NuShaderManagerGetShaderById(i32 id);

extern "C" void *NuShaderManagerRetrieveShader(NUSHADERMTLDESC *desc, void *mtl);

extern "C" void *NuShaderManagerRetrieveShaderVariant(NUSHADERMTLDESC *desc, void *mtl, i32 variant);

NuVertexFormatPS *NuGetVertexDeclaration(NUVERTEXDESCRIPTOR vtx_desc);

#endif

struct Unk00693010Shader;
void NuShaderManagerReleaseShader(Unk00693010Shader *shader);
char *Unk_006930b0(u32 index);
extern "C" void *NuShaderManagerRetrieveShader(const void *desc,
                                               const void *material);
extern "C" void *NuShaderManagerRetrieveShaderVariant(const void *desc,
                                                      const void *material,
                                                      i32 variant);
i32 FUN_007a46d0(i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x006ef910
extern "C" void NuMtlUpdatePS(NUMTL *mtl) {
  if (mtl->tex_id > 0) {
    if (mtl->shader.texture_unit_count <= 0) {
      mtl->shader.texture_unit_count = 1;
    }
    if (mtl->shader.tex_units <= 0) {
      mtl->shader.tex_units = 1;
    }
  }
  if ((mtl->attribs.word2 & 0x800000) && mtl->display_list == 0) {
    mtl->shader.is_2d = 1;
  }
  if (mtl->shader.shader_id > 0) {
    NuShaderManagerReleaseShader(
        (Unk00693010Shader *)Unk_006930b0(mtl->shader.shader_id));
  }
  if (mtl->shader.shader_variant_id > 0) {
    NuShaderManagerReleaseShader(
        (Unk00693010Shader *)Unk_006930b0(mtl->shader.shader_variant_id));
  }
  if (mtl->shader.flags1bc & 0x2000) {
    mtl->attribs.word &= 0xffff3fff;
  }
  if ((mtl->attribs.word2 & 0x800000) && mtl->display_list == 0) {
    mtl->shader.shader_id =
        *(i16 *)NuShaderManagerRetrieveShader(&mtl->shader, mtl);
  } else {
    i16 *a = (i16 *)NuShaderManagerRetrieveShaderVariant(
        &mtl->shader, mtl, d3dCore.FUN_0052bac0());
    i16 *b = (i16 *)NuShaderManagerRetrieveShaderVariant(
        &mtl->shader, mtl, d3dCore.FUN_0052bae0());
    mtl->shader.shader_id = *a;
    mtl->shader.shader_variant_id = *b;
  }
  mtl->unk2bc = FUN_007a46d0((i32)mtl->shader.vertex_format, 0);
}

void NuMtlAnimateShaderMtlTextures(f32 frame_time);

f32 FrameMaterialAnimationSpeed = 1.0f;

// from saga-pc nu2api/nu3d_pc_includes.cpp
// inline: keeps VC8 from using this body's register use in NuMtlSpecialSetUV,
// whose callee is in another object in the original.
// FUNCTION: LEGOBATMAN 0x006efa40
__declspec(noinline) inline void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer,
                                                    f32 u, f32 v) {
  mtl->shader.animation_offsets[layer][0] = u;
  mtl->shader.animation_offsets[layer][1] = v;
}

extern f32 FrameShaderMaterialAnimationTime;
extern i32 FrameShaderMaterialFirstCall;
struct UnkAnimGScene {
  char pad[0x158];
  i32 shader_texture_animation_enabled;
};
struct UnkAnimDisplay {
  char pad[0x4c];
  i32 material_count;
  NUMTL **display_materials;
  char pad2[0x24];
  UnkAnimGScene *gscene;
};
struct UnkAnimSceneList {
  i32 count;
  UnkAnimDisplay *scenes[1];
};

// FUNCTION: LEGOBATMAN 0x006efa60
void NuMtlSetShaderDesc(NUMTL *mtl, NUMTLSHADER *src) {
  mtl->shader = *src;
  f64 k = 255.0;
  f64 r = mtl->shader.diffuse_colours[0] & 0xff;
  f64 g = (mtl->shader.diffuse_colours[0] >> 8) & 0xff;
  f64 b = (mtl->shader.diffuse_colours[0] >> 16) & 0xff;
  mtl->diffuse_r = (f32)(r / k);
  mtl->diffuse_g = (f32)(g / k);
  mtl->diffuse_b = (f32)(b / k);
}

// FUNCTION: LEGOBATMAN 0x006efac0
void NuMtlAnimateShaderMtlTextures(f32 frame_time) {
  i32 i;
  FrameShaderMaterialAnimationTime += frame_time;
  if (FrameShaderMaterialFirstCall != 0) {
    for (i = 0; i < (*(UnkAnimSceneList *)&g_unk029f4018).count; ++i) {
      UnkAnimDisplay *scene = (*(UnkAnimSceneList *)&g_unk029f4018).scenes[i];
      if (scene->gscene->shader_texture_animation_enabled != 0) {
        i32 j;
        for (j = 0; j < scene->material_count; ++j) {
          NUMTL *material = scene->display_materials[j];
          i32 layer;
          for (layer = 0; layer < 4; ++layer) {
            material->shader.animation_offsets[layer][0] = 0.0f;
            material->shader.animation_offsets[layer][1] = 0.0f;
          }
        }
      }
    }
    FrameShaderMaterialFirstCall = 0;
  }
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006efb50
void NuMtlAnimate(f32 frame_time) {
  NuDisplayListAnimateMtls(frame_time * FrameMaterialAnimationSpeed);
  NuMtlAnimateShaderMtlTextures(frame_time);
}

#include "../numath/nuvec.h"

struct PS {
  u32 d[9];
};
struct MtlView {
  union {
    u16 flags;
    struct {
      i16 in_use : 1;
      i16 flag_02 : 1;
      i16 flag_04 : 1;
      i16 flag_08 : 1;
      i16 sort_layer : 8;
    };
  };
  u16 unknown_002;
  PS print_stream;
  u32 r28, r2c;
  MtlView *next;
  u32 r34, r38;
  void *display_list;
  char pad[0x2c4 - 0x40];
};

struct Unk006efb80Obj {
  char pad0[0x74];
  i16 s74;
  char pad76[0xb8 - 0x76];
  i32 f_b8;
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006efb80
i32 Unk006efb80Obj::Get() {
  if (s74 != 0)
    return s74;
  return f_b8;
}

static i32 g_unk_depth_mode;
static void FUN_006e5b20(i32 mode) {
  g_unk_depth_mode = mode;
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 1:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 2:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 8);
    break;
  case 3:
    PCDeviceSetRenderState(7, 0);
    break;
  }
}
extern i32 g_unk009d6b64;
// Stand-in for 0x006e5bb0 (lives in pc/nutex_pc.cpp): gives FUN_006efba0 its
// register convention.
static void FUN_006e5bb0(i32 mode, u32 arg) {
  if (PCDeviceStateCacheEnabled != 0 && g_unk009d6b64 == mode && mode != 10) {
    return;
  }
  PCDeviceSetRenderState(0xce, 0);
  switch (mode) {
  case 0:
  case 15:
    PCDeviceSetRenderState(0x1b, 0);
    break;
  case 1:
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 6);
    break;
  case 2:
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 2);
    break;
  case 3:
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 3);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 2);
    break;
  case 10:
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, arg);
    PCDeviceSetRenderState(0x19, 7);
    break;
  }
  g_unk009d6b64 = mode;
}
extern u32 g_unk009a21c4[4];
extern i32 g_unk029dcd9c;
extern f32 g_unk009a195c;

struct Unk006efba0Mtl {
  char pad0[0x40];
  u32 attribs;
  char pad44[0x1f0 - 0x44];
  u32 f1f0;
};

// FUNCTION: LEGOBATMAN 0x006efba0
void FUN_006efba0(Unk006efba0Mtl *m) {
  FUN_006e5b20((m->attribs >> 14) & 3);
  if (m->f1f0 & 0x100000) {
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, 2);
    PCDeviceSetRenderState(0x19, 5);
  } else {
    switch ((m->attribs >> 20) & 7) {
    case 5: {
      PCDeviceSetRenderState(0xf, 1);
      u32 a = ((m->attribs >> 23) & 0xff) * 2;
      if (a >= 0xff) {
        a = 0xff;
      }
      PCDeviceSetRenderState(0x18, a);
      PCDeviceSetRenderState(0x19, 7);
      break;
    }
    case 0:
    case 1:
      PCDeviceSetRenderState(0xf, 0);
      break;
    default:
      PCDeviceSetRenderState(0xf, 1);
      PCDeviceSetRenderState(0x18, 0);
      PCDeviceSetRenderState(0x19, 5);
      break;
    }
  }
  u32 flags = m->attribs;
  FUN_006e5bb0(flags & 0xf, (flags >> 23) & 0xff);
  switch ((m->attribs >> 12) & 3) {
  case 2:
    PCDeviceSetRenderState(0x16, 1);
    break;
  case 1:
    if (g_unk029dcd9c != 0) {
      PCDeviceSetRenderState(0x16, 3);
    } else {
      PCDeviceSetRenderState(0x16, 2);
    }
    break;
  case 0:
    if (g_unk029dcd9c != 0) {
      PCDeviceSetRenderState(0x16, 2);
    } else {
      PCDeviceSetRenderState(0x16, 3);
    }
    break;
  }
  g_unk00b109c0.f_0_2[0] = g_unk009a21c4[0];
  g_unk00b109c0.f_0_2[1] = g_unk009a21c4[1];
  g_unk00b109c0.f_0_2[2] = g_unk009a21c4[2];
  g_unk00b109c0.f_0_2[3] = g_unk009a21c4[3];
  FUN_00692d10(0x37, g_unk009a21c4);
  g_unk009a195c = -1.0f;
}

struct Unk006efcf0Obj {
  u8 pad0[0x40];
  u8 f40; // 0x40
  u8 pad41[0x9c - 0x41];
  u32 f9c; // 0x9c
  u8 pada0[0x130 - 0xa0];
  f32 f130; // 0x130
  u8 pad134[0x1b4 - 0x134];
  f32 f1b4; // 0x1b4
  u8 pad1b8[0x1f4 - 0x1b8];
  i16 f1f4; // 0x1f4
  u8 pad1f6[0x26e - 0x1f6];
  u8 f26e; // 0x26e
  u8 pad26f;
  u32 f270; // 0x270
};

struct Unk006efcf0Mtl {
  u8 pad[0x5ac];
  i32 b0 : 1;
  i32 b1 : 1;
  i32 b2 : 1;
  i32 b3 : 1;
  i32 b4 : 1;
  i32 b5 : 1;
};

// FUNCTION: LEGOBATMAN 0x006efcf0
void FUN_006efcf0(Unk006efcf0Obj *obj) {
  Unk006efcf0Mtl *mtl = (Unk006efcf0Mtl *)Unk_006930b0(obj->f1f4);
  char a = (obj->f9c & 0xffffff) != 0;

  if ((obj->f270 & 0x2000) != 0) {
    d3dCore.FUN_0052bb00(1, 1, 0);
    d3dCore.FUN_0052bb00(1, 1, 1);
    d3dCore.FUN_0052bb00(1, 1, 3);
    d3dCore.FUN_0052bb00(1, 1, 4);
  } else if ((obj->f40 & 0xf) == 0) {
    d3dCore.FUN_0052bb00(a, 0, 0);
    d3dCore.FUN_0052bb00(!mtl->b1, 0, 1);
    d3dCore.FUN_0052bb00(!mtl->b3, !mtl->b3, 3);
    d3dCore.FUN_0052bb00(mtl->b5 != 0, mtl->b5 != 0, 4);
  } else if ((obj->f26e & 1) != 0) {
    d3dCore.FUN_0052bb00(a, 1, 0);
    d3dCore.FUN_0052bb00(1, 0, 1);
    d3dCore.FUN_0052bb00(1, 1, 3);
    d3dCore.FUN_0052bb00(1, 1, 4);
  } else {
    d3dCore.FUN_0052bb00(a, 1, 0);
    d3dCore.FUN_0052bb00(!mtl->b1, 0, 1);
    d3dCore.FUN_0052bb00(!mtl->b3, 1, 3);
    d3dCore.FUN_0052bb00(mtl->b5 != 0, 1, 4);
  }
  if (g_PCSettings.use_hires != 0) {
    u32 f = obj->f270;
    if ((f & 0x100000) != 0) {
      PCDeviceSetRenderState(0x34, 0);
      return;
    }
    i32 v = (i32)(obj->f130 / 100.0 * 15.0 + 0.5);
    u32 lvl = 0;
    if (v > 0xf) {
      v = 0xf;
    }
    lvl |= v;
    if (obj->f1b4 > 0.0f) {
      if (obj->f1b4 > 0.6666667f) {
        lvl |= 0x30;
      } else if (obj->f1b4 > 1.0f / 3.0f) {
        lvl |= 0x20;
      } else {
        lvl |= 0x10;
      }
    }
    u32 y = (f >> 0x16) & 1;
    if (y != 0) {
      lvl |= 0x40;
    }
    if ((f & 0x100) != 0) {
      lvl |= 0x80;
    }
    if ((obj->f40 & 0xf) != 0 && y == 0) {
      PCDeviceSetRenderState(0x34, 0);
      return;
    }
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(0x38, 8);
    PCDeviceSetRenderState(0x37, 3);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x36, 1);
    PCDeviceSetRenderState(0x39, lvl);
    PCDeviceSetRenderState(0x3a, -1);
    PCDeviceSetRenderState(0x3b, -1);
  } else {
    PCDeviceSetRenderState(0x34, 0);
    if ((obj->f270 & 0x100) != 0) {
      d3dCore.FUN_0052bb00(0, 0, 0);
    } else {
      d3dCore.FUN_0052bb00(0, 1, 0);
    }
  }
}

struct Unk006effa0Dev {
  char pad0[0x40];
  u32 f40; // 0x40
  char pad44[0x270 - 0x44];
  u32 f270; // 0x270
};
struct Unk006f6410Obj;
// GLOBAL: LEGOBATMAN 0x029dcbf4
extern Unk006f6410Obj *g_unk029dcbf4;
// GLOBAL: LEGOBATMAN 0x009a1e20
extern char g_unk009a1e20[];
// GLOBAL: LEGOBATMAN 0x009a1e30
char g_unk009a1e30[16] = {0, 0, -128, 63, 0, 0, -128, -65,
                          0, 0, -128, 63, 0, 0, -128, 63};

// FUNCTION: LEGOBATMAN 0x006effa0
void FUN_006effa0(i32 *p) {
  g_unk029dcd9c = *p;
  Unk006effa0Dev *dev = ((Unk006effa0Dev *)g_unk029dcbf4);
  if (dev != NULL) {
    switch ((dev->f40 >> 12) & 3) {
    case 0:
      if (g_unk029dcd9c) {
        PCDeviceSetRenderState(0x16, 2);
      } else {
        PCDeviceSetRenderState(0x16, 3);
      }
      break;
    case 1:
      if (!g_unk029dcd9c) {
        PCDeviceSetRenderState(0x16, 2);
      } else {
        PCDeviceSetRenderState(0x16, 3);
      }
      break;
    }
    if (g_PCSettings.use_hires && !g_unk029dcd9c && !(dev->f270 & 0x100000) &&
        (!(dev->f40 & 0xf) || (dev->f270 & 0x400000))) {
      PCDeviceSetRenderState(0x34, 1);
    } else {
      PCDeviceSetRenderState(0x34, 0);
    }
    FUN_00692d10(0x49, g_unk029dcd9c == 1 ? g_unk009a1e30 : g_unk009a1e20);
  }
}

// FUNCTION: LEGOBATMAN 0x006f0050
void fun_00601630(MtlView *material, MtlView *source) {
  u16 in_use = material->in_use;
  u16 flag_02 = material->flag_02;
  u16 flag_04 = material->flag_04;
  u16 flag_08 = material->flag_08;
  u16 sort_layer = material->sort_layer;
  u16 unknown_002 = material->unknown_002;
  PS print_stream = material->print_stream;
  u32 r28 = material->r28;
  u32 r2c = material->r2c;
  MtlView *next = material->next;
  u32 r34 = material->r34;
  u32 r38 = material->r38;
  void *display_list = material->display_list;
  *material = *source;
  material->in_use = in_use;
  material->flag_02 = flag_02;
  material->flag_04 = flag_04;
  material->flag_08 = flag_08;
  material->sort_layer = sort_layer;
  material->unknown_002 = unknown_002;
  material->print_stream = print_stream;
  material->r28 = r28;
  material->r2c = r2c;
  material->next = next;
  material->r34 = r34;
  material->r38 = r38;
  material->display_list = display_list;
}

// FUNCTION: LEGOBATMAN 0x006f0190
void Unk_006f0190(void) {}

// FUNCTION: LEGOBATMAN 0x006f01a0
void Unk_006f01a0(void) {}

// FUNCTION: LEGOBATMAN 0x006f01b0
void Unk_006f01b0(void) {}

// FUNCTION: LEGOBATMAN 0x006f01c0
void Unk_006f01c0(void) {}

// FUNCTION: LEGOBATMAN 0x006f01d0
void Unk_006f01d0(void) {}

// FUNCTION: LEGOBATMAN 0x006f01e0
void Unk_006f01e0(NUMTL *, i32) {}

// The fog part of the render state that starts at render_state.global_id.
struct RenderStateFogView {
  i32 global_id; // 0x00
  u8 pad04[0x0e - 4];
  u16 fog_id; // 0x0e
  u8 pad10[0x240 - 0x10];
  i32 fog_packet;    // 0x240
  i32 fog_enabled;   // 0x244
  f32 fog_near;      // 0x248
  f32 fog_far;       // 0x24c
  i32 fog_colour;    // 0x250
  f32 fog_density;   // 0x254
  f32 fog_value_258; // 0x258
  f32 fog_value_25c; // 0x25c
};

static inline void NuRndrStateSetFogEnabled(i32 enabled) {
  (*(RenderStateFogView *)&render_state.global_id).fog_enabled = enabled;
  ++(*(RenderStateFogView *)&render_state.global_id).global_id;
  ++(*(RenderStateFogView *)&render_state.global_id).fog_id;
  (*(RenderStateFogView *)&render_state.global_id).fog_packet = 0;
}

static inline void NuRndrStateSetFogState(f32 near_distance, f32 far_distance,
                                          i32 colour, f32 density, f32 h,
                                          f32 i) {
  (*(RenderStateFogView *)&render_state.global_id).fog_near = near_distance;
  (*(RenderStateFogView *)&render_state.global_id).fog_far = far_distance;
  (*(RenderStateFogView *)&render_state.global_id).fog_colour = colour;
  (*(RenderStateFogView *)&render_state.global_id).fog_density = density;
  (*(RenderStateFogView *)&render_state.global_id).fog_value_258 = h;
  (*(RenderStateFogView *)&render_state.global_id).fog_value_25c = i;
  (*(RenderStateFogView *)&render_state.global_id).fog_packet = 0;
  ++(*(RenderStateFogView *)&render_state.global_id).global_id;
  ++(*(RenderStateFogView *)&render_state.global_id).fog_id;
}

// FUNCTION: LEGOBATMAN 0x006f01f0
void Unk_006f01f0(void) {}

// FUNCTION: LEGOBATMAN 0x006f0200
void Unk_006f0200(void) {}

// FUNCTION: LEGOBATMAN 0x006f0210
void Unk_006f0210(void) {}

// FUNCTION: LEGOBATMAN 0x006f0220
void FUN_006f0220(f32 a, f32 b, i32 c, i32 d, i32 e, i32 f, f32 g, f32 h,
                  f32 i) {
  NuRndrStateSetFogEnabled(1);
  NuRndrStateSetFogState(a, b, c, g, h, i);
}

NUMTL *PCStartupMaterial1;
NUMTL *PCStartupMaterial2;

// FUNCTION: LEGOBATMAN 0x006f02a0
void Unk_006f02a0(void) {}

// FUNCTION: LEGOBATMAN 0x006f02b0
void Unk_006f02b0(void) {}

// FUNCTION: LEGOBATMAN 0x006f02c0
void Unk_006f02c0(void) {}

// GLOBAL: LEGOBATMAN 0x00b097c0
f32 g_unk00b097c0;
// GLOBAL: LEGOBATMAN 0x02995e4c
extern f32 g_unk02995e4c;

// FUNCTION: LEGOBATMAN 0x006f02d0
void Unk_006f02d0(f32 a, f32 b) {
  g_unk00b097c0 = a;
  g_unk02995e4c = b;
}

// GLOBAL: LEGOBATMAN 0x029dcdbc
extern i32 g_unk029dcdbc;
// GLOBAL: LEGOBATMAN 0x029dcdb8
extern i32 g_unk029dcdb8;

// FUNCTION: LEGOBATMAN 0x006f02f0
void Unk_006f02f0(void) {
  g_unk029dcdbc = 0;
  g_unk029dcdb8 = 0;
}

// FUNCTION: LEGOBATMAN 0x006f0300
void NuRndrInitStartupMaterials(void) {
  PCStartupMaterial1 = NuMtlCreate(1);
  PCStartupMaterial1->diffuse_b = PCStartupMaterial1->diffuse_g =
      PCStartupMaterial1->diffuse_r = 1.0f;
  PCStartupMaterial1->attribs.word =
      (PCStartupMaterial1->attribs.word & ~0x1000u) | 0x2000u;
  PCStartupMaterial1->attribs.word =
      (PCStartupMaterial1->attribs.word & ~0x8000u) | 0x4000u;
  PCStartupMaterial1->opacity = 0.999f;
  PCStartupMaterial1->attribs.word =
      (PCStartupMaterial1->attribs.word & 0xfffffff1u) | 1u;
  PCStartupMaterial1->attribs.word2 =
      (PCStartupMaterial1->attribs.word2 & ~2u) | 1u;
  PCStartupMaterial1->attribs.word =
      (PCStartupMaterial1->attribs.word & ~0x200u) | 0x100u;
  PCStartupMaterial1->attribs.word =
      (PCStartupMaterial1->attribs.word & ~0x800u) | 0x400u;
  PCStartupMaterial1->attribs.word =
      (PCStartupMaterial1->attribs.word & ~0x10000u) | 0x20000u;
  PCStartupMaterial1->tex_id = 0;
  PCStartupMaterial1->sort_priority = 0x100;
  NuMtlUpdate(PCStartupMaterial1);

  PCStartupMaterial2 = NuMtlCreate(1);
  PCStartupMaterial2->diffuse_b = PCStartupMaterial2->diffuse_g =
      PCStartupMaterial2->diffuse_r = 1.0f;
  PCStartupMaterial2->attribs.word =
      (PCStartupMaterial2->attribs.word & ~0x1000u) | 0x2000u;
  PCStartupMaterial2->attribs.word =
      (PCStartupMaterial2->attribs.word & ~0x8000u) | 0x4000u;
  PCStartupMaterial2->opacity = 0.999f;
  PCStartupMaterial2->attribs.word =
      (PCStartupMaterial2->attribs.word & 0xfffffff2u) | 2u;
  PCStartupMaterial2->attribs.word2 =
      (PCStartupMaterial2->attribs.word2 & ~2u) | 1u;
  PCStartupMaterial2->attribs.word =
      (PCStartupMaterial2->attribs.word & ~0x200u) | 0x100u;
  PCStartupMaterial2->attribs.word =
      (PCStartupMaterial2->attribs.word & ~0x800u) | 0x400u;
  PCStartupMaterial2->attribs.word =
      (PCStartupMaterial2->attribs.word & ~0x10000u) | 0x20000u;
  PCStartupMaterial2->tex_id = 0;
  PCStartupMaterial2->sort_priority = 0x100;
  NuMtlUpdate(PCStartupMaterial2);
}

// FUNCTION: LEGOBATMAN 0x006f04e0
i32 Unk_006f04e0(i32, i32) { return 0; }

typedef struct NUGSCN_s NUGSCN;

// Scene upload buffer (nugscn_dlist.cpp): start / cursor / end of the
// temporary read buffer.
// GLOBAL: LEGOBATMAN 0x029dcdd8
extern u8 *g_unk029dcdd8;
// GLOBAL: LEGOBATMAN 0x029dcddc
extern u8 *g_unk029dcddc;
// GLOBAL: LEGOBATMAN 0x029dcde0
extern u8 *g_unk029dcde0;
// GLOBAL: LEGOBATMAN 0x009a1e70
i32 g_unk009a1e70 = 0x2800000;
// GLOBAL: LEGOBATMAN 0x00b109a8
extern u32 g_unkb109a8;
// GLOBAL: LEGOBATMAN 0x00b109a8
Unk_00b109a8_s g_unk00b109a8;
// GLOBAL: LEGOBATMAN 0x00b109b8
extern u32 g_unkb109b8;

struct Unk6f0520Buf;
struct Unk6f0520BufVtbl {
  void *pad0[11];
  i32(__stdcall *Lock)(Unk6f0520Buf *self, u32 offset, u32 size, void **data,
                       u32 flags);
  i32(__stdcall *Unlock)(Unk6f0520Buf *self);
};
struct Unk6f0520Buf {
  Unk6f0520BufVtbl *vtbl;
};
struct Unk6f0520Entry {
  u8 pad0[0x2c];
  u32 flags; // 0x2c
  u8 pad30[0x44 - 0x30];
  u32 size; // 0x44
};
struct Unk6f0520Scene {
  u8 pad0[4];
  u32 count;              // 0x04
  Unk6f0520Entry **items; // 0x08
};
struct Unk6f0520Hdr {
  i32 width;
  u32 words[4];
  u32 size; // 0x14
};

void Unk_006e40e0(void);
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource);
extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format,
                                          i32 pool, void **resource,
                                          HANDLE *shared_handle);
struct Unk6e6920Info;
struct Unk6e6920Tex;
struct IDirect3DTexture9;
void FUN_006e6920(Unk6e6920Info *info, Unk6e6920Tex *tex, u32 size,
                  IDirect3DTexture9 **out);

// FUNCTION: LEGOBATMAN 0x006f0500
void Unk_006f0500(void) {}

// FUNCTION: LEGOBATMAN 0x006f0510
void Unk_006f0510(void) {}
// Table counts and pointers of the scene being uploaded, cleared as one block.
struct SceneVideoResources {
  u16 vertex_buffer_count;
  void **vertex_buffers; // 0x04
  u16 index_buffer_count;
  void **index_buffers; // 0x0c
  u16 texture_count;
  void **textures; // 0x14
};
// Stand-in for 0x006e40e0 (nufile_pc.cpp): the visible empty
// body lets VC8 keep registers across the call.
static void NuPtlDmaSlotsExhausted006e40e0(...) {
  i32 length;
  i32 *out = &length;
  *out = 0;
}

// FUNCTION: LEGOBATMAN 0x006f0520
i32 FUN_006f0520(VARIPTR *cursor, VARIPTR end, i32 file, void *a4,
                 Unk6f0520Scene *scene) {
  i32 section_size;
  i32 bytes_read;
  u32 i;
  u8 *data;
  i32 total_size;
  section_size = 0;
  // Exact, but this spelling is a guess: the last error path (the index data
  // does not fit) jumps back to a block up here. Written in place like the
  // other six, the merged error tail ends up in the middle of the function
  // instead of at its end.
  if (false) {
  fail:
    Unk_006e40c0(a4);
    return -1;
  }
  if (g_unk029dcdd8 == 0) {
    g_unk029dcdd8 =
        (u8 *)NuMemAllocFn(g_unk009a1e70,
                           "c:\\tt\\legobatman1_clean\\batman_"
                           "resub2\\nu2api\\nu3d\\pc\\nugscn_dlist.cpp",
                           0x49);
    g_unk029dcde0 = g_unk029dcdd8 + g_unk009a1e70;
  }
  g_unk029dcddc = g_unk029dcdd8;
  memset(&(*(SceneVideoResources *)&g_unk00b109a8), 0, sizeof((*(SceneVideoResources *)&g_unk00b109a8)));
  bytes_read = NuFileRead(file, &section_size, 4);
  if (scene != 0) {
    (*(SceneVideoResources *)&g_unk00b109a8).texture_count = (u16)scene->count;
    (*(SceneVideoResources *)&g_unk00b109a8).textures = (void **)g_unk029dcddc;
    g_unk029dcddc += scene->count * 4;
    memset((*(SceneVideoResources *)&g_unk00b109a8).textures, 0, scene->count * 4);
    for (i = 0; i != scene->count; i++) {
      Unk6f0520Entry *entry = scene->items[i];
      data = g_unk029dcddc;
      g_unk029dcddc += entry->size;
      bytes_read += NuFileRead(file, data, entry->size);
      if (entry->flags & 8) {
        (*(SceneVideoResources *)&g_unk00b109a8).textures[i] = 0;
        NudxFw_D3DBeginCriticalSection();
        PCDeviceUnk005313f0(
            data, entry->size,
            (IDirect3DCubeTexture9 **)&(*(SceneVideoResources *)&g_unk00b109a8).textures[i]);
        NudxFw_D3DEndCriticalSection();
        i += 5;
      } else {
        (*(SceneVideoResources *)&g_unk00b109a8).textures[i] = 0;
        FUN_006e6920((Unk6e6920Info *)entry, (Unk6e6920Tex *)data, entry->size,
                     (IDirect3DTexture9 **)&(*(SceneVideoResources *)&g_unk00b109a8).textures[i]);
      }
      g_unk029dcddc -= entry->size;
    }
  } else {
    bytes_read += NuFileRead(file, &(*(SceneVideoResources *)&g_unk00b109a8).texture_count, 2);
    (*(SceneVideoResources *)&g_unk00b109a8).textures = (void **)g_unk029dcddc;
    g_unk029dcddc += (*(SceneVideoResources *)&g_unk00b109a8).texture_count * 4;
    if (g_unk029dcddc >= g_unk029dcde0) {
      Unk_006e40c0(a4);
      return -1;
    }
    memset((*(SceneVideoResources *)&g_unk00b109a8).textures, 0,
           (*(SceneVideoResources *)&g_unk00b109a8).texture_count * 4);
    for (i = 0; i != (*(SceneVideoResources *)&g_unk00b109a8).texture_count; i++) {
      Unk6f0520Hdr hdr;
      bytes_read += NuFileRead(file, &hdr, 0x18);
      if (hdr.size == 0) {
        (*(SceneVideoResources *)&g_unk00b109a8).textures[i] = 0;
        if (hdr.width < 0) {
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 1] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 2] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 3] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 4] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 5] = 0;
          i += 5;
        }
      } else if (hdr.width == 0) {
        NuPtlDmaSlotsExhausted006e40e0();
        (*(SceneVideoResources *)&g_unk00b109a8).textures[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += hdr.size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          Unk_006e40c0(a4);
          return -1;
        }
        bytes_read += NuFileRead(file, data, hdr.size);
        if (hdr.width < 0) {
          hdr.width = -hdr.width;
          NudxFw_D3DBeginCriticalSection();
          PCDeviceUnk005313f0(
              data, hdr.size,
              (IDirect3DCubeTexture9 **)&(*(SceneVideoResources *)&g_unk00b109a8).textures[i]);
          NudxFw_D3DEndCriticalSection();
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 1] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 2] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 3] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 4] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 5] = 0;
          i += 5;
        } else {
          i32 skip = 0;
          if (g_PCSettings.texture_quality == 0)
            skip = 1;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i] = 0;
          NudxFw_D3DBeginCriticalSection();
          PCDeviceCreateTextureFromMemoryEx(data, hdr.size, -3, -3, -1, 0, 0, 1,
                                            -1, ((skip & 0x1f) << 26) | 5, 0, 0,
                                            0,
                                            &(*(SceneVideoResources *)&g_unk00b109a8).textures[i]);
          NudxFw_D3DEndCriticalSection();
          if ((*(SceneVideoResources *)&g_unk00b109a8).textures[i] == 0) {
            Unk_006e40c0(a4);
            return -1;
          }
        }
        g_unk029dcddc -= hdr.size;
      }
    }
  }
  {
    void *locked = 0;
    bytes_read +=
        NuFileRead(file, &(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffer_count, 2);
    (*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers = (void **)g_unk029dcddc;
    g_unk029dcddc += (*(SceneVideoResources *)&g_unk00b109a8).vertex_buffer_count * 4;
    if (g_unk029dcddc >= g_unk029dcde0) {
      Unk_006e40c0(a4);
      return -1;
    }
    for (i = 0; i != (*(SceneVideoResources *)&g_unk00b109a8).vertex_buffer_count; i++) {
      u32 size = 0;
      bytes_read += NuFileRead(file, &size, 4);
      if (size == 0) {
        NuPtlDmaSlotsExhausted006e40e0();
        (*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          Unk_006e40c0(a4);
          return -1;
        }
        bytes_read += NuFileRead(file, data, size);
        NudxFw_D3DBeginCriticalSection();
        PCDeviceCreateVertexBuffer(size, 0, 0, 1,
                                   &(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i]);
        ((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i])
            ->vtbl->Lock(
                (Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i], 0, 0,
                &locked, 0);
        memcpy(locked, data, size);
        ((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i])
            ->vtbl->Unlock(
                (Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i]);
        NudxFw_D3DEndCriticalSection();
        g_unk029dcddc -= size;
      }
    }
  }
  {
    void *locked = 0;
    bytes_read +=
        NuFileRead(file, &(*(SceneVideoResources *)&g_unk00b109a8).index_buffer_count, 2);
    (*(SceneVideoResources *)&g_unk00b109a8).index_buffers = (void **)g_unk029dcddc;
    g_unk029dcddc += (*(SceneVideoResources *)&g_unk00b109a8).index_buffer_count * 4;
    if (g_unk029dcddc >= g_unk029dcde0) {
      Unk_006e40c0(a4);
      return -1;
    }
    for (i = 0; i != (*(SceneVideoResources *)&g_unk00b109a8).index_buffer_count; i++) {
      u32 size = 0;
      bytes_read += NuFileRead(file, &size, 4);
      if (size == 0) {
        NuPtlDmaSlotsExhausted006e40e0();
        (*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          goto fail;
        }
        bytes_read += NuFileRead(file, data, size);
        NudxFw_D3DBeginCriticalSection();
        PCDeviceCreateIndexBuffer(size, 0, 0x65, 1,
                                  &(*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i], 0);
        ((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i])
            ->vtbl->Lock((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i],
                         0, 0, &locked, 0);
        memcpy(locked, data, size);
        ((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i])
            ->vtbl->Unlock(
                (Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i]);
        NudxFw_D3DEndCriticalSection();
        g_unk029dcddc -= size;
      }
    }
  }
  total_size = section_size + 4;
  if (bytes_read < total_size) {
    for (i32 n = 0; n != total_size - bytes_read; n++) {
      u8 padding;
      NuFileRead(file, &padding, 1);
    }
  }
  return total_size;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727670
extern "C" void NuRndrAnglesBetweenPoints(NUVEC *direction, f32 *pitch,
                                          f32 *yaw) {
  *yaw = (f32)NuAtan2D(direction->x, direction->z);
  *pitch = (f32)NuAtan2D(-direction->y, NuFsqrt(direction->x * direction->x +
                                                direction->z * direction->z));
}

// FUNCTION: LEGOBATMAN 0x007276e0
void FUN_007276e0(NUVEC *v, f32 a, f32 b) {
  i32 ia = (i32)a;
  f32 sA = NuSinApprox(ia);
  f32 cA = NuSinApprox(ia + 0x4000);
  i32 ib = (i32)b;
  f32 sB = NuSinApprox(ib);
  f32 cB = NuSinApprox(ib + 0x4000);
  f32 t = v->y * sA + v->z * cA;
  v->y = v->y * cA - v->z * sA;
  v->z = t * cB - v->x * sB;
  v->x = v->x * cB + t * sB;
}

extern NUVEC g_NumtlUnk_29f1968[8];

// FUNCTION: LEGOBATMAN 0x00727790
void FUN_00727790(NUVEC *direction) {
  NUVEC angles; // x = pitch, y = yaw
  f32 length;
  i32 i;
  NuRndrAnglesBetweenPoints(direction, &angles.x, &angles.y);
  if (angles.x < 8192.0f) {
    angles.x = 8192.0f;
  }
  length = NuFsqrt(direction->x * direction->x + direction->y * direction->y +
                   direction->z * direction->z);
  direction->x = 0.0f;
  direction->y = 0.0f;
  direction->z = length;
  FUN_007276e0(direction, angles.x, angles.y);
  for (i = 0; i < 8; i++) {
    i32 angle = i * 0x10000 / 8;
    g_NumtlUnk_29f1968[i].x = NuSinApprox(angle + 0x4000);
    g_NumtlUnk_29f1968[i].y = -NuSinApprox(angle);
    g_NumtlUnk_29f1968[i].z = 0.0f;
    FUN_007276e0(&g_NumtlUnk_29f1968[i], angles.x, angles.y);
  }
}

// Shadow-volume packet queued per instance; a new sequence starts a new caster.
struct Unk29e6960Packet {
  NUMTX matrix;    // 0x00
  char *ellipses;  // 0x40
  char *cylinders; // 0x44
  void **edges;    // 0x48
  NUVEC direction; // 0x4c
  f32 pad58;
  f32 near_value;    // 0x5c
  f32 far_value;     // 0x60
  u8 ellipse_count;  // 0x64
  u8 cylinder_count; // 0x65
  u8 edge_count;     // 0x66
  u8 sequence;       // 0x67
};

struct PC_HG_SHADOW_PACKET;
// GLOBAL: LEGOBATMAN 0x029e6960
Unk_029e6960_s g_unk029e6960;
// GLOBAL: LEGOBATMAN 0x029f4630
extern i32 g_unk029f4630;
// GLOBAL: LEGOBATMAN 0x029f2b14
extern i32 g_unk029f2b14;
// GLOBAL: LEGOBATMAN 0x029f3d50
extern NUVEC g_unk029f3d50;

struct Unk7258f0Cyl;
struct Unk7272d0Face;
struct nuvec4_s;
void FUN_007258f0(Unk7258f0Cyl *cylinder, NUMTX *matrix, NUVEC *offset);
void FUN_00726b80(NUVEC *axes, NUMTX *matrix, NUVEC *offset, f32 near_value,
                  f32 far_value);
void FUN_007272d0(NUMTX *matrix, Unk7272d0Face *face, nuvec4_s *verts,
                  NUVEC *light);

// FUNCTION: LEGOBATMAN 0x00727880
void FUN_00727880(i32, i32) {
  NUVEC offset;
  f32 near_value;
  f32 far_value;
  f32 distance;
  f32 low;
  f32 high;
  i32 visible = 0;
  g_unk029f2b14 = 0;
  i32 sequence = -1;
  i32 mode = 1;
  for (i32 i = 0; i < g_unk029f4630; i++) {
    if (((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].sequence != sequence) {
      sequence = ((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].sequence;
      low = 10000000.0f;
      high = -10000000.0f;
      near_value = ((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].near_value;
      far_value = ((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].far_value;
      distance = (((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].matrix.m30 -
                  g_unk029f3d50.x) *
                     (((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].matrix.m30 -
                      g_unk029f3d50.x) +
                 (((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].matrix.m31 -
                  g_unk029f3d50.y) *
                     (((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].matrix.m31 -
                      g_unk029f3d50.y) +
                 (((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].matrix.m32 -
                  g_unk029f3d50.z) *
                     (((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].matrix.m32 -
                      g_unk029f3d50.z);
      if (distance >= far_value * far_value) {
        visible = 0;
        continue;
      }
      visible = 1;
      if (((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].direction.x >= 65536.0f) {
        offset.x = 0.0f;
        offset.y = -1.0f;
        offset.z = 0.0f;
        FUN_00727790(&offset);
        offset.y = -4.0f;
        if (mode != 5 &&
            ((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].direction.z == 0.0f) {
          mode = 5;
        }
        low = ((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].direction.y;
        high = ((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].direction.z;
      } else {
        offset.x = ((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].direction.x;
        offset.y = ((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].direction.y;
        offset.z = ((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].direction.z;
        if (mode != 1) {
          mode = 1;
        }
        FUN_00727790(&offset);
        offset.x *= 4.0;
        offset.y *= 4.0;
        offset.z *= 4.0;
      }
      if (distance > near_value * near_value) {
        distance = NuFsqrt(distance);
      }
    } else if (visible == 0) {
      continue;
    }
    if (((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].cylinders != NULL) {
      for (i32 j = 0;
           j < ((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].cylinder_count; j++) {
        FUN_007258f0((Unk7258f0Cyl *)(((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i]
                                          .cylinders +
                                      j * 0x40),
                     &((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].matrix,
                     &offset);
      }
    }
    if (((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].ellipses != NULL) {
      for (i32 j = 0;
           j < ((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].ellipse_count; j++) {
        FUN_00726b80(
            (NUVEC *)(((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].ellipses +
                      j * 0x30),
            &((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].matrix, &offset, low,
            high);
      }
    }
    if (((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].edges != NULL) {
      for (i32 j = 0; j < ((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].edge_count;
           j++) {
        FUN_007272d0(
            &((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].matrix,
            (Unk7272d0Face *)((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].edges[0],
            (nuvec4_s *)((Unk29e6960Packet *)((PC_HG_SHADOW_PACKET *)&g_unk029e6960))[i].edges[1],
            &offset);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00727b10
static void Nu3dIncludesMtlSetDefaults(NUMTL *mtl) {
  mtl->diffuse_r = 1.0f;
  mtl->diffuse_g = 1.0f;
  mtl->diffuse_b = 1.0f;
  mtl->opacity = 1.0f;
  mtl->attribs.word = (mtl->attribs.word & 0xbf9e2fd0) | 0x3f962010;
  mtl->attribs.word2 |= 0x10;
}

// Keeps Nu3dIncludesMtlSetDefaults alive and static until its callers are in
// this file.
void Unk_InlineUser_00727b10(NUMTL *mtls) {
  Nu3dIncludesMtlSetDefaults(mtls);
  Nu3dIncludesMtlSetDefaults(mtls + 1);
}

// The material pool and its size. Only NuMtlInitEx (0x007349e0) and the
// allocator below use them; both compile to the original only with them private
// to the file.
// GLOBAL: LEGOBATMAN 0x029ee864
static NUMTL *g_unk029ee864;
// GLOBAL: LEGOBATMAN 0x029f189c
static i32 g_unk029f189c;

// Keeps the calls to the empty hook alive.

#include "numtl_inline.h"

// FUNCTION: LEGOBATMAN 0x00727b40
extern "C" __declspec(noinline) void NuMtlUpdate(NUMTL *mtl) {
  NuMtlUpdateInline(mtl);
}

// GLOBAL: LEGOBATMAN 0x029f8ef0
extern NuDynamicLight g_dynamicLights[20];
// GLOBAL: LEGOBATMAN 0x029df970
extern unsigned char g_dynamicLightUsed[20];

// GLOBAL: LEGOBATMAN 0x029f4640
i32 numtl_renderplane;

// FUNCTION: LEGOBATMAN 0x00727b60
static NUMTL *FUN_00727b60(i32 is_3d, i32 count, u32 plane);

// FUNCTION: LEGOBATMAN 0x00727cc0
static NUMTL *FUN_00727cc0(VARIPTR *buffer, VARIPTR buffer_end, i32 is_3d) {
  NUMTL *m = (NUMTL *)((buffer->addr + 0xf) & ~0xf);
  buffer->addr = ((buffer->addr + 0xf) & ~0xf) + sizeof(*m);
  memset(m, 0, sizeof(*m));
  m->diffuse_r = 1.0f;
  m->diffuse_g = 1.0f;
  m->diffuse_b = 1.0f;
  m->opacity = 1.0f;
  m->attribs.word = (m->attribs.word & 0xbf9e2fd0) | 0x3f962010;
  m->attribs.word2 |= 0x10;
  m->flag_04 = 0;
  if (is_3d != 0) {
    NuThreadCriticalSectionBegin(g_unk029f45f4);
    if (g_unk029f44ac == 0x80) {
      NuErrorUnk006fceb0();
    } else {
      g_unk029f44b0[g_unk029f44ac] = m;
      g_unk029f44ac++;
      NuThreadCriticalSectionEnd(g_unk029f45f4);
    }
  } else {
    m->attribs.word2 |= 0x800000;
  }
  m->shader.is_2d = is_3d == 0;
  NuMtlCreatePS(m, is_3d);
  return m;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727d90
extern "C" __declspec(noinline) NUMTL *NuMtlCreate(i32 count) {
  return FUN_00727b60(0, count, numtl_renderplane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727db0
extern "C" NUMTL *NuMtlCreateEx(i32 count, u32 plane) {
  return FUN_00727b60(0, count, plane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727dd0
extern "C" NUMTL *NuMtlCreate3D(i32 count) {
  return FUN_00727b60(1, count, numtl_renderplane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727df0
extern "C" NUMTL *NuMtlCreateEx3D(i32 count, u32 plane) {
  return FUN_00727b60(1, count, plane);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727e10
extern "C" NUMTL *NuMtlCreateBuff(i32 count, VARIPTR *buffer,
                                  VARIPTR buffer_end) {
  return FUN_00727cc0(buffer, buffer_end, 0);
}

// FUNCTION: LEGOBATMAN 0x00727e80
extern "C" NUMTL *NuMtlCreateBuff3D(i32 count, VARIPTR *buffer,
                                    VARIPTR buffer_end) {
  return FUN_00727cc0(buffer, buffer_end, 1);
}

// FUNCTION: LEGOBATMAN 0x00727ea0
void SetUnk009a7284(f32 v) { FrameMaterialAnimationSpeed = v; }

// The parts of a special that NuMtlSpecialSetUV walks.
struct DisplayList00727eb0 {
  u8 pad0[0x50];
  NUMTL **materials; // 0x50
};
struct Scene00727eb0 {
  u8 pad0[0x110];
  DisplayList00727eb0 *display_list; // 0x110
};
struct ClipObject00727eb0 {
  i32 material_count;
  i32 *material_ids;
};
struct DisplaySpecial00727eb0 {
  u8 pad0[0xb0];
  ClipObject00727eb0 *clip_objects; // 0xb0
};
struct HSpecial00727eb0 {
  Scene00727eb0 *scene;
  void *special;
  DisplaySpecial00727eb0 *display_special;
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00727eb0
i32 NuMtlSpecialSetUV(HSpecial00727eb0 *special, f32 u, f32 v) {
  if (special->scene != NULL) {
    DisplayList00727eb0 *scene = special->scene->display_list;
    ClipObject00727eb0 *object = special->display_special->clip_objects;
    for (i32 i = 0; i < object->material_count; ++i) {
      NUMTL *material = scene->materials[object->material_ids[i]];
      if (material == NULL) {
        break;
      }
      do {
        NuMtlSetUVOffsetPS(material, 0, u, v);
        material = material->next;
      } while (material != NULL);
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00727f20
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane) {
  if (render_plane >= 0x18 || render_plane < 0)
    NuErrorUnk006fceb0();
  i32 previous_render_plane = numtl_renderplane;
  numtl_renderplane = render_plane;
  return previous_render_plane;
}

// from saga nu2api/nu3d/nu3d_includes.cpp

// GLOBAL: LEGOBATMAN 0x029f1884
static NUNATIVETEX **g_unk029f1884 = 0;

int g_unk_009a7280 = 0xffffff;

// FUNCTION: LEGOBATMAN 0x00727f40
void SetUnk009a7280(int v) { g_unk_009a7280 = v; }

#include <stddef.h>
// GLOBAL: LEGOBATMAN 0x029ee878
i32 g_unk029ee878;
// GLOBAL: LEGOBATMAN 0x029f1aac
static i32 *g_unk029f1aac = 0;
// GLOBAL: LEGOBATMAN 0x029e6510
static i32 g_unk029e6510 = 0;

struct nulst_s;
struct nulstnode_s;
struct Unk71fe90Obj;
void NuDisplayListDestroyMtl(Unk71fe90Obj *obj);
extern struct nulst_s *g_unk029f4644;
struct MtlVarRec {
  NUMTL *material;
  void *original;
};

struct Unk728050Obj {
  char pad[0x1f0];
  int key;
};
struct Unk728050Node {
  Unk728050Obj *obj;
  void *tag;
};
void FUN_00727f80(Unk728050Obj *a, void *b);

nulstnode_s *NuLstAlloc(nulst_s *list);
struct Unk727f80Mtl {
  char pad0[0x28];
  i32 f28;
  i32 f2c;
  char pad1[0x1f0 - 0x30];
  i32 key;
  i16 s1f4;
  i16 s1f6;
  char pad2[0x2bc - 0x1f8];
  i32 f2bc;
  i16 s2c0;
};
struct Unk727f80Node {
  Unk727f80Mtl *mtl;
  Unk727f80Mtl *src;
  i32 key;
};
i32 FUN_007a46d0(i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x00727f80
static void FUN_00727f80(Unk728050Obj *a, void *b) {
  Unk727f80Mtl *src = (Unk727f80Mtl *)b;
  Unk727f80Node *node = (Unk727f80Node *)NuLstAlloc(g_unk029f4644);
  Unk727f80Mtl *m = (Unk727f80Mtl *)FUN_00727b60(1, 1, numtl_renderplane);
  node->mtl = m;
  node->src = src;
  node->key = ((Unk727f80Mtl *)a)->key;
  i32 t2c = node->mtl->f2c;
  i32 t28 = node->mtl->f28;
  *node->mtl = *src;
  if (src->key != ((Unk727f80Mtl *)a)->key) {
    node->mtl->s1f4 = 0;
    node->mtl->s1f6 = 0;
    node->mtl->key = ((Unk727f80Mtl *)a)->key;
  }
  node->mtl->f2c = t2c;
  node->mtl->f28 = t28;
  *(u16 *)node->mtl |= 1;
  node->mtl->f2bc = FUN_007a46d0(node->mtl->key, 0);
  Unk727f80Mtl *u = node->mtl;
  NuMtlUpdatePS((NUMTL *)u);
  u->s2c0 += 1;
}

// FUNCTION: LEGOBATMAN 0x00728050
Unk728050Obj *FUN_00728050(Unk728050Obj *a, void *b) {
  for (;;) {
    Unk728050Node *n = (Unk728050Node *)NuLstGetNext(g_unk029f4644, 0);
    while (n != 0) {
      if (n->tag == b && n->obj->key == a->key) {
        return n->obj;
      }
      n = (Unk728050Node *)NuLstGetNext(g_unk029f4644, (nulstnode_s *)n);
    }
    FUN_00727f80(a, b);
  }
}

// FUNCTION: LEGOBATMAN 0x007280b0
extern "C" void NuMtlDestroy(NUMTL *material) {
  material->in_use = 0;
  NuDisplayListDestroyMtl((Unk71fe90Obj *)material);
  MtlVarRec *entry = (MtlVarRec *)NuLstGetNext(g_unk029f4644, 0);
  while (entry != 0) {
    MtlVarRec *next =
        (MtlVarRec *)NuLstGetNext(g_unk029f4644, (nulstnode_s *)entry);
    if (entry->original == material) {
      entry->material->in_use = 0;
      NuDisplayListDestroyMtl((Unk71fe90Obj *)entry->material);
      NuLstFree((nulstnode_s *)entry);
    }
    entry = next;
  }
}

#include <string.h>

// FUNCTION: LEGOBATMAN 0x00728110
extern "C" void NuShaderMtlDescInit(NUMTLSHADER *m) {
  if (m == 0) {
    return;
  }
  memset(m, 0, sizeof(*m));
  m->layer_flags |= 0x1000;
  m->default_scale = 1.0f;
  m->flags = 0x1000;
  m->diffuse_colours[0] = 0xffffffff;
  m->vertex_format |= 0x101;
  m->animation_ids[0] = -1;
  m->animation_ids[1] = -1;
  m->animation_ids[2] = -1;
  m->animation_ids[3] = -1;
}

// FUNCTION: LEGOBATMAN 0x00728170
void NuTexInitEx(VARIPTR *buffer, i32 count) {
  NUNATIVETEX **list;
  i32 *order;
  u32 a;
  g_unk029ee878 = count;
  a = buffer->addr + 3;
  list = (NUNATIVETEX **)(a & ~3u);
  g_unk029f1884 = list;
  buffer->addr = (a & ~3u) + count * sizeof(*list);
  memset(list, 0, count * sizeof(*list));
  a = buffer->addr + 3;
  order = (i32 *)(a & ~3u);
  g_unk029f1aac = order;
  buffer->addr = (a & ~3u) + count * sizeof(*order);
  memset(order, 0, count * sizeof(*order));
  g_unk029e6510 = 0;
  NuTexInitExPS(buffer);
}

// Empty in the retail build (lives in pc/nutex_pc.cpp).

// FUNCTION: LEGOBATMAN 0x007281e0
void FUN_007281e0(void *out, void *arg, f32 a, f32 b, f32 c, f32 d, f32 e) {
  NuTexUnk006e6310(out, arg, a, b, c, d, e);
}

// FUNCTION: LEGOBATMAN 0x00728220
extern "C" i32 NuTexCreateNative(NUNATIVETEX *tex) {
  if (tex == NULL) {
    return 0;
  }
  for (i32 i = 0; i < g_unk029ee878; i++) {
    if (g_unk029f1884[i] == NULL) {
      i32 *ids = g_unk029f1aac;
      g_unk029f1884[i] = tex;
      i32 n = g_unk029e6510;
      ids[i] = n;
      g_unk029e6510 = n + 1;
      NuTexCreatePS(tex);
      return i + 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00728280
i32 NuTexGetWidth(i32 tex_id) {
  NUNATIVETEX *tex = g_unk029f1884[tex_id - 1];
  return tex->width;
}

// FUNCTION: LEGOBATMAN 0x007282a0
i32 NuTexGetHeight(i32 tex_id) {
  NUNATIVETEX *tex = g_unk029f1884[tex_id - 1];
  return tex->height;
}

// FUNCTION: LEGOBATMAN 0x007282c0
NUNATIVETEX *NuTextureGetDimensions(i32 tex_id) {
  if (tex_id <= 0)
    return 0;
  return g_unk029f1884[tex_id - 1];
}

// FUNCTION: LEGOBATMAN 0x007282e0
void NuTexAddReference(i32 tex_id, NUGSCN *scene) {
  if (tex_id <= 0)
    return;
  NUNATIVETEX *tex = g_unk029f1884[tex_id - 1];
  if (tex != 0) {
    tex->ref_count++;
  }
}

// FUNCTION: LEGOBATMAN 0x00728300
void NuTexRemoveReference(i32 tex_id) {
  NUNATIVETEX *tex = NuTextureGetDimensions(tex_id);
  if (tex != 0) {
    --tex->ref_count;
  }
}

// FUNCTION: LEGOBATMAN 0x00728320
i32 NuTexGetRefCount(i32 tex_id) {
  NUNATIVETEX *tex = NuTextureGetDimensions(tex_id);
  if (tex != 0) {
    return tex->ref_count;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00728340
int FUN_00728340(Unk00731760Scene *scene, int id) {
  i32 index;
  i32 byte;
  i32 same;
  i32 tid = id;
  id = 0;
  u32 latest = 0;
  i32 slot = tid & 0x3fff;
  if ((tid & 0x4000) == 0) {
    return scene->table[tid];
  }
  for (index = 0; index != g_unk029ee878; ++index) {
    NUNATIVETEX *texture = g_unk029f1884[index];
    if (texture == NULL || texture->ref_count < 0) {
      continue;
    }
    same = 1;
    for (byte = 0; byte < 16; ++byte) {
      if (texture->checksum[byte] != scene->texs[slot]->checksum[byte]) {
        same = 0;
        break;
      }
    }
    if (same && (u32)g_unk029f1aac[index] > latest) {
      id = index + 1;
      latest = g_unk029f1aac[index];
    }
  }
  if (id != 0) {
    NuTexAddReference(id, 0);
    scene->table[slot] = id;
  }
  return id;
}

// FUNCTION: LEGOBATMAN 0x00728460
extern "C" void NuTexDestroy(i32 tex_id) {
  i32 index = tex_id - 1;
  if (NuTexGetRefCount(tex_id) <= 0) {
    NuTexDestroyPS(g_unk029f1884[index]);
    g_unk029f1884[index] = 0;
  } else {
    NUNATIVETEX *texture = g_unk029f1884[index];
    if (texture != 0) {
      --texture->ref_count;
    }
  }
}

extern i32 Unk_006e47a0(void);

// FUNCTION: LEGOBATMAN 0x007284b0
i32 FUN_007284b0(i32 a, i32 b) {
  Unk_006e4790(a, b);
  i32 w = d3dCore.pp.BackBufferWidth;
  i32 h = d3dCore.pp.BackBufferHeight;
  NudxFw_D3DBeginCriticalSection();
  nueffecttex_s *tex = NuEffectTexCreate2D(w, h, 1, 1, 1);
  NudxFw_D3DEndCriticalSection();
  Unk_006e47a0();
  return FUN_006fa630(tex);
}

struct Unk_00728510_Item {
  i32 value; // 0x0
  i32 f4;    // 0x4
  i32 refs;  // 0x8
};

struct Unk_00728510_s {
  i32 index;                // 0x0
  Unk_00728510_Item *items; // 0x4
  Unk_00728510_s();
  i32 Get();
  Unk_00728510_Item *Release();
};

// FUNCTION: LEGOBATMAN 0x00728500
Unk_00728510_s::Unk_00728510_s() {
  index = -1;
  items = 0;
}

// FUNCTION: LEGOBATMAN 0x00728510
i32 Unk_00728510_s::Get() { return items[index].value; }

// FUNCTION: LEGOBATMAN 0x00728520
Unk_00728510_Item *Unk_00728510_s::Release() {
  i32 i = index;
  Unk_00728510_Item *p = items;
  p[i].refs--;
  return &p[i];
}

struct Unk_00728570_s {
  i32 index;                // 0x0
  Unk_00728510_Item *items; // 0x4
  Unk_00728570_s();
  void Set(i32 value);
  i32 Get();
  Unk_00728510_Item *Release();
};

// FUNCTION: LEGOBATMAN 0x00728540
Unk_00728570_s::Unk_00728570_s() {
  index = -1;
  items = 0;
}

// FUNCTION: LEGOBATMAN 0x00728550
void Unk_00728570_s::Set(i32 value) { items[index].value = value; }

// FUNCTION: LEGOBATMAN 0x00728570
i32 Unk_00728570_s::Get() { return items[index].value; }

// FUNCTION: LEGOBATMAN 0x00728580
Unk_00728510_Item *Unk_00728570_s::Release() {
  i32 i = index;
  Unk_00728510_Item *p = items;
  p[i].refs--;
  return &p[i];
}

// An object released through slot 4, then freed through slot 2.
struct Unk_007285a0_Obj {
  virtual void Unk00();
  virtual void Unk04();
  virtual void Destroy();
  virtual void Unk0c();
  virtual void Shutdown();
};

// FUNCTION: LEGOBATMAN 0x007285a0
static void FUN_007285a0(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x007285d0
static void FUN_007285d0(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00728600
static void FUN_00728600(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00728630
static void FUN_00728630(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00728660
static void FUN_00728660(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00728690
static void FUN_00728690(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x007286c0
static void FUN_007286c0(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x007286f0
static void FUN_007286f0(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00728720
static void FUN_00728720(Unk_007285a0_Obj **obj) {
  Unk_007285a0_Obj *p = *obj;
  if (p != 0) {
    p->Shutdown();
    p->Destroy();
    *obj = 0;
  }
}

// Keeps the releasers alive and static until their callers are in this file.
void Unk_InlineUser_007285a0(Unk_007285a0_Obj **obj) {
  FUN_007285a0(obj);
  FUN_007285d0(obj + 1);
  FUN_00728600(obj + 2);
  FUN_00728630(obj + 3);
  FUN_00728660(obj + 4);
  FUN_00728690(obj + 5);
  FUN_007286c0(obj + 6);
  FUN_007286f0(obj + 7);
  FUN_00728720(obj + 8);
}

// Shader program pools: 240 entries of 0x30 or 0x10 bytes, then one occupied
// bit per entry.
struct Unk_00728750_s {
  u8 entries[240][0x30]; // 0x0
  u8 occupied[240 / 8];  // 0x2d00
  i32 f2d20;             // 0x2d20
  Unk_00728750_s();
  i32 IsOccupied(i32 index);
  void SetOccupied(i32 index, bool set);
};

struct Unk_00728790_s {
  u8 entries[240][0x10]; // 0x0
  u8 occupied[240 / 8];  // 0xf00
  i32 ff20;              // 0xf20
  Unk_00728790_s();
};

// FUNCTION: LEGOBATMAN 0x00728750
Unk_00728750_s::Unk_00728750_s() {
  memset(occupied, 0, sizeof(occupied));
  f2d20 = 0;
}

// FUNCTION: LEGOBATMAN 0x00728790
Unk_00728790_s::Unk_00728790_s() {
  memset(occupied, 0, sizeof(occupied));
  ff20 = 0;
}

// Copied float by float (fld/fstp), not as dwords.
struct Vec4Copy007287d0 {
  f32 x, y, z, w;
  Vec4Copy007287d0 &operator=(const Vec4Copy007287d0 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
    return *this;
  }
};

// FUNCTION: LEGOBATMAN 0x007287d0
void FUN_007287d0(Vec4Copy007287d0 *dst, Vec4Copy007287d0 *src, i32 n) {
  Vec4Copy007287d0 *end = src + n;
  while (src < end) {
    *dst++ = *src++;
  }
}

struct Unk_007288a0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x007288a0
i32 Unk_007288a0_s::Get() { return value >= 0; }

struct Unk_007288b0_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x007288b0
i32 Unk_007288b0_s::Get() { return value >= 0; }

// FUNCTION: LEGOBATMAN 0x007288c0
i32 Unk_00728750_s::IsOccupied(i32 index) {
  return ((i8)occupied[index >> 3] >> (index & 7)) & 1;
}

// from saga-pc nu3d_pc_includes.cpp POST_SHADER_PROGRAM_POOL
// FUNCTION: LEGOBATMAN 0x007288e0
void Unk_00728750_s::SetOccupied(i32 index, bool set) {
  i32 bit = index & 7;
  if (set) {
    occupied[index >> 3] |= 1 << bit;
  } else {
    occupied[index >> 3] &= ~(1 << bit);
  }
}

// Stand-in for 0x006fd7b0 (lives in nuanim_gen.cpp): gives FUN_00728910 its
// register convention.
static __declspec(noinline) void NuMtxCopyRaw(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
  dst[4] = src[4];
  dst[5] = src[5];
  dst[6] = src[6];
  dst[7] = src[7];
  dst[8] = src[8];
  dst[9] = src[9];
  dst[10] = src[10];
  dst[11] = src[11];
  dst[12] = src[12];
  dst[13] = src[13];
  dst[14] = src[14];
  dst[15] = src[15];
}


// FUNCTION: LEGOBATMAN 0x00728910
void __fastcall FUN_00728910(f32 *dst) { NuMtxCopyRaw(dst, ((f32 *)&vumtx_identity)); }

// FUNCTION: LEGOBATMAN 0x0072b040
void NuDynamicLight::destroy(NuDynamicLight *light) {
  for (int i = 0; i < 20; i++) {
    if (&g_dynamicLights[i] == light) {
      g_dynamicLightUsed[i] = 0;
    }
  }
}

#include "../numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_JOINT { // size 0x30
  NUVEC4 translation;       // 0x00
  NUVEC4 rotation;          // 0x10
  NUVEC4 scale;             // 0x20
} ANI3_JOINT;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

struct nuanimbuff_s;
nuanimbuff_s *globalbuffer;

extern i32 MaxAnimJoints;

void buildBitCountTable(void);

struct Unk6eaf10;

struct Unk72b080Buf {
  char pad0[8];
  Unk6eaf10 *f8;
  char padc[4];
  u8 *f10;
  u8 *f14;
  char pad18[0x44 - 0x18];
};

struct Unk72b080Draw {
  char pad0[0x160];
  f32 minv[4];
  f32 maxv[4];
  char pad180[0x284 - 0x180];
  Unk72b080Buf *bufs[2];
  Unk6eaf10 *srcs[2];
  char pad294[0x2cc - 0x294];
  i32 f2cc;
  void FUN_0072b080(u32 *mem, VARIPTR end);
};

// FUNCTION: LEGOBATMAN 0x0072b070
void Unk_0072b070(void) {}

// FUNCTION: LEGOBATMAN 0x0072b080
void Unk72b080Draw::FUN_0072b080(u32 *mem, VARIPTR end) {
  f2cc = 0;
  u8 *hdr = (u8 *)((*mem + 0xf) & 0xfffffff0);
  *mem = ((*mem + 0xf) & 0xfffffff0) + 0x20;
  u8 *base = (u8 *)((*mem + 0xf) & 0xfffffff0);
  *mem = ((*mem + 0xf) & 0xfffffff0) + 0x88;
  for (i32 i = 0; i < 2; i++, hdr += 0x10, base += 0x44) {
    bufs[i] = (Unk72b080Buf *)base;
    hdr[0] = 0x8d;
    *(u32 *)(hdr + 4) = 0;
    hdr[1] = 1;
    memset(bufs[i], 0, 0x44);
    bufs[i]->f10 = hdr;
    bufs[i]->f14 = hdr;
    bufs[i]->f8 = srcs[i];
    Unk72b080Buf *bf = bufs[i];
    NuDisplayListResetStateCache(bf->f8);
    bf->f14 = bf->f10;
  }
  minv[0] = 3.402823466e+38f;
  minv[1] = 3.402823466e+38f;
  minv[2] = 3.402823466e+38f;
  minv[3] = 3.402823466e+38f;
  maxv[0] = -3.402823466e+38f;
  maxv[1] = -3.402823466e+38f;
  maxv[2] = -3.402823466e+38f;
  maxv[3] = -3.402823466e+38f;
}

// GLOBAL: LEGOBATMAN 0x029f3e98
extern i32 g_unk029f3e98;
// GLOBAL: LEGOBATMAN 0x029f557c
extern i32 g_unk029f557c;
// GLOBAL: LEGOBATMAN 0x029f82b0
extern f32 g_unk029f82b0[16];
// GLOBAL: LEGOBATMAN 0x00897c08
i32 g_unk00897c08 = 1;

struct Unk0072bd40Obj {
  u8 pad0[0x10];
  i32 count; // 0x10
  u8 pad14[0x30 - 0x14];
  void *buf30[2]; // 0x30
  i32 f38;
  i32 f3c; // 0x3c
  u8 pad40[4];
  void *f44; // 0x44
  u8 pad48[0x74 - 0x48];
  u32 flags74;                // 0x74
  struct Unk0072bd40Src *p78; // 0x78
};

struct Unk0072bd40Src {
  u8 pad0[0x12c];
  void *f12c;
};

// FUNCTION: LEGOBATMAN 0x0072bd40
void FUN_0072bd40(Unk0072bd40Obj *obj) {
  __declspec(align(16)) f32 m[16];
  i32 n;
  i32 sz;
  NuStreamProcessJob *o;

  if (g_unk029f3e98 != 0) {
    g_unk029f82b0[0] = 5.0f;
    g_unk029f82b0[1] = 5.0f;
    g_unk029f82b0[2] = -10.0f;
    g_unk029f82b0[3] = 1.0f;
    g_unk029f82b0[4] = -5.0f;
    g_unk029f82b0[6] = -5.0f;
    g_unk029f82b0[8] = -5.0f;
    g_unk029f82b0[9] = -5.0f;
    g_unk029f82b0[10] = -5.0f;
    g_unk029f82b0[13] = -5.0f;
    g_unk029f82b0[5] = 5.0f;
    g_unk029f82b0[12] = 5.0f;
    g_unk029f82b0[7] = 1.0f;
    g_unk029f82b0[11] = 1.0f;
    g_unk029f82b0[15] = 1.0f;
    g_unk029f82b0[14] = -10.0f;
    n = (obj->count + 7) / 8;
    sz = (((obj->count + 7) / 8) * 2 + 0xf) & ~0xf;
    {
      f32 *s = (f32 *)&g_unk009a6fd0;
      m[0] = s[0];
      m[1] = s[1];
      m[2] = s[2];
      m[3] = s[3];
      m[4] = s[4];
      m[5] = s[5];
      m[6] = s[6];
      m[7] = s[7];
      m[8] = s[8];
      m[9] = s[9];
      m[10] = s[10];
      m[11] = s[11];
      m[12] = s[12];
      m[13] = s[13];
      m[14] = s[14];
      m[15] = s[15];
    }
    o = NuStreamProcessJob::Create(g_unk029f557c);
    o->AddArgument(obj->buf30[(obj->flags74 >> 15) & 1], sz, 0, &obj->f3c, 4, 1,
                   1);
    o->AddArgument(((Unk0072bd40Src *)obj->p78)->f12c, n, 0, &obj->count, 4, 1,
                   0);
    o->AddArgument(obj->f44, obj->f3c << 5, 0x100, &m, 0x40, 1, 0);
    o->AddArgument(g_unk029f82b0, 0x40, 0, &g_unk00897c08, 4, 1, 0);
    o->Run();
  }
}

#include "../numath/numtx.h"

typedef struct ani3_playheader_s {
  i32 magic;
  i16 node_count; // 0x04
} ANI3_PLAYHEADER;

// The InstSurfEntry44 table entry (nuinstsurfgeom_gen.cpp).
struct InstSurfEntry44 {
  void *key;
  u32 pad4;
  i32 matrix_count; // 0x08
  u32 padc[2];
  NUMTX *matrices; // 0x14
  u32 pad18[3];
  i32 frame_stamp; // 0x24
  u32 pad28;
};

InstSurfEntry44 *FUN_0070a1e0(void *key);
void ANI_Ani3ExtractAllNodeCurves(ANI3_PLAYHEADER *anim, f32 frame, f32 *values,
                                  i32 node, char *curve_mask);
extern i32 g_unk009a2478;
extern i32 g_unkadf68c;

struct IsgKey;
i32 NuInstSurfGeom_Add(IsgKey *format);
i32 Unk_0070a0a0(void *key);
i32 FUN_0070a220(IsgKey *format, void *palette, void *morph);
InstSurfEntry44 *FUN_0070a3e0(void *key);

// FUNCTION: LEGOBATMAN 0x0072bf30
i32 Unk_0072bf30(IsgKey *format) { return NuInstSurfGeom_Add(format); }

// FUNCTION: LEGOBATMAN 0x0072bf40
i32 Unk_0072bf40(void *key) { return Unk_0070a0a0(key); }

// FUNCTION: LEGOBATMAN 0x0072bf50
i32 Unk_0072bf50(IsgKey *format, void *palette, void *morph) {
  return FUN_0070a220(format, palette, morph);
}

// FUNCTION: LEGOBATMAN 0x0072bf60
InstSurfEntry44 *Unk_0072bf60(void *key) { return FUN_0070a3e0(key); }

// from saga-pc nu2api/nu3d_includes.cpp (NuInstSurfGeom::EvalAnim)
// FUNCTION: LEGOBATMAN 0x0072bf70
i32 FUN_0072bf70(void *format, ANI3_PLAYHEADER *animation, f32 frame) {
  if (format == NULL) {
    return 0;
  }
  i32 matrix_count = 1;
  if (animation != NULL) {
    matrix_count = animation->node_count + 1;
  }
  InstSurfEntry44 *geometry = FUN_0070a1e0(format);
  if (geometry == NULL) {
    return 0;
  }
  if (matrix_count > geometry->matrix_count) {
    if (geometry->matrices != NULL) {
      NuMemFreeFn(geometry->matrices,
                  "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\"
                  "nuinstsurfgeom_gen.cpp",
                  0x159);
    }
    geometry->matrix_count = matrix_count;
    geometry->matrices = (NUMTX *)NuMemAllocFn(
        matrix_count * 3 * sizeof(NUMTX),
        "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\"
        "nuinstsurfgeom_gen.cpp",
        0x15c);
    if (geometry->matrices == NULL) {
      geometry->matrix_count = 0;
      return 0;
    }
  }
  NuMtxSetIdentity(&geometry->matrices[0]);
  NuMtxSetIdentity(&geometry->matrices[1]);
  NuMtxSetIdentity(&geometry->matrices[2]);
  if (g_unk009a2478 != 0 && geometry->frame_stamp < (i32)((u32)g_unkadf68c) &&
      animation != NULL) {
    for (i32 node = 0; node < animation->node_count; ++node) {
      f32 curves[9];
      ANI_Ani3ExtractAllNodeCurves(animation, frame, curves, node, NULL);
      for (i32 axis = 0; axis < 3; ++axis) {
        NUVEC basis[3];
        basis[2].x = curves[axis * 3];
        basis[2].y = curves[axis * 3 + 1];
        basis[2].z = curves[axis * 3 + 2];
        basis[0].x = 1.0f;
        basis[0].y = basis[0].z = 0.0f;
        NuVecNorm(&basis[2], &basis[2]);
        NuVecCross(&basis[1], &basis[2], &basis[0]);
        NuVecNorm(&basis[1], &basis[1]);
        NuVecCross(&basis[0], &basis[1], &basis[2]);
        NuMtxSetIdentity(&geometry->matrices[(node + 1) * 3 + axis]);
        geometry->matrices[(node + 1) * 3 + axis].m00 = basis[0].x;
        geometry->matrices[(node + 1) * 3 + axis].m01 = basis[0].y;
        geometry->matrices[(node + 1) * 3 + axis].m02 = basis[0].z;
        geometry->matrices[(node + 1) * 3 + axis].m10 = basis[1].x;
        geometry->matrices[(node + 1) * 3 + axis].m11 = basis[1].y;
        geometry->matrices[(node + 1) * 3 + axis].m12 = basis[1].z;
        geometry->matrices[(node + 1) * 3 + axis].m20 = basis[2].x;
        geometry->matrices[(node + 1) * 3 + axis].m21 = basis[2].y;
        geometry->matrices[(node + 1) * 3 + axis].m22 = basis[2].z;
      }
    }
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072c1c0
void NuAnimInit(i32 max_joints, VARIPTR *buffer, VARIPTR end) {
  ANI3_BUFFER *header;
  buildBitCountTable();
  MaxAnimJoints = max_joints;

  header = (ANI3_BUFFER *)((buffer->addr + 15u) & ~15u);
  buffer->addr = ((buffer->addr + 15u) & ~15u) + sizeof(ANI3_BUFFER);
  header->joints = (ANI3_JOINT *)((buffer->addr + 15u) & ~15u);
  buffer->addr =
      ((buffer->addr + 15u) & ~15u) + (u32)max_joints * sizeof(ANI3_JOINT);
  header->joint_flags = buffer->u8_ptr;
  buffer->addr += (u32)max_joints;
  header->max_joints = (i16)max_joints;
  header->joint_count = 0;
  (*(ANI3_BUFFER **)&globalbuffer) = header;
}

#include <stddef.h>

// FUNCTION: LEGOBATMAN 0x00728430
i32 NuTexRegisterDimensions(NUNATIVETEX *tex) {
  for (i32 i = 0; i < g_unk029ee878; i++) {
    if (g_unk029f1884[i] == NULL) {
      g_unk029f1884[i] = tex;
      return i + 1;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x029f4644
extern struct nulst_s *g_unk029f4644;

struct nulst_s *NuLstCreateBuff(int count, int size, VARIPTR *buffer,
                                VARIPTR end, int alignment);

// FUNCTION: LEGOBATMAN 0x00727f50
void NuMtlInitOverride(int count, VARIPTR *buffer, VARIPTR *end) {
  g_unk029f4644 = NuLstCreateBuff(count, 0xc, buffer, *end, 0x10);
}

extern i32 g_unk029f3ee0;

struct AnimFixHdr0072c390 {
  u32 magic;
  i16 curve_count;
  i16 node_count;
  char pad8[4];
  u32 curves;      // 0x0c
  u32 curve_types; // 0x10
  u32 node_flags;  // 0x14
};
struct AnimFixKeys0072c390 {
  u32 key_mask;
  u32 key_offsets;
  u32 key_data;
};
static inline void AnimFixReloc0072c390(u32 &value, u32 delta) {
  value = value != 0 ? value + delta : 0;
}

struct Fix0072c220C {
  int w0;
  u32 w4;
  u32 *w8;
  char c;
};
struct Fix0072c220B {
  int cnt;
  char pad4[4];
  u32 *arr;
};
struct Fix0072c220A {
  char pad0[4];
  u32 w4;
  i32 cnt;
  u32 *tab;
};

// FUNCTION: LEGOBATMAN 0x0072c220
Fix0072c220A *FUN_0072c220(Fix0072c220A *a, u32 base) {
  if (g_unk029f3ee0 == 0) {
    buildBitCountTable();
  }
  if (a != NULL) {
    a = (Fix0072c220A *)((u32)a + base);
  } else {
    a = 0;
  }
  a->w4 = a->w4 ? a->w4 + base : 0;
  a->tab = a->tab ? (u32 *)((u32)a->tab + base) : 0;
  if (a->tab != NULL) {
    for (i32 i = 0; i < a->cnt; i++) {
      u32 *t = &a->tab[i];
      *t = a->tab[i] ? *t + base : 0;
      if (a->tab[i] != 0) {
        Fix0072c220B *b = (Fix0072c220B *)a->tab[i];
        b->arr = b->arr ? (u32 *)((u32)b->arr + base) : 0;
        if (b->arr != NULL) {
          for (i32 j = 0; j < b->cnt; j++) {
            u32 *u = &b->arr[j];
            *u = b->arr[j] ? *u + base : 0;
            if (b->arr[j] != 0) {
              Fix0072c220C *c = (Fix0072c220C *)b->arr[j];
              c->w4 = c->w4 ? c->w4 + base : 0;
              c->w8 = c->w8 ? (u32 *)((u32)c->w8 + base) : 0;
              if (c->w8 != NULL) {
                for (i32 k = 0; k < c->c; k++) {
                  u32 *v = &c->w8[k];
                  *v = c->w8[k] ? *v + base : 0;
                  if (c->w8[k] != 0) {
                    u32 *d = (u32 *)c->w8[k];
                    d[1] = d[1] ? d[1] + base : 0;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return a;
}

// FUNCTION: LEGOBATMAN 0x0072c390
AnimFixHdr0072c390 *FUN_0072c390(AnimFixHdr0072c390 *data, u32 delta,
                                 i32 external_delta, u32 flags) {
  AnimFixHdr0072c390 *anim;
  AnimFixKeys0072c390 **slot;
  i32 curve_count;
  i32 curve_index;

  if (g_unk029f3ee0 == 0) {
    buildBitCountTable();
  }
  data = data != NULL ? (AnimFixHdr0072c390 *)((u32)data + delta) : NULL;
  anim = data;
  if (anim != NULL) {
    if ((anim->magic & 0xffffff00) == 0x414e4900) {
      if (external_delta != 0) {
        FUN_0070b740((u32 *)anim, delta, flags);
      } else {
        FUN_0070b740((u32 *)anim, (u32)anim, flags);
      }
      return anim;
    }
    anim->curves = anim->curves != 0 ? anim->curves + delta : 0;
    anim->curve_types = anim->curve_types != 0 ? anim->curve_types + delta : 0;
    anim->node_flags = anim->node_flags != 0 ? anim->node_flags + delta : 0;
    curve_count = anim->node_count * anim->curve_count;
    for (curve_index = 0; curve_index < curve_count; ++curve_index) {
      if (*((u8 *)(anim->curve_types + (u32)curve_index)) != 0) {
        slot = &((AnimFixKeys0072c390 **)anim->curves)[curve_index];
        AnimFixReloc0072c390(*(u32 *)slot, delta);
        AnimFixKeys0072c390 *keys = *slot;
        keys->key_mask = (*slot)->key_mask ? keys->key_mask + delta : 0;
        keys = *slot;
        keys->key_offsets =
            keys->key_offsets != 0 ? keys->key_offsets + delta : 0;
        keys = *slot;
        keys->key_data = keys->key_data != 0 ? keys->key_data + delta : 0;
      }
    }
  }
  return anim;
}

#include <float.h>

i32 NuFileReadInt(int file);
f32 NuFileReadFloat(int file);
u8 NuFileReadUnsignedChar(int file);

struct AnimSharedCurve0072c4a0 {
  u32 pad0;
  u8 *key_data;  // 0x04
  i32 key_count; // 0x08
  u32 padc;
};
struct AnimCurveSet0072c4a0 {
  i32 constant_count; // 0x00
  f32 *constants;     // 0x04
  void **curves;      // 0x08
  signed char count;  // 0x0c
};
struct AnimChunk0072c4a0 {
  i32 curve_set_count;                  // 0x00
  i32 shared_curve_count;               // 0x04
  AnimCurveSet0072c4a0 **curve_sets;    // 0x08
  void *curve_data;                     // 0x0c
  AnimSharedCurve0072c4a0 *shared_data; // 0x10
};
struct AnimData0072c4a0 {
  f32 duration;               // 0x00
  char *name;                 // 0x04
  i32 chunk_count;            // 0x08
  AnimChunk0072c4a0 **chunks; // 0x0c
  AnimChunk0072c4a0 *chunk_data[1];
};

typedef struct nuanimcurveset_s NUANIMCURVESET;
NUANIMCURVESET *NuAnimCurveSetCreate(int curve_count);

#define NUANIM_FILE                                                            \
  "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\nuanim_gen.cpp"

// Stand-ins for 0x0070b1f0 and 0x0070b240 (live in nuanim_gen.cpp): the
// original inlines both into NuAnimDataRead.
static inline AnimChunk0072c4a0 *AnimChunkCreate0072c4a0(int curve_set_count) {
  AnimChunk0072c4a0 *chunk = (AnimChunk0072c4a0 *)NuMemAllocFn(
      sizeof(AnimChunk0072c4a0), NUANIM_FILE, 0x51d);
  memset(chunk, 0, sizeof(AnimChunk0072c4a0));
  chunk->curve_set_count = curve_set_count;
  chunk->curve_sets = (AnimCurveSet0072c4a0 **)NuMemAllocFn(
      curve_set_count * sizeof(void *), NUANIM_FILE, 0x521);
  memset(chunk->curve_sets, 0, curve_set_count * sizeof(void *));
  return chunk;
}

static inline AnimData0072c4a0 *AnimDataCreate0072c4a0(int chunk_count) {
  unsigned int size = chunk_count * sizeof(void *) + 0x10;
  AnimData0072c4a0 *animation =
      (AnimData0072c4a0 *)NuMemAllocFn(size, NUANIM_FILE, 0x530);
  memset(animation, 0, size);
  animation->chunks = animation->chunk_data;
  animation->chunk_count = chunk_count;
  return animation;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072c4a0
void *_NuAnimDataRead(int file) {
  char *name;
  i32 name_size;
  f32 duration;
  AnimData0072c4a0 *animation;
  i32 chunk_index;

  if (g_unk029f3ee0 == 0) {
    buildBitCountTable();
  }

  name_size = NuFileReadInt(file);
  if (name_size != 0) {
    name = (char *)NuMemAllocFn(name_size, NUANIM_FILE, 0x4b4);
    NuFileRead(file, name, name_size);
  } else {
    name = NULL;
  }

  duration = NuFileReadFloat(file);
  animation = AnimDataCreate0072c4a0(NuFileReadInt(file));
  animation->duration = duration;
  animation->name = name;

  for (chunk_index = 0; chunk_index < animation->chunk_count; ++chunk_index) {
    i32 curve_set_count = NuFileReadInt(file);
    AnimChunk0072c4a0 *chunk;
    i32 count;
    i32 set_index;
    AnimSharedCurve0072c4a0 *shared_cursor;
    u8 *curve_data_cursor;

    animation->chunks[chunk_index] = AnimChunkCreate0072c4a0(curve_set_count);
    chunk = animation->chunks[chunk_index];
    chunk->curve_set_count = curve_set_count;

    count = NuFileReadInt(file);
    if (count != 0) {
      chunk->curve_data = NuMemAllocFn(count * 0x10, NUANIM_FILE, 0x4ce);
      NuFileRead(file, chunk->curve_data, count * 0x10);
    } else {
      chunk->curve_data = NULL;
    }
    curve_data_cursor = (u8 *)chunk->curve_data;

    count = NuFileReadInt(file);
    if (count != 0) {
      chunk->shared_data = (AnimSharedCurve0072c4a0 *)NuMemAllocFn(
          count * 0x10, NUANIM_FILE, 0x4db);
      NuFileRead(file, chunk->shared_data, count * 0x10);
    } else {
      chunk->shared_data = NULL;
    }

    for (set_index = 0; set_index < curve_set_count; ++set_index) {
      i32 curve_count = (signed char)NuFileReadUnsignedChar(file);
      if (curve_count != 0) {
        i32 curve_index;
        chunk->curve_sets[set_index] =
            (AnimCurveSet0072c4a0 *)NuAnimCurveSetCreate(curve_count);
        chunk->curve_sets[set_index]->constant_count = NuFileReadInt(file);
        for (curve_index = 0; curve_index < chunk->curve_sets[set_index]->count;
             ++curve_index) {
          chunk->curve_sets[set_index]->constants[curve_index] =
              NuFileReadFloat(file);
        }
      }
    }

    shared_cursor = chunk->shared_data;
    for (set_index = 0; set_index < chunk->curve_set_count; ++set_index) {
      i32 curve_index;
      if (chunk->curve_sets[set_index] == NULL) {
        continue;
      }
      for (curve_index = 0; curve_index < chunk->curve_sets[set_index]->count;
           ++curve_index) {
        AnimCurveSet0072c4a0 *curve_set = chunk->curve_sets[set_index];
        if (curve_set->constants[curve_index] == (f64)FLT_MAX) {
          AnimSharedCurve0072c4a0 *shared_curve = shared_cursor;
          curve_set->curves[curve_index] = shared_curve;
          ++chunk->shared_curve_count;
          shared_curve->key_data = curve_data_cursor;
          curve_data_cursor += (u32)shared_curve->key_count << 4;
          ++shared_cursor;
        }
      }
    }
  }
  return animation;
}

struct Unk007325c0Sub {
  char pad0[0x110];
  i32 f110;
};
struct Unk007325c0Obj {
  i32 *ids;
  i32 count;
  NUNATIVETEX **tex;
  char pad0c[0x40 - 0xc];
  Unk007325c0Sub **p40;
  char pad44[0x64 - 0x44];
  i32 key;
  char pad68[0x110 - 0x68];
  i32 f110;
};
void FUN_00712d80(i32 key);
struct Unk00731950List;
void FUN_00731a50(Unk00731950List *list);

// Here, not with its neighbours in nu3d_includes.cpp: NuTexDestroy is inlined
// and its texture table is this file's static (one unit in the original).
// FUNCTION: LEGOBATMAN 0x007325c0
extern "C" void NuGScnRemove(Unk007325c0Obj *obj) {
  if (obj->key != 0) {
    FUN_00712d80(obj->key);
  }
  FUN_00731a50((Unk00731950List *)obj);
  for (i32 i = 0; i < obj->count; i++) {
    if (obj->tex[i]->ref_count >= 0) {
      NuTexDestroy(obj->ids[i]);
    }
  }
  if (obj->p40 != 0) {
    for (i32 i = 0; obj->p40[i] != 0; i++) {
      FUN_00720900((nudisplay_scene_view_s *)obj->p40[i]->f110);
    }
  }
  FUN_00720900((nudisplay_scene_view_s *)obj->f110);
  FUN_006f0f50((Unk6f0f50Arg *)obj);
}

extern NUMTL *g_unk029edb64;
extern NUMTL *g_unk029de420;
extern NUMTL *g_unk029e3c5c;
void FUN_006fce60(u32 *buffer);

// Here, not with its neighbours in nu3d_includes.cpp: it shares the static pool
// globals with FUN_00727b60 (one unit in the original).
// FUNCTION: LEGOBATMAN 0x007349e0
void FUN_007349e0(u32 *buffer, i32 material_count) {
  NUMTLSHADER desc2d;
  NUMTLSHADER desc3d;
  NUMTL *material;
  FUN_006fce60(buffer);
  g_unk029f189c = material_count;
  u32 addr = *buffer;
  g_unk029ee864 = (NUMTL *)((addr + 15u) & ~15u);
  *buffer = ((addr + 15u) & ~15u) + material_count * sizeof(NUMTL);
  NUMTL *pool = (NUMTL *)((addr + 15u) & ~15u);
  memset(pool, 0, material_count * sizeof(NUMTL));
  g_unk029de420 = FUN_00727b60(1, 1, numtl_renderplane);
  g_unk029e3c5c = FUN_00727b60(1, 1, numtl_renderplane);
  g_unk029edb64 = FUN_00727b60(0, 1, numtl_renderplane);
  g_unk029edb64->attribs.z_mode = 3;
  memset(&desc2d, 0, sizeof(desc2d));
  desc2d.default_scale = 1.0f;
  desc2d.vertex_format |= 0x40101;
  desc2d.layer_flags |= 0x1000;
  desc2d.flags = 0x1000;
  desc2d.tids[0] = 0;
  desc2d.diffuse_colours[0] = 0xffffffff;
  memset(&desc3d, 0, sizeof(desc3d));
  desc3d.layer_flags |= 0x1000;
  desc3d.default_scale = 1.0f;
  desc3d.vertex_format |= 0x101;
  desc3d.flags = 0x1000;
  desc3d.tids[0] = 0;
  desc3d.diffuse_colours[0] = 0xffffffff;
  NuMtlSetShaderDesc(g_unk029edb64, &desc2d);
  NuMtlSetShaderDesc(g_unk029de420, &desc3d);
  g_unk029e3c5c->attribs.z_mode = 1;
  g_unk029e3c5c->attribs.alpha_mode = 1;
  g_unk029e3c5c->attribs.cull_mode = 2;
  material = g_unk029edb64;
  NuMtlUpdateInline(material);
  material = g_unk029de420;
  NuMtlUpdateInline(material);
  material = g_unk029e3c5c;
  NuMtlUpdateInline(material);
}

// The NuQFnt fonts, the display scenes and the display lists (0x0072e150 to
// 0x0073bbb0). Part of one unit in the original (saga-pc:
// nu2api/nu3d_includes.cpp, with the files before it); file name unproven.


#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "../nulgt_unk_vars.h"
#include "../numath/nutrig_gen_vars.h"
#include "../nuportal_unk_vars.h"
#include "nu3d_types.h"
#include "nucamera_gen_vars.h"
#include "nuqfnt.h"
#include "nurndr_dbg.h"
#include "nurndrstat.h"
#include "nurndrstat_android_unk_vars.h"
#include "nutex.h"
#include <stddef.h>
#include <string.h>

#include "../../batman/cnuconsole_unk_api.h"
#include "../../batman/job_occlusion_api.h"
#include "../nucore/numem_unk_api.h"
#include "../nucore/nupad_gen_api.h"
#include "../nucore/virtualstackallocator.h"
#include "../nulgt_unk_api.h"
#include "../numath/numaths_unk_api.h"
#include "../numath/nuvec4_unk_api.h"
#include "../numath/nuvec_unk_api.h"
#include "../nuportal_unk_api.h"
#include "../nustreamprocess/nustreamprocess.h"
#include "../nuvp_unk_api.h"
#include "nuanim_gen_api.h"
#include "nucamera_gen_api.h"
#include "nuinstsurfgeom_gen_api.h"
#include "nurndrstat_android_unk_api.h"
#include "pc/NuMovieGrab_PC_api.h"
#include "pc/nutex_pc_api.h"
#include "pc/nutex_pc_vars.h"
#include "unk_006f3b70_api.h"
#include "unk_006f3b70_vars.h"
#include "unk_006fa8f0_vars.h"
#include "unk_006fcad0_api.h"

// An empty function (0x006fceb0 is a lone `ret`) in another TU.

#include "numtl.h"

#include "../../batman/pc/d3dCore.h"
#include "../../batman/pcsettings.h"
#include "numainfilter_gen_unk_api.h"
#include "unk_007040c0_api.h"

typedef struct QFntFile_s {
  u8 pad0[6];
  u16 flags; // 0x06
  i32 size;  // 0x08
  u8 padc[0x34 - 0xc];
  u32 glyphs;      // 0x34
  u32 unicode_map; // 0x38
  u8 pad3c[0x40 - 0x3c];
  NUMTL *mtl; // 0x40
} QFNTFILE;

// GLOBAL: LEGOBATMAN 0x029f4640
extern i32 numtl_renderplane;

// Keeps the calls to the empty hook alive.

#include "numtl_inline.h"
// GLOBAL: LEGOBATMAN 0x029f3f40
i32 NuQFntModeStackIndex;
// GLOBAL: LEGOBATMAN 0x029edb20
i32 NuQFntModeStack[16];

// GLOBAL: LEGOBATMAN 0x029f45f4
i32 g_unk029f45f4;

// GLOBAL: LEGOBATMAN 0x029f44b0
NUMTL **g_unk029f44b0;

// GLOBAL: LEGOBATMAN 0x029f44ac
i32 g_unk029f44ac;

static void NuErrorUnk006fced0(...) {}
void Unk_HookUser_006fced0(void *p) { NuErrorUnk006fced0(p); }
static void NuErrorUnk006fcec0(...) {}
void Unk_HookUser_006fcec0(void *p) { NuErrorUnk006fcec0(p); }

static inline i32 NuMtlSetCurrentRenderPlaneInline(i32 plane) {
  i32 old;
  if (plane >= 24 || plane < 0) {
    NuErrorUnk006fceb0();
  }
  old = numtl_renderplane;
  numtl_renderplane = plane;
  return old;
}

// from saga nu2api/nu3d/nuqfnt.cpp
// FUNCTION: LEGOBATMAN 0x0072e150
extern "C" QFNTFILE *NuQFntDuplicate(QFNTFILE *font, i32 flags, i32 plane,
                                     VARIPTR *buffer, VARIPTR *end) {
  QFNTFILE *reader = font;
  QFNTFILE *duplicate;
  i32 previous_plane;
  if (font == NULL) {
    NuErrorUnk006fceb0();
  }
  duplicate = (QFNTFILE *)((buffer->addr + 15) & ~15U);
  buffer->addr = (buffer->addr + 15) & ~15U;
  buffer->addr += reader->size;
  if (buffer->addr < end->addr) {
    NuMemCpy((unsigned char *)duplicate, (unsigned char *)font, reader->size);
    duplicate->flags |= 1;
    duplicate->glyphs = duplicate->glyphs + (u32)duplicate - (u32)font;
    duplicate->unicode_map =
        duplicate->unicode_map + (u32)duplicate - (u32)font;
  }
  previous_plane = NuMtlSetCurrentRenderPlaneInline(plane);
  if (flags & 8) {
    duplicate->mtl = FUN_00727b60(1, 1, numtl_renderplane);
  } else {
    duplicate->mtl = FUN_00727b60(0, 1, numtl_renderplane);
  }
  duplicate->mtl->attribs = font->mtl->attribs;
  duplicate->mtl->tex_id = font->mtl->tex_id;
  duplicate->mtl->sort_priority = font->mtl->sort_priority;
  duplicate->mtl->attribs.word =
      (duplicate->mtl->attribs.word & ~0x10000U) | 0x20000U;
  if (flags & 8) {
    duplicate->mtl->attribs.word2 &= ~0x800000U;
  }
  if (flags & 0x40) {
    duplicate->mtl->attribs.word &= ~0xc000U;
  }
  NuMtlUpdateInline(duplicate->mtl);
  NuMtlSetCurrentRenderPlaneInline(previous_plane);
  return duplicate;
}

struct vufnt_s;
struct vufnt_s;
extern vufnt_s *system_qfont;
// GLOBAL: LEGOBATMAN 0x029f3f38
u32 NuQFntMode;

// The platform data NuQFntLoadPtr appends to a font.
struct QFntRenderData {
  u32 colour;
  char pad4[0x50 - 4];
  f32 x_scale;
  f32 y_scale;
};
struct QFntLoadView {
  char pad0[0x2c];
  f32 *x_scale;
  f32 *y_scale;
  u32 glyphs;
  u32 unicode_map;
  char pad3c[0x40 - 0x3c];
  NUMTL *mtl;
  u32 *color_abgr;
  QFntRenderData *platform_data;
};
extern "C" int sprintf(char *, const char *, ...);
extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);
struct QFntLoadResult *FUN_0072db50(char *name, u32 *cursor, u32 limit);
// FUNCTION: LEGOBATMAN 0x0072e270
extern "C" void *NuQFntLoadPtr(char *name, char *texture_path, i32 flags,
                               i32 plane, VARIPTR *buffer, VARIPTR *end) {
  VARIPTR saved;
  i32 texture_id;
  char filename[1024];
  QFntRenderData *platform;
  QFntLoadView *reader;
  i32 size;
  QFntLoadView *font =
      (QFntLoadView *)FUN_0072db50(name, (u32 *)buffer, end->addr);
  u32 address;
  char unused;
  if (font != NULL) {
    return (vufnt_s *)font;
  }
  saved = *buffer;
  buffer->addr = (buffer->addr + 15) & ~15U;
  sprintf(filename, "%s.qfn", name);
  address = buffer->addr;
  size = NuFileLoadBuffer(filename, buffer->void_ptr, end->addr - address);
  if (size != 0) {
    u32 unicode_map;
    u32 relocated;
    font = (QFntLoadView *)buffer->void_ptr;
    reader = font;
    reader->glyphs = reader->glyphs + (u32)font;
    relocated = reader->unicode_map + (u32)font;
    unicode_map = relocated;
    reader->unicode_map = unicode_map;
    buffer->addr = (buffer->addr + size + 15) & ~15U;
    platform = (QFntRenderData *)buffer->void_ptr;
    reader->platform_data = platform;
    buffer->addr += sizeof(*platform);
    platform = reader->platform_data;
    reader->x_scale = &platform->x_scale;
    reader->y_scale = &platform->y_scale;
    reader->color_abgr = &platform->colour;
    if (texture_path == NULL) {
      sprintf(filename, "%s", name);
    } else {
      sprintf(filename, "%s", texture_path);
    }
    texture_id = NuTexRead(filename, (variptr_u *)buffer, *end);
    if (texture_id != 0) {
      font->mtl = FUN_00727b60(0, 1, numtl_renderplane);
      if (font->mtl != NULL) {
        u32 attribs;
        NUMTL *material;
        font->mtl->diffuse_r = 1.0f;
        font->mtl->diffuse_g = 1.0f;
        font->mtl->diffuse_b = 1.0f;
        material = font->mtl;
        material->attribs.word = (font->mtl->attribs.word & ~0x1000U) | 0x2000U;
        attribs = font->mtl->attribs.word;
        font->mtl->attribs.word = attribs | 0xc000U;
        font->mtl->opacity = 1.0f;
        font->mtl->attribs.word = (font->mtl->attribs.word & ~14U) | 1U;
        font->mtl->attribs.word |= 0x40000U;
        font->mtl->tex_id = (i16)texture_id;
        NuMtlUpdateInline(font->mtl);
        return (vufnt_s *)font;
      }
      NuTexDestroy(texture_id);
    }
  }
  NuErrorUnk006fced0(name);
  *buffer = saved;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0072e8f0
extern "C" void NuQFntMove2d(QFNTFILE *font, f32 x, f32 y, f32 z) {
  if (NuQFntModeStackIndex < 16) {
    NuQFntModeStack[NuQFntModeStackIndex++] = (*(i32 *)&NuQFntMode);
  }
  (*(i32 *)&NuQFntMode) = 2;
  if (font == NULL) {
    font = ((QFntFile_s *)system_qfont);
  }
  if (font != NULL) {
    NuQFntMoveRS(0, (vufnt_s *)font, x, y, z);
  }
  if (NuQFntModeStackIndex > 0) {
    (*(i32 *)&NuQFntMode) = NuQFntModeStack[--NuQFntModeStackIndex];
  }
}

struct Unk0072e970Buf {
  i32 joint_count;
  i16 max_joints;
  void *joints;
  u8 *joint_flags;
};
struct Unk0072e970Anim {
  char pad0[4];
  u16 count;
};
struct Unk0072e970Obj {
  char pad0[0x168];
  i32 f168;
};
struct Unk0072e970Glob {
  char pad0[4];
  i16 count;
};
struct ANI3_BUFFER;
struct nuanimbuff_s;
extern nuanimbuff_s *globalbuffer;
struct nuanimbuff_s;
void (*JointProcAnimFn)(Unk0072e970Buf *, Unk0072e970Obj *, void *, void *);
extern "C" void *NuScratchAlloc32(i32 size);
extern "C" void NuScratchRelease(void);
struct NUHGOBJ_EVAL;
i32 findrange(NUHGOBJ_EVAL *object, i32 first_joint);

// Joints to play from first_joint on: its subtree, or all of them for 0
// (as FUN_0072d530 counts them).
static __forceinline i32 JointRangeCount(Unk0072e970Obj *obj, i32 first_joint) {
  i32 count;
  if (first_joint != 0) {
    count = findrange((NUHGOBJ_EVAL *)obj, first_joint) + 1;
  } else {
    count = obj->f168;
  }
  count -= first_joint;
  return count;
}

// FUNCTION: LEGOBATMAN 0x0072e970
void FUN_0072e970(Unk0072e970Obj *obj, Unk0072e970Anim *anim, f32 time,
                  void *a4, void *a5, void *a6, void *a7, void *a8) {
  Unk0072e970Buf buffer;
  NUVEC root_translation;
  f32 adjusted_time;
  root_translation.x = root_translation.y = root_translation.z = 0.0f;
  buffer.max_joints = ((Unk0072e970Glob *)((ANI3_BUFFER *)globalbuffer))->count;
  buffer.joint_count = 0;
  buffer.joints =
      (void *)(((u32)NuScratchAlloc32((buffer.max_joints + 1) * 48) + 15u) &
               ~15u);
  buffer.joint_flags = (u8 *)NuScratchAlloc32(buffer.max_joints);
  buffer.joint_count = anim->count;
  adjusted_time = time - 1.0;
  i32 first_joint = 0;
  i32 count = JointRangeCount(obj, first_joint);
  FUN_0070c860((ani3_playheader_s *)anim, adjusted_time, (ANI3_BUFFER *)&buffer,
               count, first_joint, obj);
  if (a4 != NULL && JointProcAnimFn != NULL) {
    JointProcAnimFn(&buffer, obj, a4, a5);
  }
  FUN_0072d000(
      (ANI3_BUFFER *)&buffer, (NUHGOBJ_EVAL *)obj, (numtx_s *)a6,
      (void (*)(numtx_s *, void *, nuvec_s *, nuvec_s *, nuvec_s *, f32))a7,
      (nuvec_s *)&root_translation.x, a8);
  NuScratchRelease();
  NuScratchRelease();
}

struct nuanimbuff_s;
void NuAnimBuffCreateScratch(nuanimbuff_s *buffer);
void NuAnimBuffDestroyScratch(nuanimbuff_s *buffer);
struct numtx_s;

// FUNCTION: LEGOBATMAN 0x0072ea60
i32 FUN_0072ea60(Unk0072e970Obj *obj, Unk0072e970Anim *anim, f32 time,
                 void *matrices, i32 count) {
  i32 joint_count = obj->f168;
  if (joint_count < count) {
    return 0;
  }
  if (anim == NULL) {
    obj->f168 = count;
    NuHGobjEval((NUHGOBJ_EVAL *)obj, 0, (NUHGOBJ_JOINT_OVERRIDE *)anim,
                (numtx_s *)matrices);
    obj->f168 = joint_count;
    return 1;
  }
  if (anim->count != joint_count) {
    return 0;
  }
  if (anim->count < count) {
    return 0;
  }
  Unk0072e970Buf buffer;
  NUVEC root_translation;
  anim->count = count;
  obj->f168 = count;
  NuAnimBuffCreateScratch((nuanimbuff_s *)&buffer);
  buffer.joint_count = anim->count;
  f32 adjusted_time = time - 1.0;
  i32 first_joint = 0;
  i32 joints = JointRangeCount(obj, first_joint);
  FUN_0070c860((ani3_playheader_s *)anim, adjusted_time, (ANI3_BUFFER *)&buffer,
               joints, first_joint, obj);
  FUN_0072d000((ANI3_BUFFER *)&buffer, (NUHGOBJ_EVAL *)obj, (numtx_s *)matrices,
               NULL, (nuvec_s *)&root_translation.x, NULL);
  NuAnimBuffDestroyScratch((nuanimbuff_s *)&buffer);
  anim->count = joint_count;
  obj->f168 = joint_count;
  return 1;
}

union DWA_CURVE_CELL;
struct AnimHdrView;
void PCBuildLegacySkeletalJoint(DWA_CURVE_CELL *curves, i8 *formats,
                                u8 node_flags, NUANIM_TIME2 *time,
                                NUHGOBJ_EVAL_JOINT *joint, NUVEC *scale,
                                NUVEC *parent_scale, NUMTX *matrix,
                                NUHGOBJ_JOINT_OVERRIDE *override,
                                NUVEC *root_translation,
                                NUVEC *locator_translation);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
// GLOBAL: LEGOBATMAN 0x029f3f58
extern i32 ddmaxjoints;
// GLOBAL: LEGOBATMAN 0x009696f0
extern NUMTX numtx_identity;

struct Unk0072eb50Obj {
  char pad0[0x168];
  i32 joint_count;            // 0x168
  NUHGOBJ_EVAL_JOINT *joints; // 0x16c
  char pad170[0x178 - 0x170];
  i32 override_map_count; // 0x178
  u8 *override_map;       // 0x17c
};
struct Unk0072eb50Anim {
  u32 magic;              // 0x00
  i16 node_count;         // 0x04
  i16 curve_count;        // 0x06
  u32 pad8;               // 0x08
  DWA_CURVE_CELL *curves; // 0x0c
  i8 *curve_types;        // 0x10
  i8 *node_flags;         // 0x14
};
typedef void (*Unk0072eb50RootFn)(NUMTX *, void *, NUVEC *, void *, NUVEC *,
                                  f32);

// FUNCTION: LEGOBATMAN 0x0072eb50
extern "C" void NuHGobjEvalAnim2Root(Unk0072eb50Obj *object,
                                     Unk0072eb50Anim *animation, f32 time,
                                     i32 override_count,
                                     NUHGOBJ_JOINT_OVERRIDE *overrides,
                                     NUMTX *matrices, Unk0072eb50RootFn root_fn,
                                     void *root_data) {
  NUVEC scales[256];
  NUHGOBJ_JOINT_OVERRIDE *joint_overrides[256];
  NUANIM_TIME2 anim_time;
  NUMTX local_matrix;
  NUVEC translation;
  NUVEC locator_translation;
  u8 i;
  if ((animation->magic & 0xffffff00) == 0x414e4900) {
    FUN_0072e970((Unk0072e970Obj *)object, (Unk0072e970Anim *)animation, time,
                 (void *)override_count, overrides, matrices, (void *)root_fn,
                 root_data);
    return;
  }
  if (object->joint_count > ddmaxjoints) {
    ddmaxjoints = object->joint_count;
  }
  scales[255].x = 1.0f;
  scales[255].y = 1.0f;
  scales[255].z = 1.0f;
  NuAnimData2CalcTime((AnimHdrView *)animation, time, &anim_time);
  if (override_count != 0) {
    memset(joint_overrides, 0, object->joint_count * 4);
    for (i = 0; (i32)i < override_count; ++i) {
      if ((i32)overrides[i].joint_index < object->override_map_count) {
        u8 index = object->override_map[overrides[i].joint_index];
        if (index != 255) {
          joint_overrides[index] = &overrides[i];
        }
      }
    }
  }
  for (i = 0; (i32)i < object->joint_count; ++i) {
    NUMTX *output = &matrices[i];
    NUHGOBJ_JOINT_OVERRIDE *override_anim;
    DWA_CURVE_CELL *curves;
    i8 *types;
    i32 flags;
    if ((i32)i >= animation->node_count) {
      *output = numtx_identity;
      continue;
    }
    override_anim = override_count != 0 ? joint_overrides[i] : NULL;
    curves = (DWA_CURVE_CELL *)((u32)animation->curves +
                                i * animation->curve_count * 4);
    types = &animation->curve_types[i * animation->curve_count];
    flags = animation->node_flags[i];
    if (i == 0) {
      PCBuildLegacySkeletalJoint(
          curves, types, flags, &anim_time, &object->joints[i], &scales[i],
          &scales[object->joints[i].parent_index], &local_matrix, override_anim,
          &translation, &locator_translation);
    } else {
      PCBuildLegacySkeletalJoint(curves, types, flags, &anim_time,
                                 &object->joints[i], &scales[i],
                                 &scales[object->joints[i].parent_index],
                                 &local_matrix, override_anim, NULL, NULL);
    }
    if (i == 0 && root_fn != NULL) {
      root_fn(&local_matrix, root_data, &translation, NULL,
              &locator_translation, 0.0f);
    }
    u8 parent = object->joints[i].parent_index;
    if (parent == 255) {
      if (flags & 0x40) {
        scales[i].x = 1.0f;
        scales[i].y = 1.0f;
        scales[i].z = 1.0f;
      }
      *output = local_matrix;
    } else {
      NuMtxMulVU0(output, &local_matrix, &matrices[parent]);
    }
  }
}

struct Unk0072ee60Anim {
  char pad0[4];
  u16 count;
  char pad6[0xd];
  u8 flag;
};
extern unsigned char ForceEulerToQuat;
extern int NumQuatPushes;
extern unsigned char QuatPushes[4];

// FUNCTION: LEGOBATMAN 0x0072ee60
void FUN_0072ee60(Unk0072e970Obj *obj, Unk0072ee60Anim *a1, f32 t1,
                  Unk0072ee60Anim *a2, f32 t2, f32 w, void *a4, void *a5,
                  void *a6, void *a7, void *a8) {
  Unk0072e970Buf buf;
  NUVEC root;
  __declspec(align(16)) f32 blend[12];
  buf.max_joints = ((Unk0072e970Glob *)((ANI3_BUFFER *)globalbuffer))->count;
  buf.joint_count = 0;
  void *p = NuScratchAlloc32((buf.max_joints + 1) * 0x30);
  buf.joints = (void *)(((u32)p + 0xf) & ~0xf);
  buf.joint_flags = (u8 *)NuScratchAlloc32(buf.max_joints);
  root.x = root.y = root.z = 0.0f;
  unsigned char prev = ForceEulerToQuat;
  unsigned char nv = (a1->flag | a2->flag) & 1 | prev;
  if (NumQuatPushes < 4) {
    QuatPushes[NumQuatPushes++] = ForceEulerToQuat;
    ForceEulerToQuat = nv;
  } else {
    NuErrorUnk006fceb0();
  }
  i32 first_joint = 0;
  FUN_0072d530((ANI3_BUFFER *)&buf, (ani3_playheader_s *)a1, t1, 1, 0.0f,
               first_joint, obj, (ANI3_JOINT *)blend);
  buf.joint_count = a2->count;
  i32 joints = JointRangeCount(obj, first_joint);
  FUN_0070d900((ani3_playheader_s *)a2, t2 - 1.0f, (ANI3_BUFFER *)&buf, w,
               joints, first_joint, blend, obj);
  if (a4 != NULL && JointProcAnimFn != NULL) {
    JointProcAnimFn(&buf, obj, a4, a5);
  }
  FUN_0072d000(
      (ANI3_BUFFER *)&buf, (NUHGOBJ_EVAL *)obj, (numtx_s *)a6,
      (void (*)(numtx_s *, void *, nuvec_s *, nuvec_s *, nuvec_s *, f32))a7,
      (nuvec_s *)&root.x, a8);
  NuScratchRelease();
  NuScratchRelease();
  if (NumQuatPushes != 0) {
    ForceEulerToQuat = QuatPushes[--NumQuatPushes];
  } else {
    Unk_006fceb0();
  }
}

// FUNCTION: LEGOBATMAN 0x0072efe0
void Unk_0072efe0(Unk0072e970Obj *obj, Unk0072ee60Anim *a1, f32 t1,
                  Unk0072ee60Anim *a2, f32 t2, f32 w, void *a4, void *a5,
                  void *a6, void *a7, void *a8) {
  if ((*(u32 *)a1 & 0xffffff00) == 0x414e4900) {
    FUN_0072ee60(obj, a1, t1, a2, t2, w, a4, a5, a6, a7, a8);
    return;
  }
  Unk_006fceb0();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730880
void NuTimeBarInit(void) {
  VARIPTR unused_buffer;
  unused_buffer.addr = 0;
  NuTimeBarInitEx(NULL, unused_buffer);
}

#include "../numath/numtx.h"
#include "../numath/nuplane.h"
#include "../numath/nuvec.h"
#include "nucamera.h"

struct Cam716b20;
extern Cam716b20 *NuPortalCameraSelect;

// The same statics as nu3d_includes.cpp. VC8 needs their internal linkage
// until these parts of nu3d_includes.cpp are built together.

struct Unk00731950List {
  i32 *ids;
  i32 count;
  NUNATIVETEX **tex;
};


// FUNCTION: LEGOBATMAN 0x00731760
int FUN_00731760(Unk00731760Scene *scene, int id) {
  if (id == -1) {
    return 0;
  }
  int idx = id & 0x3fff;
  if (idx < scene->count && idx >= 0) {
    if (id & 0x4000) {
      int r = FUN_00728340(scene, id);
      if (r != 0) {
        return r;
      }
      NuErrorUnk006fcec0();
      int tid = NuTexGetUnresolvedTextureTIDPS();
      NuTexAddReference(tid, (NUGSCN *)scene);
      return tid;
    }
    return scene->table[id];
  }
  NuErrorUnk006fcec0(*scene->p110);
  return 0;
}

struct Unk007317d0Mtl {
  char pad0[0x44];
  u32 flags44;
  char pad48[0x74 - 0x48];
  i16 w74;
  char pad76[0xb8 - 0x76];
  i32 f_b8, f_bc, f_c0, f_c4;
  char pad_c8[0xe8 - 0xc8];
  i32 f_e8, f_ec;
  char pad_f0[0xfc - 0xf0];
  i32 f_fc, f_100, f_104, f_108, f_10c, f_110;
  char pad114[0x24c - 0x114];
  i32 f_24c;
  char pad250[0x298 - 0x250];
  i32 f_298, f_29c;
  char pad2a0[0x2c0 - 0x2a0];
  u16 w2c0;
};
struct Unk007317d0Scene {
  char pad0[0xc];
  Unk007317d0Mtl **mtls;
  i32 count;
};

// FUNCTION: LEGOBATMAN 0x007317d0
void FUN_007317d0(Unk007317d0Scene *s) {
  i32 i;
  for (i = 0; i < s->count; i++) {
    Unk007317d0Mtl *m = s->mtls[i];
    s->mtls[i]->w74 = 0;
    m->f_fc = FUN_00731760((Unk00731760Scene *)s, m->f_fc);
    m->f_e8 = FUN_00731760((Unk00731760Scene *)s, m->f_e8);
    m->f_100 = FUN_00731760((Unk00731760Scene *)s, m->f_100);
    m->f_ec = FUN_00731760((Unk00731760Scene *)s, m->f_ec);
    m->f_104 = FUN_00731760((Unk00731760Scene *)s, m->f_104);
    m->f_24c = FUN_00731760((Unk00731760Scene *)s, m->f_24c);
    m->f_108 = FUN_00731760((Unk00731760Scene *)s, m->f_108);
    m->f_b8 = FUN_00731760((Unk00731760Scene *)s, m->f_b8);
    m->f_bc = FUN_00731760((Unk00731760Scene *)s, m->f_bc);
    m->f_c0 = FUN_00731760((Unk00731760Scene *)s, m->f_c0);
    m->f_c4 = FUN_00731760((Unk00731760Scene *)s, m->f_c4);
    m->f_10c = FUN_00731760((Unk00731760Scene *)s, m->f_10c);
    m->f_110 = FUN_00731760((Unk00731760Scene *)s, m->f_110);
    m->f_298 = FUN_00731760((Unk00731760Scene *)s, m->f_298);
    m->f_29c = FUN_00731760((Unk00731760Scene *)s, m->f_29c);
    s->mtls[i]->flags44 &= 0xffbfffff;
    Unk007317d0Mtl *m2 = s->mtls[i];
    NuMtlUpdatePS((numtl_s *)m2);
    m2->w2c0 += 1;
  }
  FUN_006f0c00((Unk006f0cd0Obj *)s);
}

// FUNCTION: LEGOBATMAN 0x00731950
int FUN_00731950(Unk00731950List *list, int tid) {
  NUNATIVETEX *texture;
  i32 result = -1;
  u32 i;
  i32 j;
  i32 matched;

  if (tid != 0) {
    if (tid == NuTexGetUnresolvedTextureTIDPS()) {
      if (tid > 0) {
        NUNATIVETEX *ref_texture = g_unk029f1884[tid - 1];
        if (ref_texture != NULL) {
          --ref_texture->ref_count;
        }
      }
    } else {
      texture = tid <= 0 ? NULL : g_unk029f1884[tid - 1];
      for (i = 0; i != (u32)list->count; ++i) {
        matched = 1;
        for (j = 0; j < 16; ++j) {
          if (texture->checksum[j] != list->tex[i]->checksum[j]) {
            matched = 0;
            break;
          }
        }
        if (!matched) {
          continue;
        }
        if (list->ids[i] != tid) {
          continue;
        }
        if (list->tex[i]->ref_count < 0) {
          if (tid > 0) {
            NUNATIVETEX *ref_texture = g_unk029f1884[tid - 1];
            if (ref_texture != NULL) {
              --ref_texture->ref_count;
            }
          }
          result = i | 0x4000;
        } else {
          result = i;
        }
        break;
      }
      if (result == -1) {
        NuErrorUnk006fcec0();
      }
    }
  }
  return result;
}

struct Unk00731a50Sub {
  int pad0;
  int f4, f8, fc, f10;
  char pad14[0x34 - 0x14];
  int f34, f38;
  char pad3c[0x48 - 0x3c];
  int f48, f4c, f50, f54, f58, f5c;
  char pad60[0x198 - 0x60];
  int f198;
  char pad19c[0x1e4 - 0x19c];
  int f1e4, f1e8;
};
struct Unk00731a50Item {
  char pad0[0xb4];
  Unk00731a50Sub sub;
};

// FUNCTION: LEGOBATMAN 0x00731a50
void FUN_00731a50(Unk00731950List *list) {
  for (int i = 0; i < *(int *)((char *)list + 0x10); i++) {
    Unk00731a50Sub *s = &(*(Unk00731a50Item ***)((char *)list + 0xc))[i]->sub;
    s->f48 = FUN_00731950(list, s->f48);
    s->f34 = FUN_00731950(list, s->f34);
    s->f4c = FUN_00731950(list, s->f4c);
    s->f38 = FUN_00731950(list, s->f38);
    s->f50 = FUN_00731950(list, s->f50);
    s->f198 = FUN_00731950(list, s->f198);
    s->f54 = FUN_00731950(list, s->f54);
    s->f4 = FUN_00731950(list, s->f4);
    s->f8 = FUN_00731950(list, s->f8);
    s->fc = FUN_00731950(list, s->fc);
    s->f10 = FUN_00731950(list, s->f10);
    s->f58 = FUN_00731950(list, s->f58);
    s->f5c = FUN_00731950(list, s->f5c);
    s->f1e4 = FUN_00731950(list, s->f1e4);
    s->f1e8 = FUN_00731950(list, s->f1e8);
  }
  Unk_006f0cd0((Unk006f0cd0Obj *)list);
}

#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../nucore/nuthread.h"

extern "C" int NuFileExtConvert(char *dest, char *path, i32 size);
i32 NuFileReadInt(int file);
u32 NuFileReadUnsignedInt(int file);
// Stand-in for 0x006fcea0 (empty, lives in numainfilter_gen_unk.cpp).
static void FUN_006fcea0(...) {}
struct NuTexAnm;
NuTexAnm *NuTexAnimEnvCreate(int *heap, int p2, int p3, int p4);
struct NUDISPLAY_LIST_VIEW;

struct Unk00731b70Anim {
  Unk00731b70Anim *next; // 0x00
  Unk00731b70Anim *prev; // 0x04
  u32 ids;               // 0x08
  i16 count;             // 0x0c
  u8 flags;              // 0x0e
  u8 pad0f;
  u32 mtl;              // 0x10
  NuTexAnm *env;        // 0x14
  u32 pad18;            // 0x18
  const char *progname; // 0x1c
};
struct Unk00731b70Dl {
  char pad0[0x48];
  u8 *vis; // 0x48
  char pad4c[0x6c - 0x4c];
  i32 vcount; // 0x6c
  char pad70[0x80 - 0x70];
  u32 local_state; // 0x80
};
struct Unk00731b70Scene {
  u32 *tids;          // 0x00
  i32 ntex;           // 0x04
  NUNATIVETEX **texs; // 0x08
  u32 *mtls;          // 0x0c
  char pad10[0x40 - 0x10];
  u32 f40, f44;
  char pad48[0x60 - 0x48];
  i32 nanim;              // 0x60
  Unk00731b70Anim *anims; // 0x64
  u16 *idtab;             // 0x68
  u32 f6c;
  char pad70[0xe4 - 0x70];
  u32 fe4;
  char pade8[0x110 - 0xe8];
  Unk00731b70Dl *dl; // 0x110
  char pad114[0x168 - 0x114];
  i32 charver; // 0x168
  char pad16c[0x1d4 - 0x16c];
  u32 f1d4, f1d8;
  char pad1dc[0x1f4 - 0x1dc];
  i32 legacy; // 0x1f4
};
void FUN_007317d0(Unk007317d0Scene *s);

struct PC_TEXTURE_ANIM_LIST;
// GLOBAL: LEGOBATMAN 0x029f3f4c
extern PC_TEXTURE_ANIM_LIST *ntal_first;
// GLOBAL: LEGOBATMAN 0x009a6ddc
extern i32 nutexanm_critical_section;
// GLOBAL: LEGOBATMAN 0x00adf6d8
extern i32 g_unk00adf6d8;
// GLOBAL: LEGOBATMAN 0x00adf6d4
extern int DAT_00adf6d4;

static __forceinline void QfntTexAnimAddList(Unk00731b70Anim *anims) {
  PC_TEXTURE_ANIM_LIST *node;
  if (anims == 0) {
    return;
  }
  NuThreadCriticalSectionBegin(nutexanm_critical_section);
  if (ntal_free != 0) {
    node = ntal_free;
    if (ntal_free->next == 0) {
      FUN_006fcea0();
    }
    ntal_free = ntal_free->next;
    node->next = ntal_first;
    node->previous = 0;
    node->first = anims;
    if (node->next != 0) {
      node->next->previous = node;
    }
    ntal_first = node;
  }
  NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

// FUNCTION: LEGOBATMAN 0x00731b70
static Unk00731b70Scene *FUN_00731b70(char *path, u32 *buf, variptr_u end,
                                      u32 *data) {
  char converted_path[1024 + 1];
  Unk00731b70Scene *scene;
  i32 file;
  i32 size;
  i32 version;
  i32 max_version;
  i32 i;
  u32 start;
  u32 data_start;
  (*(volatile i32 *)&g_unk029f4004) = 0;
  start = 0;
  // Exact, but this spelling is a guess: `size` is 0 on both paths and the
  // compiler only sees that late, so it keeps the zero in edi for the open.
  size = data != 0 ? (i32)start : 0;
  if (data == 0) {
    u32 magic;
    u32 file_version;
    u32 gfx_offset;
    NuFileExtConvert(converted_path, path, sizeof(converted_path) - 1);
    if (*buf >= end.addr || *buf == 0 || end.addr == 0) {
      return 0;
    }
    start = *buf;
    file = NuFileOpen(converted_path, 0);
    if (file == size) { // a guess too: 0, compared in edi
      Unk_006fcec0(converted_path);
      file = 0;
      goto fail;
    }
    magic = NuFileReadUnsignedInt(file);
    size = -NuFileReadInt(file);
    file_version = NuFileReadUnsignedInt(file);
    gfx_offset = NuFileReadUnsignedInt(file);
    if (magic != 0x3032554e) {
      i32 remaining;
      i32 uploaded;
      i32 done;
      i32 chunk;
      char *dest;
      u32 *header;
      NuFileClose(file);
      file = NuFileOpen(converted_path, 0);
      remaining = (i32)NuFileOpenSize(file);
      *buf = (*buf + 31) & ~31u;
      data_start = *buf;
      uploaded = FUN_006f0520((variptr_u *)buf, end, file, converted_path, 0);
      if (uploaded < 0) {
        goto fail;
      }
      remaining -= uploaded;
      *buf = (*buf + 31) & ~31u;
      header = (u32 *)*buf;
      *buf += remaining;
      if (*buf > end.addr) {
        FUN_006fcea0(converted_path);
        goto fail;
      }
      done = 0;
      dest = (char *)header;
      for (i = 0; i < remaining; i += 0x100000) {
        chunk = 0x100000;
        if (done + 0x100000 > remaining) {
          chunk = remaining - done;
        }
        NuFileRead(file, dest, chunk);
        dest += chunk;
        done += chunk;
        if ((*(volatile i32 *)&g_unk029f4004) != 0) {
          goto fail;
        }
      }
      size = remaining;
      header += 2;
      version = header[0];
      header += 4;
      scene = *(Unk00731b70Scene **)NuPtrBlockFix(header);
    } else {
      i32 done;
      i32 chunk;
      i32 remaining;
      char *dest;
      if (gfx_offset == 0) {
        size = (i32)NuFileOpenSize(file);
      }
      data_start = (*buf + 31) & ~31u;
      *buf = data_start + size;
      if (*buf > end.addr) {
        FUN_006fcea0(converted_path);
        goto fail;
      }
      ((u32 *)data_start)[0] = 0x3032554e;
      ((u32 *)data_start)[1] = size;
      ((u32 *)data_start)[2] = file_version;
      ((u32 *)data_start)[3] = gfx_offset;
      dest = (char *)data_start + 16;
      remaining = size - 16;
      done = 0;
      for (i = 0; i < remaining; i += 0x100000) {
        chunk = 0x100000;
        if (done + 0x100000 > remaining) {
          chunk = size - done - 16;
        }
        NuFileRead(file, dest, chunk);
        dest += chunk;
        done += chunk;
        if ((*(volatile i32 *)&g_unk029f4004) != 0) {
          goto fail;
        }
      }
      version = ((u32 *)data_start)[2];
      scene = *(Unk00731b70Scene **)NuPtrBlockFix((u32 *)data_start + 6);
      if (gfx_offset != 0) {
        *buf = (*buf + 31) & ~31u;
        if (FUN_006f0520((variptr_u *)buf, end, file, converted_path,
                         (Unk6f0520Scene *)scene) < 0) {
          goto fail;
        }
      }
    }
    NuFileClose(file);
    file = -1;
  } else {
    data_start = (u32)data;
    version = data[2];
    scene = *(Unk00731b70Scene **)NuPtrBlockFix(data + 6);
  }
  if (scene == 0) {
    return 0;
  }
  max_version = 3;
  if (scene->charver > 0) {
    max_version = 4;
  }
  if (version < 0 || version > max_version) {
    FUN_006fcea0(converted_path, version, 0, max_version);
    goto fail;
  }
  if (version < 2) {
    scene->legacy = 1;
  }
  scene->dl->local_state = (*buf + 15) & ~15u;
  *buf = ((*buf + 15) & ~15u) + 0x29c;
  if (*buf > end.addr) {
    FUN_006fcea0(converted_path);
    goto fail;
  }
  memset((void *)scene->dl->local_state, 0, 0x29c);
  scene->f1d4 = data_start;
  if (data == 0) {
    scene->f1d8 = size;
  } else {
    scene->f1d8 = 0;
  }
  if (NuInitItemLinks((Unk006f0bb0Obj *)scene, buf, end.addr, converted_path) ==
      0) {
    goto fail;
  }
  for (i = 0; i < scene->ntex; i++) {
    NUNATIVETEX *texture = scene->texs[i];
    if (texture->ref_count < 0) {
      scene->tids[i] = 0xabcdabcd;
    } else {
      scene->tids[i] = NuTexCreateNative((nunativetex_s *)texture);
      if (scene->tids[i] == 0) {
        FUN_006fcea0(converted_path);
        goto fail;
      }
    }
  }
  // Exact, but this spelling is a guess: both arms make the same call.
  if (version < 2) {
    FUN_007317d0((Unk007317d0Scene *)scene);
  } else {
    FUN_007317d0((Unk007317d0Scene *)scene);
  }
  {
    i32 texture_count = 0;
    i32 last;
    for (i = 0; i < scene->nanim; i++) {
      last = scene->anims[i].ids + scene->anims[i].count;
      if (last > texture_count) {
        texture_count = last;
      }
    }
    for (i = 0; i < texture_count; i++) {
      u16 index = scene->idtab[i];
      scene->idtab[i] = (u16)scene->tids[index];
    }
  }
  for (i = 0; i < scene->nanim; i++) {
    Unk00731b70Anim *anim = &scene->anims[i];
    TEXTURE_ANIM_PROGRAM *prog = GHGTextureProgramsPC;
    const char *name;
    anim->next = 0;
    anim->prev = 0;
    anim->ids = (u32)(scene->idtab + anim->ids);
    anim->flags = 0;
    anim->mtl = scene->mtls[anim->mtl];
    name = anim->progname;
    while (prog != 0) {
      if (NuStrICmp(name, prog->name) == 0) {
        break;
      }
      prog = prog->next;
    }
    anim->env = NuTexAnimEnvCreate((int *)buf, anim->mtl, anim->ids, (int)prog);
  }
  for (i = 0; i < scene->nanim - 1; i++) {
    scene->anims[i].next = &scene->anims[i + 1];
    scene->anims[i + 1].prev = &scene->anims[i];
  }
  QfntTexAnimAddList(scene->anims);
  if (scene->dl != 0) {
    FUN_00720810((nudisplay_scene_view_s *)scene->dl, buf);
  }
  scene->fe4 = scene->f6c;
  FUN_006f0da0((Unk006f0da0Scene *)scene);
  scene->f1d8 = *buf - data_start;
  scene->f40 = 0;
  scene->f44 = 0;
  for (i = 0; i != scene->dl->vcount; i++) {
    if (DAT_00adf6d4 != 0) {
      if (g_unk00adf6d8 != 0) {
        scene->dl->vis[i] |= 0x20;
      }
    } else {
      scene->dl->vis[i] &= ~0x20;
    }
  }
  return scene;
fail:
  if (file > 0) {
    NuFileClose(file);
  }
  if (start != 0) {
    i32 used = *buf - start;
    if (used > 0) {
      memset((void *)start, 0, used);
    }
    *buf = start;
  }
  (*(volatile i32 *)&g_unk029f4004) = 0;
  return 0;
}

void FUN_00712d80(i32 key);
void NuPtrBlockRelocate(void *block, unsigned int base);
// The original passes buf and size too; the callee reads only two arguments.
// Stand-in for 0x006f10b0 (empty, lives in unk_006f3b70.cpp).
static void Unk_006f10b0(...) {}

static inline NUNATIVETEX *QfntTexGetDimensions(i32 tid) {
  if (tid <= 0) {
    return 0;
  }
  return g_unk029f1884[tid - 1];
}
static inline i32 QfntTexGetRefCount(i32 tid) {
  NUNATIVETEX *t = QfntTexGetDimensions(tid);
  if (t != 0) {
    return t->ref_count;
  }
  return 0;
}
static inline void QfntTexDestroy(i32 tid) {
  i32 index = tid - 1;
  if (QfntTexGetRefCount(tid) <= 0) {
    NuTexDestroyPS(g_unk029f1884[index]);
    g_unk029f1884[index] = 0;
  } else {
    NUNATIVETEX *t = g_unk029f1884[index];
    if (t != 0) {
      --t->ref_count;
    }
  }
}
static inline i32 QfntTexCreateNative(NUNATIVETEX *tex) {
  if (tex == 0) {
    return 0;
  }
  for (i32 i = 0; i < g_unk029ee878; i++) {
    if (g_unk029f1884[i] == 0) {
      g_unk029f1884[i] = tex;
      g_unk029f1aac[i] = g_unk029e6510++;
      NuTexCreatePS(tex);
      return i + 1;
    }
  }
  NuErrorUnk006fcec0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00732220
Unk00731b70Scene *FUN_00732220(Unk00731b70Scene *scene, u32 *buf) {
  u32 saved[0xa7];
  u32 size;
  u8 *source;
  i32 delta;
  i32 i;
  size = scene->f1d8;
  source = (u8 *)scene->f1d4;
  *buf = (*buf + 0x1f) & 0xffffffe0;
  delta = (u8 *)*buf - source;
  if (size == 0 || source == 0) {
    Unk_006fceb0();
    return 0;
  }
  NuMemCpy((unsigned char *)saved, (unsigned char *)scene->dl->local_state,
           0x29c);
  FUN_00731a50((Unk00731950List *)scene);
  FUN_00712d80((i32)scene->anims);
  FUN_00720900((nudisplay_scene_view_s *)scene->dl);
  for (i = 0; i < scene->ntex; i++) {
    QfntTexDestroy(scene->tids[i]);
  }
  Unk_006f10b0(scene);
  NuErrorUnk006fced0(source, *buf);
  NuMemCpy((unsigned char *)*buf, source, size);
  Unk00731b70Scene *moved = (Unk00731b70Scene *)((u8 *)scene + delta);
  u32 data = moved->f1d4 + delta;
  NuPtrBlockRelocate(source + delta + 0x18, delta);
  moved->f1d4 = data;
  *buf += size;
  PCRebaseNativeScene((struct NUGSCN_s *)moved, delta, buf, size);
  for (i = 0; i != moved->nanim; i++) {
    Unk00731b70Anim *a = &moved->anims[i];
    a->mtl += delta;
    a->env = (NuTexAnm *)((u8 *)a->env + delta);
  }
  for (i = 0; i < moved->nanim - 1; i++) {
    moved->anims[i].next =
        (Unk00731b70Anim *)((u8 *)moved->anims[i].next + delta);
    moved->anims[i + 1].prev =
        (Unk00731b70Anim *)((u8 *)moved->anims[i + 1].prev + delta);
  }
  for (i = 0; i < moved->ntex; i++) {
    moved->tids[i] = QfntTexCreateNative(moved->texs[i]);
  }
  FUN_007317d0((Unk007317d0Scene *)moved);
  QfntTexAnimAddList(moved->anims);
  moved->dl->local_state = (*buf + 0xf) & 0xfffffff0;
  *buf = ((*buf + 0xf) & 0xfffffff0) + 0x29c;
  NuMemCpy((unsigned char *)moved->dl->local_state, (unsigned char *)saved,
           0x29c);
  moved->f40 = 0;
  moved->f44 = 0;
  if (moved->dl != 0) {
    FUN_00720810((nudisplay_scene_view_s *)moved->dl, buf);
  }
  return moved;
}

// FUNCTION: LEGOBATMAN 0x00732510
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u end, char *path) {
  return (nugscn_s *)FUN_00731b70(path, (u32 *)buf, end, 0);
}

struct Unk00732530Obj {
  char pad0[0xc];
  int *items;
  int count;
};
extern int DAT_00adf6d4;

// FUNCTION: LEGOBATMAN 0x00732530
extern "C" Unk00732530Obj *NuGHGRead(char *path, variptr_u *buf_,
                                     variptr_u end) {
  u32 *buf = (u32 *)buf_;
  int i = 0;
  DAT_00adf6d4 = 1;
  Unk00732530Obj *obj =
      (Unk00732530Obj *)FUN_00731b70(path, (u32 *)buf, end, 0);
  if (obj != 0 && obj->count != 0) {
    do {
      char *m = (char *)obj->items[i];
      *(unsigned *)(m + 0x270) |= 0x400000;
      char *m2 = (char *)obj->items[i];
      NuMtlUpdatePS((numtl_s *)m2);
      *(short *)(m2 + 0x2c0) += 1;
      i++;
    } while (i != obj->count);
    DAT_00adf6d4 = 0;
    return obj;
  }
  DAT_00adf6d4 = i;
  return obj;
}

// FUNCTION: LEGOBATMAN 0x00732690
void NuHGobjDestroy(void *obj) { NuGScnRemove((Unk007325c0Obj *)obj); }

// FUNCTION: LEGOBATMAN 0x007326a0
Unk00731b70Scene *FUN_007326a0(u32 *data) {
  variptr_u end;
  end.void_ptr = 0;
  return FUN_00731b70(0, 0, end, data);
}

// FUNCTION: LEGOBATMAN 0x007326c0
Unk00731b70Scene *FUN_007326c0(u32 *data, u32 *buf, variptr_u end) {
  return FUN_00731b70(0, buf, end, data);
}

// nu2api/nu3d, file unknown: NuMotionFilterGen::initResources (RTTI vtable
// 0x89842c slot 1; Mac binds four shader parameters by name).

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/nufile.h"
#include "../nucore/numem.h"
#include "../nucore/nuthread.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4.h"
#include "../numath/nuvec4_state.h"
#include "nu3d_types.h"
#include "nucamera.h"
#include "nupostfilter_ctors.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

struct NuFramebuffer;
struct NuProxyAttachment;

// 12-byte port entry; only the reference count is evidenced.

// Entries first.

// GLOBAL: LEGOBATMAN 0x029edfa0
static u8 g_unk029edfa0[0x800];
// GLOBAL: LEGOBATMAN 0x029f4648
static VirtualStackAllocator g_unk029f4648(g_unk029edfa0, 0x800);

// The original has all of nu3d in one unit, so this is inlined.
inline NuDataPortManager::NuDataPortManager() {}
inline NuDataPortManager::~NuDataPortManager() {}

// GLOBAL: LEGOBATMAN 0x029f82f0
NuDataPortManager g_unk029f82f0; // the data port manager

void NuVpSetPosition2(f32 x, f32 y);

extern i32 PS2_VCNTR_X;

extern i32 PS2_VREZ_W;

extern i32 PS2_REZ_W;

extern i32 PS2_VCNTR_Y;

extern i32 PS2_VREZ_H;

extern i32 PS2_REZ_H;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007326e0
void NuVpSetPosition(f32 x, f32 y) {
  f32 pixel_height = (f32)PS2_REZ_H;
  f32 virtual_height = (f32)PS2_VREZ_H;
  f32 y_ratio = NuFdiv(pixel_height, virtual_height);
  f32 y_offset = (f32)((f64)y * 0.0625 - ((f32)PS2_VCNTR_Y - (PS2_REZ_H >> 1)));
  f32 new_y = NuFdiv(y_offset, y_ratio);
  f32 pixel_width = (f32)PS2_REZ_W;
  f32 virtual_width = (f32)PS2_VREZ_W;
  f32 x_ratio = NuFdiv(pixel_width, virtual_width);
  f32 x_offset = (f32)((f64)x * 0.0625 - ((f32)PS2_VCNTR_X - (PS2_REZ_W >> 1)));
  f32 new_x = NuFdiv(x_offset, x_ratio);
  NuVpSetPosition2(new_x, new_y);
}

void NuVpSetSize2(f32 width, f32 height);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00732840
void NuVpSetSize(f32 width, f32 height) {
  f32 new_height = (height * 0.0625) / ((f64)PS2_REZ_H / PS2_VREZ_H);
  f32 new_width = (width * 0.0625) / ((f64)PS2_REZ_W / PS2_VREZ_W);
  NuVpSetSize2(new_width, new_height);
}

void FUN_0071ddc0(f32 *p, f32 r, u16 a, u16 b, u16 c, u16 d, int flag);

// FUNCTION: LEGOBATMAN 0x007328a0
void FUN_007328a0(nuvec_s *p_, f32 r, i32 a, i32 b, i32 c, i32 d) {
  f32 *p = (f32 *)p_;
  FUN_0071ddc0(p, r, a, b, c, d, 0);
}

void NuStrCat(char *dst, const char *src);

// FUNCTION: LEGOBATMAN 0x007328d0
i32 FUN_007328d0(i32 *obj, u32 idx, char *path, u32 *buf, i32 end) {
  if (obj != 0 && idx < 8) {
    if (obj[idx] >= 0)
      NuTexDestroy(obj[idx]);
    if (obj[idx + 8] >= 0)
      NuTexDestroy(obj[idx + 8]);
    i32 id = NuTexRead(path, (variptr_u *)buf, *(variptr_u *)&end);
    obj[idx] = id;
    if (id != 0) {
      obj[16] = NuTexUnk006e6880(buf, end, id, QfntTexGetDimensions(id)->width,
                                 QfntTexGetDimensions(id)->height, 1);
      NuStrCat(path, "tree");
      id = NuTexRead(path, (variptr_u *)buf, *(variptr_u *)&end);
      obj[idx + 8] = id;
      if (id != 0)
        obj[17] =
            NuTexUnk006e6880(buf, end, id, QfntTexGetDimensions(id)->width,
                             QfntTexGetDimensions(id)->height, 1);
    } else {
      obj[idx] = -1;
    }
    return obj[idx];
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x007329e0
void FUN_007329e0(int *obj, int idx) {
  if (obj != 0) {
    if (obj[idx] > 0) {
      NuTexDestroy(obj[idx]);
      obj[idx] = -1;
      obj[0x10] = 0;
    }
    if (obj[0x11] != 0) {
      NuTexDestroy(obj[idx + 8]);
      obj[idx + 8] = -1;
      obj[0x11] = 0;
    }
  }
}

struct NUDISPLAY_LIST_VIEW;
extern "C" void NuDisplayListCreate(NUDISPLAY_LIST_VIEW *scene, u32 *buffer,
                                    u32 end, i32 item_count, i32 material_count,
                                    i32 unused5, i32 unused6, i32 sort_count,
                                    i32 unused8, i32 unused9);

// 16-byte display-list item.
struct DynItem732a40 {
  u8 type;
  u8 id;
  u8 *next; // 0x04
  u32 pad8[2];
};
// Display-list special material, saga NUDISPLAYLISTSPECIAL.
struct DynList732a40 {
  void *scene;     // 0x00
  i32 material_id; // 0x04
  u32 pad8;
  DynItem732a40 *mtl_item; // 0x0c
  u32 pad10[2];
  DynItem732a40 *dynamic_geometry; // 0x18
};

struct Unk6eaf10;

// GLOBAL: LEGOBATMAN 0x009a7264
// same variable as the static in nulgt_unk.cpp; probably one file in the
// original
static i32 g_unk009a7264 = 8;
// GLOBAL: LEGOBATMAN 0x009a7268
static i32 g_unk009a7268 = 6;
// GLOBAL: LEGOBATMAN 0x009a7830
char *g_unk009a7830 = "Dynamic Material Display Scene";
// GLOBAL: LEGOBATMAN 0x029f44b4
u32 g_unk029f44b4;
struct Unk71fe90Obj;
// GLOBAL: LEGOBATMAN 0x029f44b8
Unk71fe90Obj **g_unk029f44b8;
// GLOBAL: LEGOBATMAN 0x029f44bc
u8 *g_unk029f44bc;
// GLOBAL: LEGOBATMAN 0x029f44c0
int g_unk029f44c0;
// GLOBAL: LEGOBATMAN 0x029f44c4
u32 g_unk029f44c4;
// GLOBAL: LEGOBATMAN 0x029f44c8
u32 g_unk029f44c8;
// GLOBAL: LEGOBATMAN 0x029f44cc
u8 *g_unk029f44cc;
// GLOBAL: LEGOBATMAN 0x029f44d0
Unk_029f44d0_s g_unk029f44d0;
// from saga-pc nu2api/nu3d_includes.cpp (NuDisplayListCreateDynMtlList)
// FUNCTION: LEGOBATMAN 0x00732a40
void FUN_00732a40(int buffer_ptr, int end) {
  u32 *buffer = (u32 *)buffer_ptr;
  i32 i;
  NuDisplayListCreate((NUDISPLAY_LIST_VIEW *)g_unk029f441c.f_0, buffer, end,
                      g_unk009a7264 * 128, 128, 0, 0, 128, 0, 0);
  i32 geometry = g_unk009a7268;
  i32 block = g_unk009a7264;
  g_unk029f441c.f_60 = 0;
  *(char **)g_unk029f441c.f_0 = g_unk009a7830;
  for (i = 0; i < 128; i += 4) {
    g_unk029f441c.f_54[i]->mtl_item = g_unk029f441c.f_8 + i * block;
    g_unk029f441c.f_54[i]->dynamic_geometry = g_unk029f441c.f_8 + i * block + geometry;
    g_unk029f441c.f_54[i]->scene = g_unk029f441c.f_0;
    g_unk029f441c.f_54[i]->material_id = i;
    g_unk029f441c.f_54[i + 1]->mtl_item = g_unk029f441c.f_8 + (i + 1) * block;
    g_unk029f441c.f_54[i + 1]->dynamic_geometry =
        g_unk029f441c.f_8 + (i + 1) * block + geometry;
    g_unk029f441c.f_54[i + 1]->scene = g_unk029f441c.f_0;
    g_unk029f441c.f_54[i + 1]->material_id = i + 1;
    g_unk029f441c.f_54[i + 2]->mtl_item = g_unk029f441c.f_8 + (i + 2) * block;
    g_unk029f441c.f_54[i + 2]->dynamic_geometry =
        g_unk029f441c.f_8 + (i + 2) * block + geometry;
    g_unk029f441c.f_54[i + 2]->scene = g_unk029f441c.f_0;
    g_unk029f441c.f_54[i + 2]->material_id = i + 2;
    g_unk029f441c.f_54[i + 3]->mtl_item = g_unk029f441c.f_8 + (i + 3) * block;
    g_unk029f441c.f_54[i + 3]->dynamic_geometry =
        g_unk029f441c.f_8 + (i + 3) * block + geometry;
    g_unk029f441c.f_54[i + 3]->scene = g_unk029f441c.f_0;
    g_unk029f441c.f_54[i + 3]->material_id = i + 3;
  }
  *buffer = (*buffer + 15) & ~15u;
  g_unk029f44ac = 0;
  g_unk029f44b0 = (NUMTL **)*buffer;
  *buffer += 0x200;
  g_unk029f44b4 = 0;
  (*(u32 *)&g_unk029f44b8) = *buffer;
  *buffer += 0x200;
  g_unk029f44bc = (u8 *)*buffer;
  *buffer += 0x80;
  g_unk029f44cc = (u8 *)*buffer;
  *buffer += 0x80;
  memset(g_unk029f44bc, 0, 0x80);
  memset(g_unk029f44cc, 0, 0x80);
  g_unk029f44c4 = (*buffer + 15) & ~15u;
  *buffer = ((*buffer + 15) & ~15u) + 0x4000;
  g_unk029f44c8 = *buffer;
  DynItem732a40 *first = g_unk029f44d0.f_10;
  first->type = 0x8d;
  first->next = 0;
  first->id = 1;
  g_unk029f44d0.f_14 = g_unk029f44d0.f_10;
  g_unk029f44d0.f_8 = (Unk6eaf10 *)((*buffer + 3) & ~3u);
  *buffer = ((*buffer + 3) & ~3u) + 0x24;
  NuDisplayListResetStateCache(g_unk029f44d0.f_8);
  (*(u32 *)&g_unk029f441c.f_74) |= 0x10;
  g_unk029f44d0.f_14 = g_unk029f44d0.f_10;
}

struct Mtl732d50 {
  u8 pad0[0x10];
  u8 type; // 0x10
  u8 pad11[0x2f - 0x10];
};
struct Obj732d50 {
  u32 pad0;
  i32 id;              // 0x04
  Unk6eaf10 *o;        // 0x08
  char *mtl;           // 0x0c
  DynItem732a40 *head; // 0x10
  DynItem732a40 *tail; // 0x14
};
struct Scene732d50 {
  u8 pad0[0x54];
  Obj732d50 **objs;     // 0x54
  u8 *material_used[2]; // 0x58
  u8 pad60[0x74 - 0x60];
  u32 flags; // 0x74
};
struct Node732d50 {
  u32 a; // 0x00
  u32 pad4;
  Node732d50 *next; // 0x08
  u32 padc[2];
  u32 flags; // 0x14
  u32 pad18;
  Scene732d50 *scene; // 0x1c
  u16 count;          // 0x20
  u16 first;          // 0x22
};
struct DynScene732d50 {
  u32 a;                // 0x00
  DynItem732a40 *items; // 0x04
  u32 pad8[3];
  u32 flags; // 0x14
  u32 pad18;
  Scene732d50 *scene; // 0x1c
  u16 count;          // 0x20
  u16 first;          // 0x22
};
struct SceneList732d50 {
  i32 count;
  void **entries;
  u32 pad8;
  u32 padc;
  DynItem732a40 item; // 0x10
};

union variptr_u;
extern variptr_u *NuDisplayListStreamCursor;
extern volatile i32 g_unk00adf6fc;
// GLOBAL: LEGOBATMAN 0x029f4528
i32 g_unk029f4528;
struct nudisplaysortnode_s;
// GLOBAL: LEGOBATMAN 0x029f452c
nudisplaysortnode_s *g_unk029f452c;
// GLOBAL: LEGOBATMAN 0x029f4530
i32 g_unk029f4530;
void *g_unk029f4534[24];

// from saga-pc nu2api/nu3d_includes.cpp (NuDisplayListAddRenderScene)
// FUNCTION: LEGOBATMAN 0x00732d50
i32 NuDisplayListAddRenderScene(void) {
  i32 n = 0;
  void **list = NULL;
  *(u32 *)(*(u32 ***)&NuDisplayListStreamCursor) =
      (*(u32 *)((u32 **)NuDisplayListStreamCursor) + 15) & ~15u;
  u32 *cursor = (u32 *)((u32 **)NuDisplayListStreamCursor);
  if (g_unk00adf6fc == 0) {
    list = (void **)*cursor;
    *cursor += g_unk029f4528 * 4 + 4;
    for (Node732d50 *node = (Node732d50 *)((i32)g_unk029f452c); node != NULL;
         node = node->next) {
      if (node->scene != NULL && (node->scene->flags & 0x10) != 0) {
        if ((node->scene->flags & 2) != 0) {
          DynScene732d50 *out = (DynScene732d50 *)((*cursor + 3) & ~3u);
          *cursor = ((*cursor + 3) & ~3u) + 0x24;
          out->a = node->a;
          out->items = (DynItem732a40 *)*cursor;
          out->scene = node->scene;
          out->count = node->count;
          out->first = node->first;
          i32 v = 0;
          for (i32 k = 0; k < node->count; ++k) {
            Obj732d50 *obj = node->scene->objs[node->first + k];
            if (obj->tail != obj->head) {
              char *mtl = obj->mtl;
              if (*(u8 *)(mtl + 0x10) == 0x80) {
                out->items[v] = *(DynItem732a40 *)(mtl + 0x10);
              } else {
                out->items[v] = *(DynItem732a40 *)(mtl + 0x30);
              }
              ++v;
              out->items[v] = *obj->head;
              ++v;
              obj->tail->next = (u8 *)&out->items[v];
              obj->tail = obj->head;
              NuDisplayListResetStateCache(obj->o);
            }
          }
          out->items[v].id = 4;
          out->items[v].next = NULL;
          out->items[v].type = 0x84;
          ++v;
          *cursor += v * 16;
          list[n] = out;
          ++n;
          out->flags |= 2;
        }
      } else if ((node->flags & 2) == 0 &&
                 (node->scene == NULL || (node->scene->flags & 6) != 0)) {
        i32 visible = 0;
        for (i32 k = 0; k < node->count; ++k) {
          Obj732d50 *obj = node->scene->objs[node->first + k];
          u8 *used = node->scene->material_used[(node->scene->flags >> 15) & 1];
          if (((1 << (obj->id % 8)) & used[obj->id / 8]) != 0) {
            ++visible;
          }
        }
        if (visible > 0) {
          list[n] = node;
          ++n;
          node->flags |= 2;
        }
      }
    }
  }
  if (n == 0 && g_unk029f44d0.f_14 == g_unk029f44d0.f_10) {
    return -1;
  }
  g_unk029f4534[g_unk029f4530] = (void *)((*cursor + 3) & ~3u);
  *cursor = ((*cursor + 3) & ~3u) + 0x20;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->count = n;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->entries = list;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->pad8 = 0;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->padc = 0;
  DynItem732a40 *end = g_unk029f44d0.f_14;
  if (end != g_unk029f44d0.f_10) {
    end->type = 0x84;
    end->next = NULL;
    end->id = 4;
    ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->item = *g_unk029f44d0.f_10;
    NuDisplayListResetStateCache(g_unk029f44d0.f_8);
    g_unk029f44d0.f_14 = g_unk029f44d0.f_10;
  } else {
    DynItem732a40 *item =
        &((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->item;
    item->type = 0x84;
    item->next = NULL;
    item->id = 4;
  }
  g_unk029f4530++;
  return g_unk029f4530 - 1;
}

extern void *DAT_0089766c;

struct DrawBucket007330f0 {
  i32 n0;
  void **l0;
  i32 n1;
  void **l1;
};
DrawBucket007330f0 *g_unk029f4594[24];
void NuDisplayListDrawItems(void *items);

// FUNCTION: LEGOBATMAN 0x007330f0
void DrawBucketFlush_007330f0(i32 idx, u8 flag) {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  DrawBucket007330f0 **slot = &g_unk029f4594[idx];
  i32 n;
  void **list;
  if (flag) {
    n = (*&g_unk029f4594[idx])->n1;
    list = (*&g_unk029f4594[idx])->l1;
  } else {
    n = (*&g_unk029f4594[idx])->n0;
    list = (*&g_unk029f4594[idx])->l0;
  }
  i32 i = 0;
  if (n != 0) {
    do {
      NuDisplayListDrawItems(((void **)list[i])[1]);
      i++;
    } while (i != n);
  }
  if (!flag) {
    NuDisplayListDrawItems((char *)*&g_unk029f4594[idx] + 0x10);
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct Pool00734d00 {
  char items[0x2d00];
  char bits[0x20];
  i32 next;
  void *Alloc();
};

struct Unk734c60Entry {
  i32 a, b, count;
};

struct Unk734c60Holder {
  i32 idx;
  Unk734c60Entry *entries;
  void Set(const char *name, void *value, NuDataPortManager *table);
  void Set2(const char *name, void *value, NuDataPortManager *table);
  void Release();
  void Release2();
};

struct Unk007213d0Entry {
  char pad0[8];
  u32 *idx;
};

struct Unk007213d0 {
  char pad0[8];
  char *verts;
  i32 padc;
  i32 count;
  Unk007213d0Entry *entries;
  u16 *counts;
  char pad1c[0x14];
  u8 *tab[2];
  char pad38[0x30];
  f32 *vals;
  char pad6c[8];
  u32 flags;
};

struct Unk722300Tex {
  char pad0[0xf8];
  u8 f8;
  u8 f9;
  u8 fa;
};
struct Unk722300Flag {
  char pad0[1];
  u8 vis;
};
struct Unk722300Item {
  char pad0[4];
  i32 idx;
  char pad8[4];
  Unk722300Flag *flag;
};
struct Unk722300 {
  char pad0[0x4c];
  i32 count;
  Unk722300Tex **table;
  Unk722300Item **items;
  u8 *buf[2];
  char pad60[0x74 - 0x60];
  u32 flags;
};

extern i32 g_unk029f557c;
extern i32 PCDeviceHardwareVertexProcessingPC;

// Stand-in for 0x007213d0 (lives in nulgt_unk.cpp): gives FUN_00733f50 its
// register convention.
static void FUN_007213d0(Unk007213d0 *self) {
  if (self->vals == NULL) {
    return;
  }
  u8 *p = self->tab[(self->flags >> 15) & 1];
  u16 *cnt = self->counts;
  i32 groups = (self->count + 15) / 16;
  i32 i = 0;
  for (i32 g = 0; g < groups; g++, p += 4) {
    if (*(i32 *)p == 0) {
      i += 16;
      continue;
    }
    for (i32 k = 0; k < 4; k++) {
      u8 b = p[k];
      for (i32 sh = 0; sh < 8; sh += 2) {
        f32 v = self->vals[i];
        if ((b >> sh) & 3) {
          for (i32 s = 0; s < cnt[i]; s++) {
            char *q = self->verts + self->entries[i].idx[s] * 16;
            NuSetInnerClamped((Unk006f1c80Obj *)(q - 0x10), (i32)q, v);
          }
        }
        i++;
        if (i >= self->count) {
          return;
        }
      }
    }
  }
}

// Stand-in for 0x00721520 (lives in nulgt_unk.cpp): gives FUN_00733f50 its
// register convention.
static void FUN_00721520(Unk007213d0 *self) {
  Unk007213d0 *s = self;
  NuStreamProcessManager::WaitForJobs(g_unk029f557c);
  u16 *cnt = s->counts;
  u8 *prev = s->tab[(~(s->flags >> 15)) & 1];
  u8 *p = s->tab[(s->flags >> 15) & 1];
  i32 groups = (s->count + 15) / 16;
  i32 i = 0;
  for (i32 g = 0; g < groups; g++, p += 4, prev += 4) {
    if (*(i32 *)p == *(i32 *)prev) {
      i += 16;
      continue;
    }
    for (i32 k = 0; k < 4; k++) {
      u32 b = p[k];
      for (i32 sh = 0; sh < 8; sh += 2) {
        u32 m = (b >> sh) & 3;
        switch (m) {
        case 0:
          for (i32 n = 0; n < cnt[i]; n++) {
            char *q = s->verts + s->entries[i].idx[n] * 16;
            q[1] = 0;
            q[-0xf] = 0;
          }
          break;
        case 1:
          for (i32 n = 0; n < cnt[i]; n++) {
            char *q = s->verts + s->entries[i].idx[n] * 16;
            q[1] = 3;
            q[-0xf] = 3;
          }
          break;
        default:
          for (i32 n = 0; n < cnt[i]; n++) {
            char *q = s->verts + s->entries[i].idx[n] * 16;
            q[1] = 3;
            q[-0xf] = 3;
          }
          break;
        }
        i++;
        if (i >= s->count) {
          return;
        }
      }
    }
  }
}

// Stand-in for 0x00722300 (lives in nulgt_unk.cpp): gives FUN_00733f50 its
// register convention.
static void FUN_00722300(Unk722300 *s) {
  i32 e = 0;
  if (s == 0 || s->table == 0 || *(i32 *)s->table == 0) {
    return;
  }
  u8 *cur = s->buf[(s->flags >> 15) & 1];
  u8 *prev = s->buf[(~(s->flags >> 15)) & 1];
  i32 n = (u32)(s->count + 7) >> 3;
  for (i32 k = 0; k < n; k++, cur++, prev++) {
    u32 c = *cur;
    if (c == *prev) {
      e += 8;
      continue;
    }
    for (i32 b = 0; b < 8; b++) {
      Unk722300Item *it = s->items[e];
      Unk722300Tex *t = s->table[it->idx];
      u32 set = (c >> b) & 1;
      u32 ok;
      if (t == 0) {
        ok = set;
      } else if (set == 0) {
        ok = 0;
      } else if (PCDeviceHardwareVertexProcessingPC != 1) {
        ok = t->f8 != 0xff;
      } else {
        ok = t->f8 != 0xff && (u32)(t->fa + t->f9 + t->f8) != 0;
      }
      it->flag->vis = ok ? 0 : 1;
      e++;
      if (e >= s->count) {
        return;
      }
    }
  }
}

void FUN_007200b0(void);
void Unk_006f1af0(void);
void FUN_00722430(void);
extern volatile i32 g_unk00adf6fc;
// GLOBAL: LEGOBATMAN 0x029f4534
extern void *g_unk029f4534[24];

struct numtl_s;
void NuMemSet128(void *dst, u8 value, i32 count);
void NuDisplaySceneAddPS(struct NuDisplayScene *scene);
i32 Unk006f1b70(struct Unk006f1b70Obj *a, struct Unk006f1b70Obj *b, u32 *cursor,
                u32 limit);
// GLOBAL: LEGOBATMAN 0x029f45f8
u8 *g_unk029f45f8;

// The display scene and its parts (saga NUDISPLAY_LIST).
struct Item733170 { // size 0x10
  u8 type;          // 0x00
  u8 id;            // 0x01
  u8 pad2[2];
  void *next; // 0x04
  u32 pad8[2];
};
struct Scene733170;
struct State733170 {
  u8 pad0[0x24];
};
struct List733170 {     // size 0x44
  Scene733170 *scene;   // 0x00
  i32 material_id;      // 0x04
  State733170 *state;   // 0x08
  Item733170 *mtl_item; // 0x0c
  Item733170 *first;    // 0x10
  Item733170 *mtl_last; // 0x14
  Item733170 *dynamic;  // 0x18
  u32 pad1c[3];
  Item733170 *scene_first[2]; // 0x28
  Item733170 *scene_next;     // 0x30
  i32 scene_buffer;           // 0x34
  i32 scene_item_count;       // 0x38
  u32 pad3c[2];
};
struct Mtl733170 { // size 0x2c4
  u8 pad0[0x3c];
  List733170 *display_list; // 0x3c
  u8 pad40[0x2c0 - 0x40];
  u16 version; // 0x2c0
  u16 pad2c2;
};
struct SortPri733170 { // size 0x24
  i32 sort_pri;        // 0x00
  Item733170 *items;   // 0x04
  SortPri733170 *next; // 0x08
  u32 padc;
  SortPri733170 *self; // 0x10
  u32 pad14[2];
  Scene733170 *scene; // 0x1c
  u32 pad20;
};
struct Anim733170 { // size 0x10
  Scene733170 *scene;
  u32 pad4[2];
  i32 next;
};
struct Unk78_733170 {
  u8 pad0[0x12c];
  u32 addr12c;
};
struct Scene733170 { // size 0x90
  u32 pad0;
  i32 item_count;    // 0x04
  Item733170 *items; // 0x08
  u32 padc;
  i32 clip_count; // 0x10
  u32 pad14[7];
  void *clip_used[2]; // 0x30
  u32 pad38[5];
  u32 material_count;          // 0x4c
  Mtl733170 **materials;       // 0x50
  List733170 **material_lists; // 0x54
  void *material_used[2];      // 0x58
  i32 sort_count;              // 0x60
  SortPri733170 *sort_pris;    // 0x64
  u32 pad68[3];                // 0x68
  u32 render_flags;            // 0x74
  Unk78_733170 *p78;           // 0x78
  u32 pad7c;                   // 0x7c
  void *local_state;           // 0x80
  u32 pad84[2];                // 0x84
  Anim733170 *material_anims;  // 0x8c
};

// The scene registry: the count at 0x029f4018, the scenes right after it.
struct SceneList733170 {
  i32 count;
  Scene733170 *scenes[1];
};

static inline u32 AlignUp(u32 value, u32 align) {
  return (value + (align - 1)) & ~(align - 1);
}

// Stand-in for 0x0071f990 (lives in ../nulgt_unk.cpp): gives
// NuDisplaySceneClone its register convention (scene in esi).
static void ResetSceneBeforeFramePC(Scene733170 *scene, i32 force) {
  i32 blocks;
  u32 i;
  if (force == 0 && (scene->render_flags & 6) == 0) {
    return;
  }
  if (scene->material_count != 0) {
    NuMemSet128(scene->material_used[(scene->render_flags >> 15) & 1], 0,
                (static_cast<i32>((scene->material_count + 7) >> 3) >> 4) + 1);
  }
  if (scene->clip_count != 0) {
    blocks = (((static_cast<i32>(scene->clip_count) + 7) / 8) * 2) / 16 + 1;
    NuMemSet128(scene->clip_used[(scene->render_flags >> 15) & 1], 0, blocks);
    if (force != 0) {
      NuMemSet128(scene->clip_used[((scene->render_flags >> 15) ^ 1) & 1], 255,
                  blocks);
    }
  }
  for (i = 0; i < scene->material_count; ++i) {
    List733170 *list = scene->material_lists[i];
    list->mtl_last = list->first;
    if (force != 0) {
      list->scene_buffer = 0;
    } else {
      list->scene_buffer = list->scene_buffer == 0;
    }
    list->scene_next = list->scene_first[list->scene_buffer];
    NuDisplayListResetStateCache((Unk6eaf10 *)list->state);
  }
  scene->render_flags &= ~14u;
}

// The inlined copy of DisplayInsertSortPC (0x0071fce0).
static __forceinline void InsertSort733170(SortPri733170 *node) {
  SortPri733170 *prev = NULL;
  SortPri733170 *cur = (SortPri733170 *)((i32)g_unk029f452c);

  if (((i32)g_unk029f452c) == 0) {
    (*(i32 *)&g_unk029f452c) = (int)node;
    node->next = NULL;
  } else {
    while (cur != NULL && cur->sort_pri < node->sort_pri) {
      prev = cur;
      cur = cur->next;
    }
    if (prev == NULL) {
      node->next = (SortPri733170 *)((i32)g_unk029f452c);
      (*(i32 *)&g_unk029f452c) = (int)node;
    } else {
      node->next = cur;
      prev->next = node;
    }
  }
  g_unk029f4528++;
}

// from saga-pc nu2api/nu3d_includes.cpp (NuDisplaySceneClone)
// FUNCTION: LEGOBATMAN 0x00733170
Scene733170 *NuDisplaySceneClone(Scene733170 *source, VARIPTR *buffer,
                                 VARIPTR buffer_end) {
  u32 original;
  Scene733170 *scene;
  List733170 *first_list;
  State733170 *states;
  Item733170 *heads;
  Mtl733170 *materials;
  i32 i;
  i32 j;
  i32 clip_bytes;
  i32 material_bytes;

  NuThreadCriticalSectionBegin(g_unk029f45f4);
  original = buffer->addr;
  scene = (Scene733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += sizeof(*scene);
  if (buffer->addr > buffer_end.addr) {
    buffer->addr = original;
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return NULL;
  }
  *scene = *source;
  scene->items = (Item733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->item_count * sizeof(Item733170);
  clip_bytes = (((source->clip_count + 7) / 8) * 2 / 16 + 1) * 16;
  scene->clip_used[0] = (void *)AlignUp(buffer->addr, 16);
  buffer->addr = AlignUp(buffer->addr, 16);
  buffer->addr += clip_bytes;
  scene->clip_used[1] = (void *)AlignUp(buffer->addr, 16);
  buffer->addr = AlignUp(buffer->addr, 16);
  buffer->addr += clip_bytes;
  material_bytes = (((i32)((source->material_count + 7) >> 3) >> 4) + 1) * 16;
  scene->material_used[0] = (void *)AlignUp(buffer->addr, 16);
  buffer->addr = AlignUp(buffer->addr, 16);
  buffer->addr += material_bytes;
  scene->material_used[1] = (void *)AlignUp(buffer->addr, 16);
  buffer->addr = AlignUp(buffer->addr, 16);
  buffer->addr += material_bytes;
  first_list = (List733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*first_list);
  scene->material_lists = (List733170 **)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*scene->material_lists);
  states = (State733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*states);
  heads = (Item733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*heads);
  materials = (Mtl733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*materials);
  scene->materials = (Mtl733170 **)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*scene->materials);
  if (source->material_anims != NULL) {
    scene->material_anims = (Anim733170 *)AlignUp(buffer->addr, 4);
  }
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += sizeof(Anim733170);
  scene->local_state = (void *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += 0x29c;
  if (buffer->addr > buffer_end.addr) {
    buffer->addr = original;
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return NULL;
  }
  memcpy(scene->items, source->items, source->item_count * sizeof(Item733170));
  scene->sort_pris = (SortPri733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->sort_count * sizeof(SortPri733170);
  memset(scene->clip_used[0], 0, clip_bytes);
  memset(scene->clip_used[1], 0, clip_bytes);
  memset(scene->material_used[0], 0, material_bytes);
  memset(scene->material_used[1], 0, material_bytes);
  memset(states, 0, source->material_count * sizeof(*states));
  memset(heads, 0, source->material_count * sizeof(*heads));
  for (i = 0; i < (i32)source->material_count; ++i) {
    scene->material_lists[i] = &first_list[i];
    *scene->material_lists[i] = *source->material_lists[i];
    scene->material_lists[i]->scene = scene;
    scene->material_lists[i]->state = &states[i];
    scene->material_lists[i]->mtl_item =
        scene->items + (source->material_lists[i]->mtl_item - source->items);
    scene->material_lists[i]->dynamic =
        scene->items + (source->material_lists[i]->dynamic - source->items);
    scene->material_lists[i]->first = &heads[i];
    scene->material_lists[i]->mtl_last = scene->material_lists[i]->first;
    scene->material_lists[i]->scene_first[0] =
        (Item733170 *)AlignUp(buffer->addr, 16);
    buffer->addr = AlignUp(buffer->addr, 16);
    buffer->addr +=
        source->material_lists[i]->scene_item_count * sizeof(Item733170);
    scene->material_lists[i]->scene_first[1] =
        (Item733170 *)AlignUp(buffer->addr, 16);
    buffer->addr = AlignUp(buffer->addr, 16);
    buffer->addr +=
        source->material_lists[i]->scene_item_count * sizeof(Item733170);
    {
      Item733170 *head = scene->material_lists[i]->first;
      head->type = 0x8d;
      head->next = NULL;
      head->id = 1;
    }
  }
  for (i = 0; i < (i32)source->material_count; ++i) {
    scene->materials[i] = &materials[i];
    *scene->materials[i] = *source->materials[i];
    scene->materials[i]->display_list =
        &first_list[source->materials[i]->display_list -
                    source->material_lists[0]];
    {
      Mtl733170 *material = scene->materials[i];
      NuMtlUpdatePS((numtl_s *)material);
      ++material->version;
    }
  }
  memcpy(scene->sort_pris, source->sort_pris,
         source->sort_count * sizeof(SortPri733170));
  for (i = 0; i < source->sort_count; ++i) {
    scene->sort_pris[i].items =
        scene->items + (source->sort_pris[i].items - source->items);
    scene->sort_pris[i].scene = scene;
    scene->sort_pris[i].self = &scene->sort_pris[i];
  }
  for (i = 0; i < source->item_count; ++i) {
    switch (scene->items[i].type) {
    case 0x80: {
      void *next = source->items[i].next;
      for (j = 0; j < (i32)source->material_count; ++j) {
        if (next == source->materials[j]) {
          scene->items[i].next = scene->materials[j];
          break;
        }
      }
      break;
    }
    case 0x85:
      scene->items[i].next =
          scene->items + ((Item733170 *)source->items[i].next - source->items);
      break;
    }
  }
  if (scene->material_anims != NULL) {
    *scene->material_anims = *source->material_anims;
    scene->material_anims->scene = scene;
    scene->material_anims->next = ((i32)g_unk029f45f8);
    (*(i32 *)&g_unk029f45f8) = (int)scene->material_anims;
  }
  memset(scene->local_state, 0, 0x29c);
  if (!Unk006f1b70((Unk006f1b70Obj *)source, (Unk006f1b70Obj *)scene,
                   &buffer->addr, buffer_end.addr)) {
    goto fail;
  }
  {
    SceneList733170 *list = (SceneList733170 *)&g_unk029f4018.PCDisplaySceneList;
    list->scenes[list->count] = scene;
    list->count++;
  }
  ResetSceneBeforeFramePC(scene, 1);
  for (i = 0; i < scene->sort_count; ++i) {
    scene->sort_pris[i].sort_pri &= 0x1ffff;
    if (numtl_renderplane != 0) {
      scene->sort_pris[i].sort_pri += numtl_renderplane << 17;
    }
    InsertSort733170(&scene->sort_pris[i]);
  }
  scene->render_flags = (scene->render_flags & ~0x10u) | 0x2000;
  {
    i32 bytes = (source->clip_count + 7) / 8;
    source->p78->addr12c = AlignUp(buffer->addr, 128);
    buffer->addr = AlignUp(buffer->addr, 128);
    buffer->addr += bytes;
  }
  NuDisplaySceneAddPS((NuDisplayScene *)scene);
  NuThreadCriticalSectionEnd(g_unk029f45f4);
  if (buffer->addr > buffer_end.addr) {
    buffer->addr = original;
    return NULL;
  }
  return scene;

fail:
  buffer->addr = original;
  NuThreadCriticalSectionEnd(g_unk029f45f4);
  return NULL;
}

// Display scene as the clip walkers see it (saga NUDISPLAY_LIST).
struct ClipObjects7338b0 {
  i32 material_count;
  i32 *material_ids;
  i32 pad8;
};
struct ClipScene7338b0 {
  u32 pad0[3];
  f32 *fade_ranges;                // 0x0c
  i32 clip_count;                  // 0x10
  ClipObjects7338b0 *clip_objects; // 0x14
  u32 pad18[4];
  f32 *fade_levels;     // 0x28
  f32 *far_clip_ranges; // 0x2c
  u8 *clip_used[2];     // 0x30
  u32 pad38[3];
  NUVEC4 *clip_bounds;  // 0x44
  i8 *visibility_flags; // 0x48
  u32 pad4c[3];
  u8 *material_used[2]; // 0x58
  u32 pad60[2];
  f32 *alpha_values; // 0x68
  u32 pad6c[2];
  u32 render_flags; // 0x74
  struct {
    u8 pad[0x12c];
    u8 *bits12c;
  } *p78; // 0x78
};
struct ClipVisibility7338b0 {
  u32 pad0[6];
  void *portal_marker; // 0x18
  u8 *portal_bits;     // 0x1c
  u32 pad20;
  u8 *instance_tree_bits; // 0x24
};

union variptr_u;
extern variptr_u *NuDisplayListStreamCursor;
extern NUVEC g_unk029f3d50;
extern f32 g_nuWindCamY;
extern f32 g_nuWindCamZ;
f32 DisplaySceneDistanceFadePC(f32 distance, f32 start, f32 end);
struct Unk0072bd40Obj;
void FUN_0072bd40(Unk0072bd40Obj *obj);

static __forceinline void SetBit7338b0(u8 *bits, u32 n) {
  u32 byte = n >> 3;
  u8 *p = bits + byte;
  *p |= (u8)(1 << (n - byte * 8));
}

static __forceinline void VecSub7338b0(NUVEC4 &out, const NUVEC4 &a,
                                       const NUVEC4 &b) {
  out.x = a.x - b.x;
  out.y = a.y - b.y;
  out.z = a.z - b.z;
}
static __forceinline f32 LenSq7338b0(const NUVEC4 &v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}

// Stand-in register convention: `scene` in esi.
// from saga-pc nu2api/nu3d_includes.cpp (DisplayClipFallbackPC)
// FUNCTION: LEGOBATMAN 0x007338b0
static void FUN_007338b0(ClipScene7338b0 *scene,
                         ClipVisibility7338b0 *visibility) {
  i32 instance_index = 0;
  i32 fade_mask = 0;
  i32 clip_index;
  scene->alpha_values = NULL;
  if (scene->fade_ranges != NULL) {
    *(u32 *)(*(u32 ***)&NuDisplayListStreamCursor) =
        (*(u32 *)((u32 **)NuDisplayListStreamCursor) + 15) & ~15u;
    f32 **cursor = (f32 **)((u32 **)NuDisplayListStreamCursor);
    scene->alpha_values = (f32 *)(((u32)*cursor + 3) & ~3u);
    *cursor = (f32 *)(((u32)*cursor + 3) & ~3u);
    *cursor += scene->clip_count;
    fade_mask = 0x40;
  }
  memset(scene->p78->bits12c, 0, (scene->clip_count + 7) / 8);
  for (clip_index = 0; clip_index < scene->clip_count;
       ++instance_index, ++clip_index) {
    i32 visible = 1;
    i32 flags;
    if (visibility != NULL && visibility->instance_tree_bits != NULL) {
      visible = (visibility->instance_tree_bits[instance_index >> 3] >>
                 (instance_index % 8)) &
                1;
    }
    flags = scene->visibility_flags[instance_index];
    if (visibility->portal_marker != NULL && PCPortalsEnabled != 0) {
      if ((flags & 8) != 0) {
        visible = 1;
      } else {
        visible = (visibility->portal_bits[instance_index >> 3] >>
                   (instance_index & 7)) &
                  1;
      }
    }
    if (visible == 1 && (flags & 1) != 0) {
      __declspec(align(16)) NUVEC4 delta;
      VecSub7338b0(delta, *(NUVEC4 *)&g_unk029f3d50,
                   scene->clip_bounds[instance_index * 2]);
      f32 distance = LenSq7338b0(delta);
      if (scene->fade_levels[clip_index] != 0.0f) {
        while (distance < scene->fade_levels[clip_index]) {
          ++clip_index;
        }
      }
      SetBit7338b0(scene->p78->bits12c, clip_index);
      f32 far_clip = scene->far_clip_ranges[clip_index];
      if ((flags & fade_mask) != 0 &&
          scene->fade_ranges[instance_index * 2 + 1] >
              scene->fade_ranges[instance_index * 2]) {
        far_clip = scene->fade_ranges[instance_index * 2 + 1];
      }
      i32 result = NuCameraClipTestExtentsAxisAligned(
          (nuvec_s *)&scene->clip_bounds[instance_index * 2],
          (nuvec_s *)&scene->clip_bounds[instance_index * 2 + 1], far_clip);
      if (result != 0) {
        if (scene->alpha_values != NULL) {
          scene->alpha_values[clip_index] = 1.0f;
          if ((flags & fade_mask) != 0) {
            scene->alpha_values[clip_index] = DisplaySceneDistanceFadePC(
                distance, scene->fade_ranges[instance_index * 2],
                scene->fade_ranges[instance_index * 2 + 1]);
          }
        }
        for (i32 material = 0;
             material < scene->clip_objects[clip_index].material_count;
             ++material) {
          u32 index =
              (u32)scene->clip_objects[clip_index].material_ids[material];
          scene->material_used[(scene->render_flags >> 15) & 1][index >> 3] |=
              (u8)(1u << (index & 7));
        }
        scene->clip_used[(scene->render_flags >> 15) & 1][clip_index >> 2] |=
            (u8)(result << ((clip_index & 3) * 2));
      }
    } else {
      SetBit7338b0(scene->p78->bits12c, clip_index);
    }
    while (scene->fade_levels[clip_index] != 0.0f) {
      ++clip_index;
    }
  }
  FUN_0072bd40((Unk0072bd40Obj *)scene);
}

// Stand-in for 0x007055c0 (lives in unk_007040c0.cpp): a reduced body, shows
// FUN_00733bf0 that the call writes no global, so the set stays in ebx.
namespace {
class Frustum00733bf0 {
public:
  f32 planes[24];
  __declspec(noinline) bool TestBox(const NUVEC *minimum, const NUVEC *maximum,
                                    i32 group_index) {
    const f32 *p = &planes[group_index * 4];
    return p[0] * minimum->x + p[1] * minimum->y + p[2] * maximum->z + p[3] >
           0.0f;
  }
};
} // namespace
struct DynLight738df0;
// GLOBAL: LEGOBATMAN 0x029e6380
Unk_029e6380_s g_unk029e6380;

static __forceinline bool TestBounds00733bf0(Frustum00733bf0 *set,
                                             const NUVEC4 *bounds,
                                             const NUVEC4 *half, i32 group) {
  __declspec(align(16)) NUVEC extent;
  extent.x = half->x;
  extent.y = half->y;
  extent.z = half->z;
  __declspec(align(16)) NUVEC4 centre;
  centre.x = bounds[0].x;
  centre.y = bounds[0].y;
  centre.z = bounds[0].z;
  __declspec(align(16)) NUVEC maximum;
  __declspec(align(16)) NUVEC minimum;
  minimum.x = centre.x - extent.x;
  minimum.y = centre.y - extent.y;
  minimum.z = centre.z - extent.z;
  maximum.x = centre.x + extent.x;
  maximum.y = centre.y + extent.y;
  maximum.z = centre.z + extent.z;
  return set->TestBox(&minimum, &maximum, group);
}

// Stand-in register convention: `scene` in esi.
// from saga-pc nu2api/nu3d_includes.cpp (DisplayClipMaterialsPC)
// FUNCTION: LEGOBATMAN 0x00733bf0
static void FUN_00733bf0(ClipScene7338b0 *scene) {
  i32 clip_index = 0;
  i32 group_index = 0;
  while (clip_index < scene->clip_count) {
    f32 *range = &scene->fade_levels[clip_index];
    if (*range != 0.0f) {
      if ((scene->visibility_flags[group_index] & 0x20) != 0) {
        __declspec(align(16)) NUVEC4 delta;
        delta.x = g_unk029f3d50.x - scene->clip_bounds[group_index * 2].x;
        delta.y = g_nuWindCamY - scene->clip_bounds[group_index * 2].y;
        delta.z = g_nuWindCamZ - scene->clip_bounds[group_index * 2].z;
        f32 distance =
            (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
        while (*range > distance) {
          ++range;
          ++clip_index;
        }
        if (TestBounds00733bf0(
                (Frustum00733bf0 *)g_unk029e6380.nuspecial_shadow_manager,
                &scene->clip_bounds[group_index * 2],
                &scene->clip_bounds[group_index * 2 + 1],
                *(i32 *)((u8 *)g_unk029e6380.nuspecial_shadow_manager + 0x12e8))) {
          for (i32 material = 0;
               material < scene->clip_objects[clip_index].material_count;
               ++material) {
            u32 index =
                (u32)scene->clip_objects[clip_index].material_ids[material];
            scene->material_used[(scene->render_flags >> 15) & 1][index >> 3] |=
                (u8)(1u << (index & 7));
          }
          scene->clip_used[(scene->render_flags >> 15) & 1][clip_index >> 2] |=
              (u8)(1u << ((clip_index & 3) * 2));
        }
      }
      range = &scene->fade_levels[clip_index];
      while (*range != 0.0f) {
        ++range;
        ++clip_index;
      }
    } else if ((scene->visibility_flags[group_index] & 0x20) != 0) {
      if (TestBounds00733bf0(
              (Frustum00733bf0 *)g_unk029e6380.nuspecial_shadow_manager,
              &scene->clip_bounds[group_index * 2],
              &scene->clip_bounds[group_index * 2 + 1],
              *(i32 *)((u8 *)g_unk029e6380.nuspecial_shadow_manager + 0x12e8))) {
        for (i32 material = 0;
             material < scene->clip_objects[clip_index].material_count;
             ++material) {
          u32 index =
              (u32)scene->clip_objects[clip_index].material_ids[material];
          scene->material_used[(scene->render_flags >> 15) & 1][index >> 3] |=
              (u8)(1u << (index & 7));
        }
        scene->clip_used[(scene->render_flags >> 15) & 1][clip_index >> 2] |=
            (u8)(1u << ((clip_index & 3) * 2));
      }
    }
    ++group_index;
    ++clip_index;
  }
}

// FUNCTION: LEGOBATMAN 0x00733f50
void FUN_00733f50(void) {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  if (g_unk00adf6fc == 0) {
    FUN_007200b0();
    Unk_006f1af0();
    FUN_00722300((Unk722300 *)g_unk029f441c.f_0);
    i32 i = 0;
    if (i < g_unk029f4018.PCDisplaySceneList) {
      Unk007213d0 **slot = g_unk029f4018.f_4;
      do {
        Unk007213d0 *scene = *slot;
        if (scene->flags & 4) {
          FUN_00721520(scene);
          FUN_007213d0(scene);
        }
        if (scene->flags & 6) {
          FUN_00722300((Unk722300 *)scene);
        }
        i++;
        slot++;
      } while (i < g_unk029f4018.PCDisplaySceneList);
    }
    FUN_00722430();
  }
  for (i32 i = 0; i < 24; i++) {
    ((void **)g_unk029f4594)[i] = g_unk029f4534[i];
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct NuTex734bd0;

struct Mtl7340f0 {
  u8 pad0[0x74];
  i16 texture_id;
};

struct BloomParams7340f0 {
  u32 unk_0x00;
  f32 near_angle;           // 0x04
  f32 near_scale;           // 0x08
  f32 far_angle;            // 0x0c
  f32 far_scale;            // 0x10
  f32 intensity;            // 0x14
  i32 clear_screen;         // 0x18
  u32 unk_0x1c[3];          // 0x1c
  i32 directional;          // 0x28
  NUVEC direction;          // 0x2c
  f32 direction_near_angle; // 0x38
  f32 direction_far_scale;  // 0x3c
  f32 direction_far_angle;  // 0x40
  f32 direction_near_scale; // 0x44
  f32 direction_bias;       // 0x48
};

struct RPV_PREFIX {
  u32 words[16];
};
// GLOBAL: LEGOBATMAN 0x029f3d20
extern NUCAMERA global_camera;
// GLOBAL: LEGOBATMAN 0x029e6410
u8 g_unk029e6410[256];

void RenderPostViewportReset(void);
extern "C" void RenderPostClearScreen(void);
extern "C" u8 NuPrim2DAddCLR(i32 minimum_unused, i32 maximum_unused, f32 value);
float NuVecDot(nuvec_s *a, nuvec_s *b);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

// FUNCTION: LEGOBATMAN 0x007340f0
void FUN_007340f0(i32 rows, i32 cols, Mtl7340f0 *material,
                  i32 use_pixel_offsets, BloomParams7340f0 *parameters) {
  f32 inv_col = 1.0f / (cols - 1);
  f32 inv_row = 1.0f / (rows - 1);
  f32 x0 = (0.0f * inv_row) * 2.0f - 1.0f;
  f32 y0 = 0.0f * inv_col * 2.0f - 1.0f;
  f32 y_start = y0;
  f32 x1 = inv_row * 2.0f - 1.0f;
  f32 step_y = inv_col * 2.0f;
  f32 step_x = inv_row * 2.0f;
  f32 near_scale = parameters->near_scale * 128.0f;
  f32 far_scale = parameters->far_scale * 128.0f;
  f32 near_angle = parameters->near_angle / 180.0f;
  f32 far_angle = parameters->far_angle / 180.0f;
  f32 scale_delta = far_scale - near_scale;
  f32 angle_delta = far_angle - near_angle;
  RPV_PREFIX saved_prefix = (*(RPV_PREFIX *)&RenderPostViewportPrefix);
  __declspec(align(16)) NUCAMERA camera;
  // GLOBAL: LEGOBATMAN 0x02a11964
  static f32 pixelOffsetX = 0;
  // GLOBAL: LEGOBATMAN 0x02a11960
  static f32 pixelOffsetY = 0;
  // GLOBAL: LEGOBATMAN 0x009a7834
  static i32 first = 1;
  // GLOBAL: LEGOBATMAN 0x02a1195c
  static f32 camFov = 0;
  // GLOBAL: LEGOBATMAN 0x02a11958
  static f32 adjacent = 0;
  // GLOBAL: LEGOBATMAN 0x02a11954
  static i32 row = 0;
  // GLOBAL: LEGOBATMAN 0x02a11950
  static i32 col = 0;
  RenderPostViewportReset();

  camera = global_camera;
  if (parameters->clear_screen != 0) {
    RenderPostClearScreen();
  }
  if (parameters->directional) {
    NuVecNorm(&parameters->direction, &parameters->direction);
  }

  if (use_pixel_offsets) {
    pixelOffsetX = 0.5f / (f32)g_unk029f1884[material->texture_id - 1]->width;
    pixelOffsetY = 0.5f / (f32)g_unk029f1884[material->texture_id - 1]->height;
  }

  if (first) {
    f32 half_fov;
    camFov = camera.fov;
    half_fov = camera.fov * 0.5f;
    f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
    adjacent =
        1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
    first = 0;
  }
  if (camFov != camera.fov) {
    f32 half_fov = camera.fov * 0.5f;
    f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
    adjacent =
        1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
    camera.fov = camFov;
  }
  camera.mtx.m30 = 0.0f;
  camera.mtx.m31 = 0.0f;
  camera.mtx.m32 = 0.0f;
  camera.mtx.m33 = 1.0f;

  NuPrimCSPos++;
  FUN_006ef3d0(1);
  for (row = 0; row < rows - 1; ++row) {
    const i32 strip_row = row > 0;
    FUN_006f5b20(13, 7, (PrimMtl *)material);
    for (col = 0; col < cols; ++col, y0 += step_y) {
      NUVEC4 direction;
      f32 brightness;
      const f32 direction_y = ((1.0f + y0) - 1.0f) * -camera.aspect;
      direction.x = (1.0f + x0) - 1.0f;
      direction.y = direction_y;
      direction.z = adjacent;
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                        &camera.mtx);
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      brightness = direction.y * 0.5 + 0.5;
      if (strip_row) {
        NuPrim2DAddCLR(((u32)g_unk029e6410[col] << 24) | 0x808080);
      } else {
        if (brightness <= near_angle) {
          brightness = parameters->intensity * near_scale;
        } else if (brightness >= far_angle) {
          brightness = parameters->intensity * far_scale;
        } else {
          brightness = ((brightness - near_angle) * scale_delta / angle_delta +
                        near_scale) *
                       parameters->intensity;
        }
        if (parameters->directional) {
          f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
          f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.0054931640625;
          if (angle < parameters->direction_near_angle) {
            brightness += parameters->direction_far_scale * 128.0;
          } else if (!(angle > parameters->direction_far_angle)) {
            brightness +=
                ((1.0f -
                  (parameters->direction_bias == 1.0f
                       ? (angle - parameters->direction_near_angle) /
                             (parameters->direction_far_angle -
                              parameters->direction_near_angle)
                       : NuPow((angle - parameters->direction_near_angle) /
                                   (parameters->direction_far_angle -
                                    parameters->direction_near_angle),
                               parameters->direction_bias))) *
                     (parameters->direction_far_scale -
                      parameters->direction_near_scale) +
                 parameters->direction_near_scale) *
                128.0;
          }
        }
        NuPrim2DAddCLR(((u32)NuPrim2DAddCLR(0, 255, brightness) << 24) |
                       0x808080);
      }
      NuPrim2DAddUVInline((f32)row * inv_row + pixelOffsetX,
                          ((f32)col * inv_col + pixelOffsetY) * 0.9f);
      NuPrim2DAddXYZ(x0, y0 * -1.0f, 0.0f);

      direction.x = (1.0f + x1) - 1.0f;
      direction.y = direction_y;
      direction.z = adjacent;
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                        &camera.mtx);
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      brightness = direction.y * 0.5 + 0.5;
      if (brightness <= near_angle) {
        brightness = parameters->intensity * near_scale;
      } else if (brightness >= far_angle) {
        brightness = parameters->intensity * far_scale;
      } else {
        brightness = ((brightness - near_angle) * scale_delta / angle_delta +
                      near_scale) *
                     parameters->intensity;
      }
      if (parameters->directional) {
        f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
        f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.0054931640625;
        if (angle < parameters->direction_near_angle) {
          brightness += parameters->direction_far_scale * 128.0;
        } else if (!(angle > parameters->direction_far_angle)) {
          brightness +=
              ((1.0f - (parameters->direction_bias == 1.0f
                            ? (angle - parameters->direction_near_angle) /
                                  (parameters->direction_far_angle -
                                   parameters->direction_near_angle)
                            : NuPow((angle - parameters->direction_near_angle) /
                                        (parameters->direction_far_angle -
                                         parameters->direction_near_angle),
                                    parameters->direction_bias))) *
                   (parameters->direction_far_scale -
                    parameters->direction_near_scale) +
               parameters->direction_near_scale) *
              128.0;
        }
      }
      g_unk029e6410[col] =
          (u8)(MAX(0.0f, brightness) > 255.0f ? 255.0f : MAX(0.0f, brightness));
      NuPrim2DAddCLR(((u32)g_unk029e6410[col] << 24) | 0x808080);
      NuPrim2DAddUVInline((f32)(row + 1) * inv_row + pixelOffsetX,
                          ((f32)col * inv_col + pixelOffsetY) * 0.9f);
      NuPrim2DAddXYZ(x1, y0 * -1.0f, 0.0f);
    }
    NuPrimFlushCount();
    y0 = y_start;
    x0 += step_x;
    x1 += step_x;
  }
  i32 restore_mode = g_unk00b0bab8[--NuPrimCSPos];
  FUN_006ef3d0(restore_mode);
  (*(RPV_PREFIX *)&RenderPostViewportPrefix) = saved_prefix;
}

// FUNCTION: LEGOBATMAN 0x00734bd0
void NuTexDestroyId(i32 texture_id) {
  if (texture_id == 0) {
    return;
  }
  bool persistent = false;
  if (texture_id > 0) {
    NUNATIVETEX *dimensions = g_unk029f1884[texture_id - 1];
    persistent = dimensions != 0 && dimensions->ref_count == -1;
  }
  if (!persistent) {
    nueffecttex_s *render_texture = FUN_006f3890(texture_id);
    if (render_texture != 0) {
      NuEffectTexDestroy(render_texture);
    }
    NuTexDestroyPS(g_unk029f1884[texture_id - 1]);
  }
  g_unk029f1884[texture_id - 1] = 0;
}

// FUNCTION: LEGOBATMAN 0x00734c40
void Unk734c60Holder::Release() {
  if (idx >= 0) {
    Unk734c60Entry *e = &entries[idx];
    e->count--;
    e = entries + idx;
  }
}

// FUNCTION: LEGOBATMAN 0x00734c60
void Unk734c60Holder::Set(const char *name, void *value,
                          NuDataPortManager *table) {
  if (idx >= 0) {
    Unk734c60Entry *e = &entries[idx];
    e->count--;
    e = entries + idx;
  }
  entries = (Unk734c60Entry *)table;
  idx = table->registerPort(name, value);
}

// FUNCTION: LEGOBATMAN 0x00734ca0
void Unk734c60Holder::Release2() {
  if (idx >= 0) {
    Unk734c60Entry *e = &entries[idx];
    e->count--;
    e = entries + idx;
  }
}

// FUNCTION: LEGOBATMAN 0x00734cc0
void Unk734c60Holder::Set2(const char *name, void *value,
                           NuDataPortManager *table) {
  if (idx >= 0) {
    Unk734c60Entry *e = &entries[idx];
    e->count--;
    e = entries + idx;
  }
  entries = (Unk734c60Entry *)table;
  idx = table->registerPort(name, value);
}
// FUNCTION: LEGOBATMAN 0x00734d00
void *Pool00734d00::Alloc() {
  i32 i;
  for (i = next; i < 0xf0; i++) {
    if (!((bits[i >> 3] >> (i & 7)) & 1)) {
      bits[i >> 3] |= (u8)(1 << (i & 7));
      next = (i + 1) % 0xf0;
      return items + i * 0x30;
    }
  }
  for (i = 0; i < next; i++) {
    if (!((bits[i >> 3] >> (i & 7)) & 1)) {
      bits[i >> 3] |= (u8)(1 << (i & 7));
      next = (i + 1) % 0xf0;
      return items + i * 0x30;
    }
  }
  return 0;
}

struct PairUnk00734de0 {
  i32 id;
  i32 value;
};

// FUNCTION: LEGOBATMAN 0x00734de0
NuMotionFilterGen::NuMotionFilterGen()
    : scale(0.0f), maximum(0.0f), falloff(1.0f) {}

// SYNTHETIC: LEGOBATMAN 0x00734e20 NuMotionFilterGen::~NuMotionFilterGen

// FUNCTION: LEGOBATMAN 0x00734e80
void NuMotionFilterGen::initResources() {
  out_framebuffer.registerData("postEffect.outFramebuffer", 0, g_unk029f82f0);
  color_buffer.registerData("postEffect.colorBuffer", 0, g_unk029f82f0);
  velocity_buffer.registerData("postEffect.velocityBuffer", 0, g_unk029f82f0);
  depth_buffer.registerData("postEffect.depthBuffer", 0, g_unk029f82f0);
}

struct Unk007325c0Obj;

extern void *DAT_008984bc;

// FUNCTION: LEGOBATMAN 0x00734f40
__forceinline NuMotionFilter::NuMotionFilter() {}

// SYNTHETIC: LEGOBATMAN 0x00734f80 NuMotionFilter::~NuMotionFilter

// FUNCTION: LEGOBATMAN 0x00734f90
void FUN_00734f90(Unk007325c0Obj **obj) {
  NuErrorUnk006fced0();
  NuGScnRemove(*obj);
}

#include "../numath/numtx.h"
#include "nucamera.h"

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OccluderSet { // size 0xa0
  OccluderSet();
  ~OccluderSet();
  static struct numtl_s *ms_pZOnlyMtl3D;
  static struct numtl_s *ms_pZOnlyMtl2D;
  static struct numtl_s *ms_pAlphaMtl2D;
  void FUN_0072a940(u32, VARIPTR *, VARIPTR);
  struct PC_OCCLUDER_RECORD *occluders; // 0x00
  u32 *indices;                         // 0x04
  u32 capacity;                         // 0x08
  u32 count;                            // 0x0c
  u8 unknown_10[4];                     // 0x10
  bool queries_prepared;                // 0x14
  u8 unknown_15[11];                    // 0x15
  NUMTX projection_matrix;              // 0x20
  NUMTX query_matrix;                   // 0x60
  bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
  void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
  void RenderOccluders(bool) const;
  void OnCameraSet();
  bool IsOccludedSphere(const NUVEC *, f32);
  void PrepareForQueries(const NUMTX *, const NUMTX *);
  static i32 SortByDepth(const void *, const void *);
  u32 GetCount();
  u32 GetCapacity();
  bool QueriesPrepared();
  void Clear();
};

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OcclusionManager { // size 0x170
  OcclusionManager();
  ~OcclusionManager();
  void Init(u32, VARIPTR *, VARIPTR);
  bool initialized;              // 0x000
  bool enabled;                  // 0x001
  u8 unknown_02[14];             // 0x002
  OccluderSet sets[2];           // 0x010
  OccluderSet *building_set;     // 0x150
  OccluderSet *current_set;      // 0x154
  f32 occluder_dot_threshold;    // 0x158
  f32 occluder_screen_threshold; // 0x15c
  u32 occluded_count;            // 0x160
  u32 query_count;               // 0x164
  u8 unknown_168[8];             // 0x168
  bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
  bool IsOccludedSphere(const NUVEC *, f32);
  void EndFrame();
  void BeginFrame();
  void OnCameraSet();
  void RenderZPass() const;
  void RenderStats() const;
  void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
  void AddOccluder(const NUVEC *, f32);
  void AddOccluder(const NUVEC *, const NUVEC *, const NUMTX *);
  bool IsInitialized();
  bool IsActive();
  void SetOccluderDotThreshold(f32 threshold);
  void SetOccluderScreenThreshold(f32 threshold);
  OccluderSet *GetCurrentSet();
  void SetEnabled(bool value);
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00734fb0
void OcclusionManager::Init(u32 capacity, VARIPTR *buffer, VARIPTR buffer_end) {
  if (capacity != 0) {
    sets[0].FUN_0072a940(capacity, buffer, buffer_end);
    sets[1].FUN_0072a940(capacity, buffer, buffer_end);
    occluder_dot_threshold = 0.3f;
    building_set = &sets[0];
    current_set = &sets[1];
    occluder_screen_threshold = -1.0f;
    initialized = true;
    enabled = true;
  }
}

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

void NuQFntPrintCharW(VUFNT *font, u16 *text, u32 flags);

// FUNCTION: LEGOBATMAN 0x00735020
bool OcclusionManager::IsOccludedSphere(const NUVEC *center, f32 radius) {
  if (!initialized || !enabled) {
    return false;
  }
  if (!current_set->queries_prepared) {
    current_set->PrepareForQueries(&(*(NUMTX *)&g_unk009a6ed0), &g_unk009a6fd0);
  }
  query_count++;
  bool r = current_set->IsOccludedSphere(center, radius);
  if (r) {
    occluded_count++;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x00735080
bool OcclusionManager::IsOccludedOBB(const NUVEC *a, const NUVEC *b,
                                     const NUMTX *m) {
  if (!initialized || !enabled) {
    return false;
  }
  if (!current_set->queries_prepared) {
    current_set->PrepareForQueries(&(*(NUMTX *)&g_unk009a6ed0), &g_unk009a6fd0);
  }
  query_count++;
  bool r = current_set->IsOccludedOBB(a, b, m);
  if (r) {
    occluded_count++;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x007350e0
extern "C" void NuOcclusionManagerInit(u32 capacity, VARIPTR *buffer,
                                       VARIPTR buffer_end) {
  g_OcclusionManager.Init(capacity, buffer, buffer_end);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00735100
extern "C" i32 NuOcclusionManagerIsOccludedSphere(const NUVEC *center,
                                                  f32 radius) {
  return g_OcclusionManager.IsOccludedSphere(center, radius) ? 1 : 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00735120
extern "C" i32 NuOcclusionManagerIsOccludedOBB(const NUVEC *minimum,
                                               const NUVEC *maximum,
                                               const NUMTX *matrix) {
  return g_OcclusionManager.IsOccludedOBB(minimum, maximum, matrix) ? 1 : 0;
}

struct Unk72b080 {
  NUMTX view;       // 0x0
  NUMTX projection; // 0x40
  NUMTX viewproj;   // 0x80
  u8 padc0[0xe0 - 0xc0];
  NUVEC4 corners[10]; // 0xe0
  NUVEC4 planes[12];  // 0x180
  i32 plane_count;    // 0x240
  u8 pad244[0x250 - 0x244];
  NUVEC4 far_plane; // 0x250
  NUVEC4 center;    // 0x260
  NUVEC4 endpoint;  // 0x270
  f32 radius;       // 0x280
  u8 pad284[0x2d0 - 0x284];
  void FUN_0072b080(u32 *mem, VARIPTR end);
};
// Light-like object: mode 0/1 use the sub-object array at +0x180, mode 2 the
// matrices and planes that overlap it.
struct Frustum00736e20 {
  i32 mode;
  u16 pad04;
  u8 on;
  u8 pad07;
  u32 pad08[2];
  f32 pos[4];
  f32 dir[4];
  u32 pad30;
  f32 f34;
  f32 f38;
  f32 f3c;
  f32 f40;
  u32 pad44[7];
  NUMTX m060;
  NUMTX m0a0;
  NUMTX m0e0;
  NUMTX m120;
  u32 pad160[8];
  union {
    Unk72b080 subs[6];
    struct {
      NUMTX m180;
      NUMTX m1c0;
      NUMTX m200;
      u32 pad240[(0x300 - 0x240) / 4];
      f32 planes[6][4];
      u32 pad360[24];
      i32 count;
    };
  };
  i32 i1260;
  f32 f1264;
  f32 f1268;
  void FUN_00736e20();
  void FUN_00737020();
};

union variptr_u;
extern variptr_u *NuDisplayListStreamCursor;
extern i32 g_unk029ee87c;
extern f32 g_unk029f3d60;
extern f32 g_unk029f3d68;
extern f32 g_unk029f3d6c;
extern f32 g_unk029f3d70;
extern "C" NUMTX CameraMtx;
f32 g_unk009a7878[3] = {0.0f, 1.0f};
extern i32 g_unk00adf718;
extern i32 g_unk00adf71c;
void FUN_006889b0(NUMTX *mtx, f32 fovy, f32 aspect, f32 zNear, f32 zFar);

// One cascade of the light below, saga NURNDRLIGHTRECORD.

// Same object as Frustum00736e20, seen as saga PC_SPECIAL_SHADOW_LIGHT.
struct Unk736ba0 {
  u32 pad0[8];
  NUVEC4 direction; // 0x020
  u32 pad30[12];
  NUMTX inverse_view; // 0x060
  NUMTX perspective;  // 0x0a0
  NUMTX view;         // 0x0e0
  NUMTX projection;   // 0x120
  u32 pad160[8];
  Unk72b080 sets[6];      // 0x180
  i32 set_count;          // 0x1260
  f32 distances[7];       // 0x1264
  NUVEC4 split_planes[6]; // 0x1280
  void FUN_00736ba0(void *camera, f32 *splits, i32 count);
};

// from saga-pc nu2api/nu3d_includes.cpp (SetupCustomCameraFrustum)
// FUNCTION: LEGOBATMAN 0x00736ba0
void Unk736ba0::FUN_00736ba0(void *camera_ptr, f32 *splits, i32 count) {
  if (g_unk00adf718 != 0 && g_unk00adf71c != 0) {
    return;
  }
  NUCAMERA *camera = (NUCAMERA *)camera_ptr;
  f32 aspect = 1.0f / camera->aspect;
  f32 fov = (f32)(((f64)camera->fov * 180.0) / 3.1415927410125732);
  FUN_006889b0(&perspective, fov, aspect, camera->near_clip, camera->far_clip);
  NuMtxInv(&inverse_view, &camera->mtx);
  i32 cascades = count - 1;
  set_count = cascades;
  for (i32 i = 0; i < count; ++i) {
    distances[i] = splits[i];
  }
  *(u32 *)(*(u32 ***)&NuDisplayListStreamCursor) =
      (*(u32 *)((u32 **)NuDisplayListStreamCursor) + 15) & ~15u;
  f32 near_clip = camera->near_clip;
  u32 *mem = (u32 *)((u32 **)NuDisplayListStreamCursor);
  VARIPTR end;
  end.addr = ((u32)g_unk029ee87c);
  f32 far_clip = camera->far_clip;
  for (i32 j = 0; j < cascades; ++j) {
    Unk72b080 &set = sets[j];
    set.FUN_0072b080(mem, end);
    camera->near_clip = splits[j];
    camera->far_clip = splits[j + 1];
    PostShadowComputeFrustumCube(camera, set.corners, &set.far_plane);
    set.plane_count =
        PostShadowComputePlanes(&direction, set.corners, set.planes);
    set.view = view;
    set.projection = projection;
    NuMtxMulH(&set.viewproj, &set.view, &set.projection);
    PostShadowComputeCapsule(&direction, set.corners, &set.center,
                             &set.endpoint, &set.radius);
  }
  for (i32 k = 0; k < cascades; ++k) {
    split_planes[k].x = 0.0f;
    split_planes[k].y = 0.0f;
    split_planes[k].z = 1.0f / splits[k + 1];
    split_planes[k].w = -1.0f;
  }
  camera->near_clip = near_clip;
  camera->far_clip = far_clip;
}

struct DynLight738df0 {
  void *f0;
  char f4;
  char pad[0x12e4 - 5];
  int f12e4;
  char pad2[0x12f0 - 0x12e8];
};
NuDynamicLight g_dynamicLights[20];

// The occlusion job: its registration and its id.
// GLOBAL: LEGOBATMAN 0x029f82a4
static i32 g_unk029f82a4 =
    NuStreamProcessManager::RegisterBinary("job_occlusion", job_occlusion);
i32 g_unk029f557c = NuUtilNameToHash("job_occlusion");
extern u8 g_dynamicLightUsed[20];

struct Cam00705500;

// FUNCTION: LEGOBATMAN 0x00735140
extern "C" Cam00705500 *FUN_00735140(void) { return NuDynamicLightAlloc(); }

// FUNCTION: LEGOBATMAN 0x00735150
void FUN_00735150(DynLight738df0 *light) {
  for (i32 i = 0; i < 20; i++) {
    if (&((DynLight738df0 *)&g_dynamicLights)[i] == light)
      ((char *)&g_dynamicLightUsed)[i] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00736e20
void Frustum00736e20::FUN_00736e20() {
  NUMTX t;
  i1260 = 1;
  f1264 = f3c;
  f1268 = f34;
  ((VARIPTR *)((u32 **)NuDisplayListStreamCursor))->addr =
      (((VARIPTR *)((u32 **)NuDisplayListStreamCursor))->addr + 15) & ~15;
  VARIPTR end = *(VARIPTR *)(u32 *)&g_unk029ee87c;
  subs[0].FUN_0072b080((u32 *)((u32 **)NuDisplayListStreamCursor), end);
  NuMtxMulH(&t, &m0e0, &m120);
  NuMtxTranspose(&t, &t);
  count = 6;
  f32 *p0 = planes[0];
  f32 *p1 = planes[1];
  f32 *p2 = planes[2];
  f32 *p3 = planes[3];
  f32 *p4 = planes[4];
  f32 *p5 = planes[5];
  p0[0] = t.m30 - t.m20;
  p0[1] = t.m31 - t.m21;
  p0[2] = t.m32 - t.m22;
  p0[3] = t.m33 - t.m23;
  p1[0] = t.m00 + t.m30;
  p1[1] = t.m01 + t.m31;
  p1[2] = t.m02 + t.m32;
  p1[3] = t.m03 + t.m33;
  p2[0] = t.m30 - t.m00;
  p2[1] = t.m31 - t.m01;
  p2[2] = t.m32 - t.m02;
  p2[3] = t.m33 - t.m03;
  p3[0] = t.m30 - t.m10;
  p3[1] = t.m31 - t.m11;
  p3[2] = t.m32 - t.m12;
  p3[3] = t.m33 - t.m13;
  p4[0] = t.m10 + t.m30;
  p4[1] = t.m11 + t.m31;
  p4[2] = t.m12 + t.m32;
  p4[3] = t.m13 + t.m33;
  p5[0] = t.m20;
  p5[1] = t.m21;
  p5[2] = t.m22;
  p5[3] = t.m23;
  f32 *q = planes[0];
  for (i32 i = 0; i != count; i++, q += 4) {
    f32 inv = 1.0f / NuVecMag((nuvec_s *)q);
    q[0] *= inv;
    q[1] *= inv;
    q[2] *= inv;
    q[3] *= inv;
  }
}

// FUNCTION: LEGOBATMAN 0x00737020
void Frustum00736e20::FUN_00737020() {
  if (mode == 2) {
    __declspec(align(16)) nuvec_s t;
    f32 *pp = pos;
    t.x = dir[0] + pp[0];
    t.y = dir[1] + pp[1];
    t.z = dir[2] + pp[2];
    NuMtxLookAtD3D(&m0e0, (nuvec_s *)pp, (nuvec_s *)&t.x,
                   (nuvec_s *)g_unk009a7878);
    m180 = m0e0;
    FUN_006889b0(&m120, f38, f40, f3c, f34);
    m1c0 = m120;
    NuMtxMulH(&m200, &m180, &m1c0);
    FUN_006889b0(&m0a0, g_unk029f3d60 * 180.0 / 3.1415927410125732,
                 1.0f / g_unk029f3d68, g_unk029f3d6c, g_unk029f3d70);
    NuMtxInv(&m060, &CameraMtx);
    if (on != 0) {
      FUN_00736e20();
    }
    return;
  }
  if (mode == 1) {
    FUN_006889b0(&m0a0, g_unk029f3d60 * 180.0 / 3.1415927410125732,
                 1.0f / g_unk029f3d68, g_unk029f3d6c, g_unk029f3d70);
    NuMtxInv(&m060, &CameraMtx);
    if (on != 0) {
      *((u32 **)NuDisplayListStreamCursor) =
          (u32 *)(((u32) * ((u32 **)NuDisplayListStreamCursor) + 15) & ~15);
      u32 **g = ((u32 **)NuDisplayListStreamCursor);
      VARIPTR g2 = *(VARIPTR *)(u32 *)&g_unk029ee87c;
      i32 i = 0;
      if (i1260 != 0) {
        Unk72b080 *s = &subs[0];
        do {
          s->FUN_0072b080((u32 *)g, g2);
          i++;
          s++;
        } while (i != i1260);
      }
    }
    i1260 = 0;
    return;
  }
  if (mode != 0) {
    return;
  }
  if (g_unk00adf718 == 0) {
    return;
  }
  if (g_unk00adf71c == 0) {
    return;
  }
  FUN_006889b0(&m0a0, g_unk029f3d60 * 180.0 / 3.1415927410125732,
               1.0f / g_unk029f3d68, g_unk029f3d6c, g_unk029f3d70);
  NuMtxInv(&m060, &CameraMtx);
  if (on != 0) {
    *((u32 **)NuDisplayListStreamCursor) =
        (u32 *)(((u32) * ((u32 **)NuDisplayListStreamCursor) + 15) & ~15);
    u32 **g = ((u32 **)NuDisplayListStreamCursor);
    VARIPTR g2 = *(VARIPTR *)(u32 *)&g_unk029ee87c;
    i32 i = 0;
    if (i1260 != 0) {
      Unk72b080 *s = &subs[0];
      do {
        s->FUN_0072b080((u32 *)g, g2);
        i++;
        s++;
      } while (i != i1260);
    }
  }
  i1260 = 0;
}

struct ShadowItem00737410 {
  u8 type;
  u8 id;
  u16 pad2;
  void *next;
};
struct ShadowList00737410 {
  u32 u0;
  u32 u4;
  u32 u8;
  u32 uc;
  ShadowItem00737410 *first;
  ShadowItem00737410 *last;
};
struct ShadowSet00737410 {
  ShadowList00737410 *lists[2];
  i32 count;
  i32 *pending;
  f32 mtx[16];
};
struct ShadowMtx00737410 {
  f32 m[16];
};
extern i32 g_unk009a1a7c;
// GLOBAL: LEGOBATMAN 0x009696a0
u32 g_unk009696a0[4] = {0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000};

void PostShadowSelectHandlers(i32 mode);

// Cursor-bump placement allocators (16-byte aligned), as in the callers.
inline void *operator new(size_t sz, char **cur) {
  u32 p = ((u32)*cur + 15) & ~15;
  *cur = (char *)(p + sz);
  return (void *)p;
}
inline void *operator new[](size_t sz, char **cur) {
  *cur = (char *)(((u32)*cur + 15) & ~15);
  void *p = *cur;
  *cur += sz;
  return p;
}

struct Item00737320 {
  u8 pad0[0x284];
  i32 f284;
  i32 f288;
  u32 pad28c[(0x2ac - 0x28c) / 4];
  u32 list[8];
  i32 count; // 0x2cc
};
struct Out00737320 {
  i32 f0;
  i32 f4;
  i32 count;
  u32 *list;
  u32 mtx[0x20];
};
struct Src00737320 {
  i32 first;
};
void FUN_0072b170(Out00737320 *out, Src00737320 *src, Item00737320 *in);
extern const NUMTX g_unk00897df0;

struct Unk707da0Mtx {
  f32 f[16];
};

// Stand-in for 0x00707da0 (lives in unk_007040c0.cpp): gives FUN_00737320 its
// register convention.
static void FUN_00707da0(Item00737320 *in, Out00737320 *out) {
  Unk707da0Mtx m;
  Unk707da0Mtx a;
  Unk707da0Mtx b;
  Unk707da0Mtx c;
  m.f[0] = 1.0f;
  m.f[1] = 0.0f;
  m.f[2] = 0.0f;
  m.f[3] = 0.0f;
  m.f[4] = 0.0f;
  m.f[5] = 1.0f;
  m.f[6] = 0.0f;
  m.f[7] = 0.0f;
  m.f[8] = 0.0f;
  m.f[9] = 0.0f;
  m.f[10] = 2.0f;
  m.f[11] = 0.0f;
  m.f[12] = 0.0f;
  m.f[13] = 0.0f;
  m.f[14] = -1.0f;
  m.f[15] = 1.0f;
  NuMtxMulH((NUMTX *)&a, (NUMTX *)in, (NUMTX *)in + 1);
  b = a;
  NuMtxMulH((NUMTX *)&c, (NUMTX *)&b, (NUMTX *)&m);
  *(Unk707da0Mtx *)((char *)out + 0x10) = c;
}

// Stand-in for 0x00707e60 (lives in unk_007040c0.cpp): gives FUN_00737320 its
// register convention.
static void FUN_00707e60(Item00737320 *in, Out00737320 *out) {
  Unk707da0Mtx m;
  Unk707da0Mtx a;
  Unk707da0Mtx b;
  Unk707da0Mtx c;
  m.f[0] = 1.0f;
  m.f[1] = 0.0f;
  m.f[2] = 0.0f;
  m.f[3] = 0.0f;
  m.f[4] = 0.0f;
  m.f[5] = 1.0f;
  m.f[6] = 0.0f;
  m.f[7] = 0.0f;
  m.f[8] = 0.0f;
  m.f[9] = 0.0f;
  m.f[10] = 2.0f;
  m.f[11] = 0.0f;
  m.f[12] = 0.0f;
  m.f[13] = 0.0f;
  m.f[14] = -1.0f;
  m.f[15] = 1.0f;
  NuMtxMulH((NUMTX *)&a, (NUMTX *)in, (NUMTX *)in + 1);
  b = a;
  NuMtxMulH((NUMTX *)&c, (NUMTX *)&b, (NUMTX *)&m);
  *(Unk707da0Mtx *)((char *)out + 0x10) = c;
}

// Stand-in for 0x00707f20 (lives in unk_007040c0.cpp): gives FUN_00737320 its
// register convention.
static void FUN_00707f20(Src00737320 *src, Out00737320 *out) {
  NUMTX inv;
  NUMTX copy1;
  NUMTX product;
  NUMTX copy2;
  NUMTX result;
  NuMtxInvH(&inv, (const NUMTX *)((char *)src + 0x60));
  copy1 = inv;
  NuMtxMulH(&product, &copy1, (NUMTX *)((char *)out + 0x10));
  copy2 = product;
  NuMtxMulH(&result, &copy2, &g_unk00897df0);
  *(NUMTX *)((char *)out + 0x50) = result;
}

// FUNCTION: LEGOBATMAN 0x00737320
Out00737320 *FUN_00737320(Src00737320 *src, Item00737320 *item, char **cursor,
                          i32 arg) {
  Out00737320 *out = new (cursor) Out00737320;
  out->f0 = item->f284;
  out->f4 = item->f288;
  out->count = item->count;
  out->list = new (cursor) u32[item->count];
  for (i32 i = 0; i < item->count; i++) {
    out->list[i] = item->list[i];
  }
  if (src->first == 0) {
    if (g_unk00adf718 != 0 && g_unk00adf71c != 0) {
      FUN_00707e60(item, out);
    } else {
      FUN_0072b170(out, src, item);
    }
  } else {
    FUN_00707da0(item, out);
  }
  FUN_00707f20(src, out);
  return out;
}

// FUNCTION: LEGOBATMAN 0x00737410
void FUN_00737410(ShadowSet00737410 *set) {
  ShadowMtx00737410 axis;
  axis.m[0] = 1.0f;
  axis.m[1] = 0.0f;
  axis.m[2] = 0.0f;
  axis.m[3] = 0.0f;
  axis.m[4] = 0.0f;
  axis.m[5] = 1.0f;
  axis.m[6] = 0.0f;
  axis.m[7] = 0.0f;
  axis.m[8] = 0.0f;
  axis.m[9] = 0.0f;
  axis.m[10] = 0.5f;
  axis.m[11] = 0.0f;
  axis.m[12] = 0.0f;
  axis.m[13] = 0.0f;
  axis.m[14] = 0.5f;
  axis.m[15] = 1.0f;
  if (set->count <= 0) {
    i32 k;
    ShadowList00737410 *p;
    for (k = 0; k < 2; k++) {
      p = set->lists[k];
      if (p != 0 && p->first != p->last) {
        goto go;
      }
    }
    return;
  }
go:
  FUN_006e7280((numtx_s *)set->mtx, (numtx_s *)&axis);
  PostShadowSelectHandlers(1);
  for (i32 i = 0; i < 2; i++) {
    if (set->lists[i]->last != set->lists[i]->first) {
      ShadowItem00737410 *it = set->lists[i]->last;
      it->type = 0x84;
      it->next = 0;
      it->id = 4;
      (*(u32 *)&g_unk009a1a7c) = 0;
      PCDeviceSetRenderState(7, 1);
      PCDeviceSetRenderState(0xe, 1);
      PCDeviceSetRenderState(0x17, 4);
      g_unk00b109c0.f_0_2[0] = g_unk009696a0[0];
      g_unk00b109c0.f_0_2[1] = g_unk009696a0[1];
      g_unk00b109c0.f_0_2[2] = g_unk009696a0[2];
      g_unk00b109c0.f_0_2[3] = g_unk009696a0[3];
      FUN_00692d10(0x37, g_unk009696a0);
      NuDisplayListDrawItems(set->lists[i]->first);
    }
  }
  for (i32 i = 0; i < set->count; i++) {
    i32 idx = set->pending[i];
    NuThreadCriticalSectionBegin(g_unk029f45f4);
    DrawBucket007330f0 **slot = &g_unk029f4594[idx];
    i32 n = (*slot)->n0;
    void **list = (*slot)->l0;
    i32 j = 0;
    if (n != 0) {
      do {
        NuDisplayListDrawItems(((void **)list[j])[1]);
        j++;
      } while (j != n);
    }
    NuDisplayListDrawItems((char *)*slot + 0x10);
    NuThreadCriticalSectionEnd(g_unk029f45f4);
  }
  PostShadowSelectHandlers(0);
}

struct Fix0072c220A;
extern Fix0072c220A *FUN_0072c220(Fix0072c220A *a, u32 base);
extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

struct AnimHeader007375e0 {
  i32 size;
  u32 base;
  Fix0072c220A *animation;
};

// FUNCTION: LEGOBATMAN 0x007375e0
extern "C" void *NuAnimData2Load(char *path, VARIPTR *buffer,
                                 VARIPTR *buffer_end) {
  buffer->addr = (buffer->addr + 15) & ~15u;
  i32 size = NuFileLoadBuffer(path, buffer->void_ptr,
                              (i32)(buffer_end->addr - buffer->addr));
  if (size == 0) {
    // The empty diagnostic stub leaves the caller's EAX, reused as the size.
    size = ((i32(*)(char *))Unk_006fceb0)(path);
  }
  AnimHeader007375e0 *header = (AnimHeader007375e0 *)buffer->void_ptr;
  buffer->addr += size;
  if (header->size != 1) {
    Unk_006fceb0(path);
  }
  header->base = (u32)header - header->base;
  header->animation = FUN_0072c220(header->animation, header->base);
  return header->animation;
}

struct Hdr00737650 {
  u32 a;
  u32 off;
  u8 *ptr;
};

// FUNCTION: LEGOBATMAN 0x00737650
void *FUN_00737650(u16 tag, Hdr00737650 **pp) {
  Hdr00737650 *p = *pp;
  u32 a = p->a;
  if ((p->off & 0xffffff00) == 0x414e4900) {
    return NuPtrBlockFix(p);
  }
  if ((a & 0xffffff00) == 0x414e4900) {
    FUN_0070b740((u32 *)p, (u32)p, 0);
    return p;
  }
  if (a != 2) {
    Unk_006fceb0();
  }
  u32 base = (u32)p - p->off;
  (*pp)->ptr = (u8 *)FUN_0072c390((AnimFixHdr0072c390 *)p->ptr, base, 0, 0);
  *(u16 *)((*pp)->ptr + 0xa) = tag;
  (*pp)->off = (u32)*pp;
  return (*pp)->ptr;
}

struct HdrView;
struct RelocHdr;
i32 FUN_0070ae40(HdrView *h);
void FUN_0070ae80(RelocHdr *h, i32 d);

// FUNCTION: LEGOBATMAN 0x007376e0
void *FUN_007376e0(void **data, VARIPTR *cursor) {
  void *source = *data;
  if (source == 0)
    return 0;
  if ((*(u32 *)source & 0xffffff00) == 0x414e4900) {
    u32 size = FUN_0070ae40((HdrView *)source);
    void *destination = (void *)((cursor->addr + 15) & ~15u);
    cursor->addr = ((cursor->addr + 15) & ~15u) + size;
    *data = destination;
    NuMemCpy(destination, source, size);
    FUN_0070ae80((RelocHdr *)destination,
                 (i32)((u32)destination - (u32)source));
    return destination;
  }
  cursor->addr = (cursor->addr + 15) & ~15u;
  source = *data;
  NuMemCpy(cursor->void_ptr, source, *(i16 *)((char *)source + 0xa));
  u32 delta = cursor->addr - (u32)source;
  void *result = FUN_0072c390((AnimFixHdr0072c390 *)source, delta, 0, 0);
  cursor->addr += *(i16 *)((char *)result + 0xa);
  return result;
}

extern void FUN_006fcea0(...);

// FUNCTION: LEGOBATMAN 0x00737780
void *FUN_00737780(i32 a, i32 b, i32 c, i32 *out) {
  u32 *cursor = (u32 *)b;
  u32 limit = (u32)c;
  *out = 0;
  u32 start = *cursor;
  u8 *buf;
  i32 size;
  i32 f;
  if (start < limit && start != 0 && limit != 0) {
    f = NuFileOpen((char *)a, 0);
    if (f == 0) {
      return (void *)Unk_006fcec0(a);
    }
    size = (i32)NuFileOpenSize(f);
    buf = (u8 *)((*cursor + 0xf) & 0xfffffff0);
    *cursor = ((*cursor + 0xf) & 0xfffffff0) + size;
    if (*cursor > limit) {
      FUN_006fcea0(a);
      *cursor = start;
      NuFileClose(f);
      return 0;
    }
    NuFileRead(f, buf, size);
    NuFileClose(f);
    void *r;
    if ((*(u32 *)(buf + 4) & 0xffffff00) == 0x414e4900) {
      r = NuPtrBlockFix(buf);
      *out = (i32)r;
    } else {
      *out = (i32)buf;
      r = FUN_00737650(size, (Hdr00737650 **)out);
    }
    return r;
  }
  FUN_006fcea0(a, start, limit);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00737910
extern "C" void NuAnimData2CalcMatrix(i32 a, i32 b, f32 c, numtx_s *d) {
  FUN_0072d640((Unk0072d640Anim *)a, b, c, (numtx_s *)d);
}

// FUNCTION: LEGOBATMAN 0x00737880
void *FUN_00737880(i32 a, i32 b, i32 c) {
  i32 v = 0;
  return FUN_00737780(a, b, c, &v);
}

struct nuanimdatachunk_s;
void NuAnimDataChunkDestroy(nuanimdatachunk_s *chunk);

struct NuAnimData7378b0 {
  i32 unk00;                  // 0x00
  char *name;                 // 0x04
  i32 chunk_count;            // 0x08
  nuanimdatachunk_s **chunks; // 0x0c
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007378b0
void NuAnimDataDestroy(NuAnimData7378b0 *data) {
  for (i32 i = 0; i < data->chunk_count; ++i) {
    NuAnimDataChunkDestroy(data->chunks[i]);
  }
  if (data->name != NULL) {
    NuMemFreeFn(data->name,
                "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\"
                "nuanim_gen.cpp",
                0x513);
  }
  NuMemFreeFn(data,
              "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\"
              "nuanim_gen.cpp",
              0x515);
}
// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737930
void NuQFntPrintCharWHook(void *, VUFNT *font, u16 *text, u32 flags) {
  NuQFntPrintCharW(font, text, flags);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737950
void NuQFntPrintW(VUFNT *font, u16 *text) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    NuQFntPrintCharW(font, text, NuQFntMode);
  }
}

void NuQFntUTF8toQCode(VUFNT *font, char *text, u16 *encoded);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737980
void NuQFntPrintU(VUFNT *font, char *text) {
  u16 encoded[1024];
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL && text != NULL) {
    NuQFntUTF8toQCode(font, text, encoded);
    NuQFntPrintCharW(font, encoded, NuQFntMode);
  }
}

#include "nuspecial.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef void (*ANI3_ROOT_CALLBACK)(NUMTX *, void *, NUVEC *, NUVEC *, NUVEC *,
                                   f32);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

#include "nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_HEADER { // size 0x3c
  i32 magic;                 // 0x00
  u16 node_count;            // 0x04
  u16 key_count;             // 0x06
  u16 key_stride;            // 0x08
  u16 frame_count;           // 0x0a
  u16 curve_count;           // 0x0c
  u16 first_frame;           // 0x0e
  u8 end_frame;              // 0x10
  u8 constant_index;         // 0x11
  u8 fixed_up;               // 0x12 (pointers fixed up after loading)
  u8 format_flags;           // 0x13
  u16 next_block;            // 0x14
  u16 declared_end_frame;    // 0x16
  u8 pad_18[4];              // 0x18
  f32 minimum;               // 0x1c
  f32 scale;                 // 0x20
  ANI3_SCALEMIN *scale_min;  // 0x24
  i16 *constants;            // 0x28
  u16 *curve_types;          // 0x2c
  u8 *keys;                  // 0x30
  u8 *node_flags;            // 0x34
  void *extra_data;          // 0x38
} ANI3_HEADER;


// FUNCTION: LEGOBATMAN 0x007379f0
void NuQFntPrintV(VUFNT *font, const char *fmt, va_list args) {
  char buf[0x400];
  vsprintf(buf, fmt, args);
  NuQFntPrintU(font, buf);
}

// FUNCTION: LEGOBATMAN 0x00737a50
void NuQFntPrintEx(VUFNT *font, i32 x, i32 y, i32 alignment, const char *format,
                   ...) {
  char text[1024];
  va_list arguments;
  i32 width;
  i32 left;

  if (NuQFntModeStackIndex < 16) {
    NuQFntModeStack[NuQFntModeStackIndex++] = (*(i32 *)&NuQFntMode);
  }
  (*(i32 *)&NuQFntMode) = 2;
  va_start(arguments, format);
  vsprintf(text, format, arguments);
  va_end(arguments);
  width = (i32)NuQFntStringWidthUTF8Unk((QFntUtf8Unk *)font, text);
  switch (alignment) {
  case 0x10:
    left = x;
    break;
  case 0x20:
    left = x - width;
    break;
  case 0x40:
    left = x - width / 2;
    break;
  default:
    left = x;
    break;
  }
  {
    VUFNT *f = font;
    if (f == NULL) {
      f = system_qfont;
    }
    if (f != NULL) {
      void *stream;
      if ((*(i32 *)&NuQFntMode) & 2) {
        stream = NULL;
      } else {
        stream = (char *)*(void **)((char *)f + 0x40) + 4;
      }
      NuQFntMoveRS(stream, f, (f32)left, (f32)y, 0.0f);
    }
  }
  NuQFntPrintU(font, text);
  if (NuQFntModeStackIndex > 0) {
    (*(i32 *)&NuQFntMode) = NuQFntModeStack[--NuQFntModeStackIndex];
  }
}

// FUNCTION: LEGOBATMAN 0x00737b90
void NuQFntPrint2dW(VUFNT *font, u16 *text) {
  if (NuQFntModeStackIndex < 16) {
    NuQFntModeStack[NuQFntModeStackIndex++] = NuQFntMode;
  }
  NuQFntMode = 2;
  NuQFntPrintW(font, text);
  if (NuQFntModeStackIndex > 0) {
    NuQFntMode = NuQFntModeStack[--NuQFntModeStackIndex];
  }
}

// FUNCTION: LEGOBATMAN 0x00737c00
void NuQFntPrint2dU(VUFNT *font, char *text) {
  if (NuQFntModeStackIndex < 16) {
    NuQFntModeStack[NuQFntModeStackIndex++] = (*(i32 *)&NuQFntMode);
  }
  (*(i32 *)&NuQFntMode) = 2;
  NuQFntPrintU(font, text);
  if (NuQFntModeStackIndex > 0) {
    (*(i32 *)&NuQFntMode) = NuQFntModeStack[--NuQFntModeStackIndex];
  }
}

// FUNCTION: LEGOBATMAN 0x00737c60
void NuQFntPrint3DW(VUFNT *font, u16 *text) {
  if (NuQFntModeStackIndex < 16) {
    NuQFntModeStack[NuQFntModeStackIndex++] = NuQFntMode;
  }
  NuQFntMode = 4;
  NuQFntPrintW(font, text);
  if (NuQFntModeStackIndex > 0) {
    NuQFntMode = NuQFntModeStack[--NuQFntModeStackIndex];
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737cd0
void NuQFntPrint3DU(VUFNT *font, char *text) {
  if (NuQFntModeStackIndex < 16) {
    NuQFntModeStack[NuQFntModeStackIndex++] = (*(i32 *)&NuQFntMode);
  }
  (*(i32 *)&NuQFntMode) = 4;
  NuQFntPrintU(font, text);
  if (NuQFntModeStackIndex > 0) {
    (*(i32 *)&NuQFntMode) = NuQFntModeStack[--NuQFntModeStackIndex];
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737d30
extern "C" void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation,
                                 f32 time, i32 override_count,
                                 NUHGOBJ_JOINT_OVERRIDE *overrides,
                                 NUMTX *matrices) {
  NuHGobjEvalAnim2Root((Unk0072eb50Obj *)object, (Unk0072eb50Anim *)animation,
                       time, override_count, overrides, matrices, NULL, NULL);
}

extern void NuRndrEndScene(void);

// FUNCTION: LEGOBATMAN 0x00737d60
void FUN_00737d60(CutDrawHier *a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g,
                  i32 h, numtx_s *i) {
  if ((*b & 0xffffff00) == 0x414e4900) {
    FUN_0072ee60((Unk0072e970Obj *)a, (Unk0072ee60Anim *)b, c,
                 (Unk0072ee60Anim *)d, e, f, (void *)g, (void *)h, (void *)i, 0,
                 0);
    return;
  }
  Unk_006fceb0();
}

// FUNCTION: LEGOBATMAN 0x00737e10
void FUN_00737e10(i32) { NuRndrEndScene(); }

// GLOBAL: LEGOBATMAN 0x029f3f94
static NUMTL *g_unk029f3f94 = 0; // z-clear material
// GLOBAL: LEGOBATMAN 0x029f3f98
static NUMTL *g_unk029f3f98 = 0; // alpha mask material
void RenderPostViewportReset(void);

// FUNCTION: LEGOBATMAN 0x0072f140
void NuRndrInitGeneric(void) {
  i32 saved_plane = (i32)numtl_renderplane;
  numtl_renderplane = 22;
  if (g_unk029f3f94 == NULL) {
    NUMTL *material;
    g_unk029f3f94 = FUN_00727b60(0, 1, numtl_renderplane);
    material = g_unk029f3f94;
    material->attribs.word =
        (material->attribs.word & 0xff9fbff2u) | 0x00108002;
    NuMtlUpdateInline(g_unk029f3f94);
  }
  if (g_unk029f3f98 == NULL) {
    NUMTL *material;
    g_unk029f3f98 = FUN_00727b60(0, 1, numtl_renderplane);
    material = g_unk029f3f98;
    material->attribs.word2 &= ~3u;
    material->attribs.word =
        (material->attribs.word & 0x806fbff2u) | 0x00608002;
  }
  if (saved_plane >= 24 || saved_plane < 0) {
    Unk_006fceb0();
  }
  numtl_renderplane = saved_plane;
  RenderPostViewportReset();
}

i32 FUN_00713a10(void);
void NuRndrEndScene(void);

static inline void NuPrim2DColourUV(f32 u, f32 v) {
  NuPrim2DAddCLR(0xff000000);
  Unk029dcd34 *vertex = *g_unk029dcd34;
  vertex->u = u;
  vertex->v = v;
}

// from saga-pc nu2api/nu3d_includes.cpp (RndrMaskScreen)
// FUNCTION: LEGOBATMAN 0x00737e20
void FUN_00737e20(i32 texture, f32 clear_x, f32 clear_y, f32 clear_width,
                  f32 clear_height, f32 mask_x, f32 mask_y, f32 mask_width,
                  f32 mask_height, i32 coordinate_mode) {
  g_unk029f3f98->tex_id = (i16)texture;
  NuMtlUpdateInline(g_unk029f3f98);
  FUN_00713a10();
  NuPrimCSPos++;
  FUN_006ef3d0(coordinate_mode);
  FUN_006f5b20(13, 7, (PrimMtl *)g_unk029f3f94);
  NuPrim2DColourUV(0.0f, 0.0f);
  NuPrim2DAddXYZ(clear_x, clear_y, 0.0f);
  NuPrim2DColourUV(0.0f, 0.0f);
  f32 clear_right = clear_x + clear_width;
  NuPrim2DAddXYZ(clear_right, clear_y, 0.0f);
  NuPrim2DColourUV(0.0f, 0.0f);
  f32 clear_bottom = clear_y + clear_height;
  NuPrim2DAddXYZ(clear_x, clear_bottom, 0.0f);
  NuPrim2DColourUV(0.0f, 0.0f);
  NuPrim2DAddXYZ(clear_right, clear_bottom, 0.0f);
  NuPrimFlushCount();
  FUN_006ef3d0(g_unk00b0bab8[--NuPrimCSPos]);
  NuPrimCSPos++;
  FUN_006ef3d0(coordinate_mode);
  FUN_006f5b20(13, 7, (PrimMtl *)g_unk029f3f98);
  NuPrim2DColourUV(0.0f, 0.0f);
  NuPrim2DAddXYZ(mask_x, mask_y, 1.0f);
  NuPrim2DColourUV(1.0f, 0.0f);
  f32 mask_right = mask_x + mask_width;
  NuPrim2DAddXYZ(mask_right, mask_y, 1.0f);
  NuPrim2DColourUV(0.0f, 1.0f);
  f32 mask_bottom = mask_y + mask_height;
  NuPrim2DAddXYZ(mask_x, mask_bottom, 1.0f);
  NuPrim2DColourUV(1.0f, 1.0f);
  NuPrim2DAddXYZ(mask_right, mask_bottom, 1.0f);
  NuPrimFlushCount();
  FUN_006ef3d0(g_unk00b0bab8[--NuPrimCSPos]);
  NuRndrEndScene();
}

struct Unk00737dc0Scene {
  i32 scene_id;
  char pad4[0x34];
  i32 dyn_light_count;
  char pad3c[0x25c - 0x3c];
};
extern i32 g_unk029df988;
i32 NuDisplayListAddRenderScene(void);

// FUNCTION: LEGOBATMAN 0x00737dc0
void NuRndrEndScene(void) {
  i32 scene_id = NuDisplayListAddRenderScene();
  (*(Unk00737dc0Scene *)&g_unk029f2b30).scene_id = scene_id;
  if ((*(Unk00737dc0Scene *)&g_unk029f2b30).dyn_light_count != 0 && scene_id != -1) {
    (*(Unk00737dc0Scene *)&g_unk029f2b30).scene_id = -1;
  }
  ((Unk00737dc0Scene *)&g_unk029e3dc0)[g_unk029df988] = (*(Unk00737dc0Scene *)&g_unk029f2b30);
  g_unk029df988 += 1;
}

struct Unk7380a0SourceScene {
  char pad0[0x1c];
  i32 num_instances;
};
struct Unk7380a0Result {
  i32 instance_count;
  char pad4[4];
  Unk7380a0SourceScene *source_scene;
  char padc[0x14 - 0xc];
  void *instance_tree;
  void *portal_marker;
  char pad1c[0x20 - 0x1c];
  u8 *clip_results;
  u8 *instance_tree_bits;
  u32 flags;
};
struct Unk7380a0Scene {
  char pad0[0x1c];
  i32 num_instances;
  char pad20[0x120 - 0x20];
  Unk7380a0Result visibility;
};
i32 g_unk009a6eb8 = 1;
// GLOBAL: LEGOBATMAN 0x009a7210
extern i32 do_InstTree;
void *g_unk029f3fac;

extern i32 g_unk029f3d90;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007380a0
void *FUN_007380a0(void *scene_in, void *context) {
  Unk7380a0Scene *scene = (Unk7380a0Scene *)scene_in;
  Unk7380a0Result *result;
  if (context == 0 || g_unk009a6eb8 == 0) {
    return 0;
  }
  SetCameraUnk716b20((Cam716b20 *)g_unk029f3fac);
  result = &scene->visibility;
  result->clip_results = 0;
  result->instance_tree_bits = 0;
  if (result->source_scene != 0) {
    result->instance_count = result->source_scene->num_instances;
  } else {
    result->instance_count = scene->num_instances;
  }
  result->flags &= ~0x15u;
  if (result->portal_marker != 0 && PCPortalsEnabled != 0) {
    NuPortalVisibility((NUGSCN_s *)scene);
  } else if (result->instance_tree != 0 && do_InstTree != 0) {
    result->clip_results = (u8 *)context;
    NuVisiInstTree((Unk7183e0Result *)result, scene);
    result->flags |= 1;
  }
  if (((i32)NuPortalCameraSelect) == 1) {
    NuCameraSet((nucamera_s *)&g_unk029f3d90);
  }
  return result;
}

struct STATE_ANIM;
struct Unk0072d640Anim;
struct numtx_s;


struct AnimHeader738160 {
  u32 magic;
  u8 pad4[6];
  u16 length_a; // 0x0a
  u8 padc[2];
  u16 length_b; // 0x0e
  u8 pad10[6];
  u16 frames; // 0x16
};
struct Lookup738160 {
  u16 pad0;
  u16 end_frame; // 0x02
  u32 pad4[2];
};
struct Instance738160 {
  f32 m[12];
  f32 tx, ty, tz, tw; // 0x30
  f32 tfactor;        // 0x40
  f32 first_frame;    // 0x44
  f32 interval;       // 0x48
  f32 ltime;          // 0x4c
  u32 flags;          // 0x50
  u32 pad54;
  f32 prev_eval_time; // 0x58
  u16 anim_index;     // 0x5c
  u16 special_index;  // 0x5e
};
struct Special738160 {
  u8 pad0[0x70];
  f32 tx, ty, tz; // 0x70
  u8 pad7c[0xb8 - 0x7c];
  u32 flags; // 0xb8
  u8 padbc[0xd0 - 0xbc];
};
struct Display738160 {
  u8 pad0[0x70];
  Special738160 *specials; // 0x70
};
struct Gscn738160 {
  u8 pad0[0x48];
  i16 num_instances;         // 0x48
  i16 num_anims;             // 0x4a
  Instance738160 *instances; // 0x4c
  u8 *matrices;              // 0x50
  AnimHeader738160 **anims;  // 0x54
  u8 pad58[0x110 - 0x58];
  Display738160 *display; // 0x110
  u8 pad114[0x1e0 - 0x114];
  Lookup738160 *lookups; // 0x1e0
};

// from saga-pc nu2api/nu3d_includes.cpp (NuGScnUpdate)
// FUNCTION: LEGOBATMAN 0x00738160
extern "C" void NuGScnUpdate(NUGSCN_s *scene, f32 delta) {
  Gscn738160 *gscn = (Gscn738160 *)scene;
  u8 *matrix = gscn->matrices;
  f32 frame = 0.0f;
  if (gscn->anims == NULL) {
    return;
  }
  Display738160 *display = gscn->display;
  Instance738160 *instance = gscn->instances;
  if (gscn->lookups != NULL && ((i32 *)gscn->lookups)[-1] < 2) {
    gscn->lookups = NULL;
  }
  for (i32 i = 0; i < gscn->num_instances; ++i, ++instance, matrix += 0x40) {
    i32 visible = 1;
    if (instance->anim_index >= gscn->num_anims) {
      continue;
    }
    Special738160 *special = &display->specials[instance->special_index];
    if ((special->flags & 2) == 0) {
      visible = 0;
    }
    Lookup738160 *lookup = NULL;
    if ((instance->flags >> 22) != 0 && gscn->lookups != NULL) {
      lookup = &gscn->lookups[(instance->flags >> 22) - 1];
    } else if (!visible) {
      continue;
    }
    AnimHeader738160 *anim = gscn->anims[instance->anim_index];
    f32 end_frame;
    if (anim != NULL) {
      if ((anim->magic & 0xffffff00) == 0x414e4900) {
        if (anim->frames != 0) {
          end_frame = (f32)(i32)anim->frames;
        } else {
          end_frame = (f32)(anim->length_b + anim->length_a);
        }
      } else {
        end_frame = *(f32 *)anim;
      }
    } else if (lookup != NULL) {
      end_frame = (f32)lookup->end_frame;
    } else {
      continue;
    }
    if (end_frame == 0.0f) {
      continue;
    }
    if ((instance->flags & 1) != 0) {
      instance->ltime = delta * instance->tfactor + instance->ltime;
      if ((instance->flags & 4) != 0 &&
          instance->ltime >= instance->first_frame) {
        instance->flags &= ~4u;
        instance->ltime -= instance->first_frame - 1.0f;
      }
      if ((instance->flags & 4) == 0) {
        if (instance->ltime >= instance->interval + end_frame) {
          if ((instance->flags & 8) != 0) {
            // Floored through a pointer: by name, the period is kept across
            // the call.
            f32 *repeats = &frame;
            frame = (instance->ltime - 1.0f) /
                    (instance->interval + end_frame - 1.0f);
            *repeats = NuFloorF(frame);
            f32 elapsed = (instance->interval + end_frame - 1.0f) * *repeats;
            instance->ltime -= elapsed;
            frame = instance->ltime;
          } else {
            instance->flags &= ~1u;
            instance->ltime = end_frame;
            frame = end_frame;
          }
        } else if (instance->ltime > end_frame) {
          frame = end_frame;
        } else if (instance->ltime < 1.0f) {
          instance->flags &= ~1u;
          instance->ltime = 1.0f;
          frame = 1.0f;
        } else {
          frame = instance->ltime;
        }
        if ((instance->flags & 2) != 0) {
          frame = end_frame + 1.0f - frame;
        }
      }
    } else {
      frame = instance->ltime;
    }
    if (frame != instance->prev_eval_time) {
      if (lookup != NULL) {
        u32 flags = instance->flags;
        u8 index = (u8)(flags >> 14);
        u8 value;
        i32 changed =
            StateAnimEvaluate2((state_anim_s *)lookup, &index, &value, frame);
        instance->flags = (flags & ~0x3fc000u) | ((u32)index << 14);
        if (changed != 0) {
          u8 shown = value;
          i32 special_index = instance->special_index;
          if (special_index != 0xffff) {
            special = &display->specials[special_index];
            if (shown != 0) {
              special->flags |= 2;
            } else {
              special->flags &= ~2u;
            }
          }
          if (shown == 0) {
            anim = NULL;
          }
        }
      }
      if (anim != NULL) {
        FUN_0072d640((Unk0072d640Anim *)anim, 0, frame, (numtx_s *)matrix);
      }
      instance->prev_eval_time = frame;
    }
    if (anim != NULL) {
      NuMtxCopyRaw(instance->m, (f32 *)matrix);
      instance->tx += special->tx;
      instance->ty += special->ty;
      instance->tz += special->tz;
    }
  }
}

struct Gscn738510 { // size 0x25c
  u8 pad0[0x40];
  Gscn738510 **copies; // 0x40
  u8 pad44[0x110 - 0x44];
  Scene733170 *display; // 0x110
  u8 pad114[0x25c - 0x114];
};

extern "C" i32 NuFileExtConvert(char *dest, char *path, i32 size);
struct Unk007325c0Obj;

// FUNCTION: LEGOBATMAN 0x00738510
Gscn738510 *FUN_00738510(VARIPTR *buf, VARIPTR end, char *name, i32 count) {
  u32 original = buf->addr;
  Gscn738510 *scene = (Gscn738510 *)FUN_00731b70(name, &buf->addr, end, 0);
  if (scene == 0 || count == 1)
    return scene;
  Gscn738510 **copies = (Gscn738510 **)((buf->addr + 0x1f) & 0xffffffe0);
  buf->addr = ((buf->addr + 0x1f) & 0xffffffe0) + count * 4;
  i32 i;
  for (i = 0; i < count - 1; i++) {
    copies[i] = (Gscn738510 *)((buf->addr + 0x1f) & 0xffffffe0);
    buf->addr = ((buf->addr + 0x1f) & 0xffffffe0) + sizeof(Gscn738510);
  }
  if (buf->addr > end.addr) {
    NuGScnRemove((Unk007325c0Obj *)scene);
    buf->addr = original;
    Unk_006fcea0(name);
    return 0;
  }
  for (i = 0; i < count - 1; i++) {
    *copies[i] = *scene;
    copies[i]->display = NuDisplaySceneClone(scene->display, buf, end);
    if (copies[i]->display == 0) {
      for (i32 j = 0; j < i; j++)
        FUN_00720900((nudisplay_scene_view_s *)copies[j]->display);
      NuGScnRemove((Unk007325c0Obj *)scene);
      buf->addr = original;
      Unk_006fcea0(name);
      return 0;
    }
    copies[i]->display->p78 = (Unk78_733170 *)copies[i];
  }
  copies[count - 1] = 0;
  scene->copies = copies;
  return scene;
}

// FUNCTION: LEGOBATMAN 0x007386b0
void *FUN_007386b0(void *unused, Pool00734d00 *pool) { return pool->Alloc(); }

// SYNTHETIC: LEGOBATMAN 0x007386c0 NuMotionFilterGen::`scalar deleting destructor'

// Out of line in unk_00728fe0.cpp and numainfilter_gen_unk.cpp.
inline NuMotionAccumFilter::NuMotionAccumFilter() {}
inline NuSpeedBlurFilter::NuSpeedBlurFilter() {}
inline NuDeferredFilter::NuDeferredFilter() {}
inline NuCopyFilter::NuCopyFilter() {}

inline void *operator new(size_t, void *p) { return p; }

// GLOBAL: LEGOBATMAN 0x029f1960
extern u32 NuPostEffectInitialisedFlags;

// GLOBAL: LEGOBATMAN 0x029f464c
u32 g_unk029f464c;
// GLOBAL: LEGOBATMAN 0x029f4654
u32 g_unk029f4654;
// GLOBAL: LEGOBATMAN 0x029f82b0
f32 g_unk029f82b0[16];
// GLOBAL: LEGOBATMAN 0x029f3e04
extern NuPostFilterGen *g_unk029f3e04;
// GLOBAL: LEGOBATMAN 0x029f3e08
extern NuPostFilterGen *g_unk029f3e08;
// GLOBAL: LEGOBATMAN 0x029f3e0c
extern NuPostFilterGen *g_unk029f3e0c;
// GLOBAL: LEGOBATMAN 0x029f3e10
extern NuPostFilterGen *motionAccumFilter;
// GLOBAL: LEGOBATMAN 0x029f3e14
extern NuPostFilterGen *g_unk029f3e14;
// GLOBAL: LEGOBATMAN 0x029f3e18
extern NuPostFilterGen *g_unk029f3e18;
// GLOBAL: LEGOBATMAN 0x029f3e1c
extern NuPostFilterGen *g_unk029f3e1c;
// GLOBAL: LEGOBATMAN 0x029f3e20
extern NuPostFilterGen *g_unk029f3e20;
// GLOBAL: LEGOBATMAN 0x029f3e24
extern NuPostFilterGen *g_unk029f3e24;
// GLOBAL: LEGOBATMAN 0x029f3e28
extern u32 g_unk029f3e28;
// GLOBAL: LEGOBATMAN 0x029df984
extern u32 g_unk029df984;
// GLOBAL: LEGOBATMAN 0x029f2d98
extern u32 g_unk029f2d98;
// GLOBAL: LEGOBATMAN 0x029f3dfc
extern i32 NuPostEffectsRan;
// GLOBAL: LEGOBATMAN 0x029f3e00
extern u8 NuPostLastFrameEffect;
i32 Unk_006e47a0(void);
void FUN_006f6f50(u32 a, u32 b);

#define PFPTR g_unk029f464c
#define PFALIGN (PFPTR = (PFPTR + 15) & ~15u)

// FUNCTION: LEGOBATMAN 0x007386e0
void FUN_007386e0(u32 flags, u32 *time, i32 arg2) {
  u32 w = ((u32)PS2_REZ_W);
  u32 h = ((u32)PS2_REZ_H);
  NuPostEffectInitialisedFlags = flags;
  if (flags & 0xc) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x168;
    NuPostFilterGen *r = m ? new (m) NuMainFilter() : 0;
    g_unk029f3e04 = r;
  }
  if (flags & 0x10) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0xbc;
    NuPostFilterGen *r = m ? new (m) NuMotionFilter() : 0;
    g_unk029f3e0c = r;
    g_unk029f3e28 |= 0x20;
  }
  if (flags & 0x40) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0xb0;
    NuPostFilterGen *r = m ? new (m) NuMotionAccumFilter() : 0;
    motionAccumFilter = r;
  }
  if (flags & 0x80) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x20;
    NuPostFilterGen *r = m ? new (m) NuSpeedBlurFilter() : 0;
    g_unk029f3e14 = r;
  }
  if (flags & 0x200) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x1c;
    NuPostFilterGen *r = m ? new (m) NuProcessColourFilter() : 0;
    g_unk029f3e18 = r;
  }
  if (flags & 0x400) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x218;
    NuPostFilterGen *r = m ? new (m) NuSSAOFilter() : 0;
    g_unk029f3e1c = r;
  }
  if (flags & 0x100) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x28;
    NuPostFilterGen *r = m ? new (m) NuEdgeAAFilter() : 0;
    g_unk029f3e20 = r;
  }
  if (flags & 0x20) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x54;
    NuPostFilterGen *r = m ? new (m) NuDeferredFilter() : 0;
    g_unk029f3e08 = r;
    g_unk029f3e28 |= 0x10;
  }
  PFALIGN;
  void *m = (void *)PFPTR;
  PFPTR += 0x10;
  NuPostFilterGen *r = m ? new (m) NuCopyFilter() : 0;
  g_unk029f3e24 = r;
  g_unk029df984 = *time;
  Unk_006e4790((i32)time, arg2);
  FUN_006f6f50(w, h);
  if (flags & 0xc) {
    g_unk029f3e04->initTextureResources(w, h);
  }
  if (flags & 0x10) {
    g_unk029f3e0c->initTextureResources(w, h);
  }
  if (flags & 0x40) {
    motionAccumFilter->initTextureResources(w, h);
  }
  if (flags & 0x80) {
    g_unk029f3e14->initTextureResources(w, h);
  }
  if (flags & 0x200) {
    g_unk029f3e18->initTextureResources(w, h);
  }
  if (flags & 0x400) {
    g_unk029f3e1c->initTextureResources(w, h);
  }
  if (flags & 0x100) {
    g_unk029f3e20->initTextureResources(w, h);
  }
  if (flags & 0x20) {
    g_unk029f3e08->initTextureResources(w, h);
  }
  g_unk029f3e24->initTextureResources(w, h);
  Unk_006e47a0();
  u32 now = *time;
  g_unk029f2d98 = now;
  now -= g_unk029df984;
  NuErrorUnk006fced0((f32)now * 9.5367431640625e-07);
  InitPostFilterPrograms(time, arg2, w, h);
  if (flags & 0xc) {
    g_unk029f3e04->initResources();
  }
  if (flags & 0x10) {
    g_unk029f3e0c->initResources();
  }
  if (flags & 0x40) {
    motionAccumFilter->initResources();
  }
  if (flags & 0x80) {
    g_unk029f3e14->initResources();
  }
  if (flags & 0x200) {
    g_unk029f3e18->initResources();
  }
  if (flags & 0x400) {
    g_unk029f3e1c->initResources();
  }
  if (flags & 0x100) {
    g_unk029f3e20->initResources();
  }
  if (flags & 0x20) {
    g_unk029f3e08->initResources();
  }
  g_unk029f3e24->initResources();
  NuPostEffectsRan = 0;
  NuPostLastFrameEffect = 0;
}

// SYNTHETIC: LEGOBATMAN 0x00738b70 NuMotionFilter::`scalar deleting destructor'

Pool00734d00 g_pool029f5580;

struct Unk738fb0 {
  u8 pad0[0xc0 - 0x0];
  f32 f0c0; // 0xc0
  f32 f0c4; // 0xc4
  u8 padc8[0xd0 - 0xc8];
  f32 f0d0; // 0xd0
  u8 padd4[0x240 - 0xd4];
  i32 f240; // 0x240
  u8 pad244[0x284 - 0x244];
  i32 e[2]; // 0x284
  u8 pad28c[0x2cc - 0x28c];
  i32 f2cc; // 0x2cc
  Unk738fb0 *FUN_00738fb0();
};

// The array at 0x029e6384 and the count after it, one object: the count is
// read again after each store into the array.
struct DynList738df0 {
  int items[32];
  int count;
};

// GLOBAL: LEGOBATMAN 0x029f3f2c
extern f32 nuqfnt_space_width;
// GLOBAL: LEGOBATMAN 0x009a6dc8
extern f32 qfnt_len_scale;
// GLOBAL: LEGOBATMAN 0x009a6dcc
extern f32 qfnt_height_scale;
// GLOBAL: LEGOBATMAN 0x009a6dc0
extern f32 qfnt_rezscale_w;
// GLOBAL: LEGOBATMAN 0x009a6dc4
extern f32 qfnt_rezscale_h;
// GLOBAL: LEGOBATMAN 0x029f3f24
extern f32 qfnt_offscale_x;
// GLOBAL: LEGOBATMAN 0x029f3f28
extern f32 g_unk029f3f28;
// GLOBAL: LEGOBATMAN 0x029f3f34
extern i32 g_unk029f3f34;
// GLOBAL: LEGOBATMAN 0x009a2334
i32 g_unk009a2334 = 1;

extern i32 NuRndrDoingScreenGrab;
extern i32 NuQFntCSModeStack[16];
extern i32 NuQFntCSModeStackIndex;
i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntSetColour2d(VUFNT *font, u32 colour);
extern "C" int sprintf(char *, const char *, ...);

struct VuFntHead00738b90 {
  u8 pad[0x1c];
  f32 space_width; // 0x1c
  i32 mode;        // 0x20
};

// NuQFntPushCoordinateSystem (lives in nu3d_includes.cpp) with the
// NuQFNT_CS_SIXTEENTHS case of NuQFntSetCoordinateSystem folded in.
static __forceinline void PushCoordinateSystemSixteenths00738b90() {
  if (NuQFntCSModeStackIndex < 16) {
    NuQFntCSModeStack[NuQFntCSModeStackIndex++] = g_unk029f3f34;
  }
  g_unk029f3f34 = 1;
  qfnt_rezscale_h = qfnt_rezscale_w = 0.0625f;
  g_unk029f3f28 = qfnt_offscale_x = 0.0f;
  qfnt_height_scale = qfnt_len_scale = 16.0f;
}

static inline void SetFont00738b90(VUFNT *font) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    ((VuFntHead00738b90 *)font)->mode = 1;
    nuqfnt_space_width = ((VuFntHead00738b90 *)font)->space_width;
  }
}

// FUNCTION: LEGOBATMAN 0x00738b90
void OcclusionManager::RenderStats() const {
  if (!initialized || !enabled || NuRndrDoingScreenGrab != 0) {
    return;
  }
  NuQFntPushPrintMode(2);
  PushCoordinateSystemSixteenths00738b90();
  SetFont00738b90(system_qfont);
  NuQFntSetScale(system_qfont, 0.7f, 0.7f);
  NuQFntSetPointSize(system_qfont, 0.7f, 0.7f);
  NuQFntMove2d((QFNTFILE *)system_qfont, 112.0f, 112.0f, 0.0f);
  NuQFntSetColour2d(system_qfont, 0x80000000);
  char text[256];
  sprintf(text, "Occluders : %2d, Queries : %2d, Occluded : %2d, Visible : %2d",
          current_set->count, query_count, occluded_count,
          query_count - occluded_count);
  NuQFntPrint2dU(system_qfont, text);
  NuQFntMove2d((QFNTFILE *)system_qfont, 112.0 - qfnt_len_scale,
               112.0 - qfnt_height_scale, 0.0f);
  NuQFntSetColour2d(system_qfont, 0xff00ffff);
  NuQFntPrint2dU(system_qfont, text);
  if (NuQFntCSModeStackIndex > 0) {
    NuQFntSetCoordinateSystem(NuQFntCSModeStack[--NuQFntCSModeStackIndex]);
  }
  if (NuQFntModeStackIndex > 0) {
    NuQFntMode = NuQFntModeStack[--NuQFntModeStackIndex];
  }
  if (g_unk009a2334 != 0) {
    current_set->RenderOccluders(false);
  }
}

// FUNCTION: LEGOBATMAN 0x00738dc0
void FUN_00738dc0() { g_OcclusionManager.RenderStats(); }

// FUNCTION: LEGOBATMAN 0x00738dd0
void FUN_00738dd0(Unk736ba0 *self, void *camera_ptr, f32 *splits, i32 count) {
  self->FUN_00736ba0(camera_ptr, splits, count);
}

// FUNCTION: LEGOBATMAN 0x00738df0
void FUN_00738df0() {
  for (int i = 0; i != 20; i++) {
    DynLight738df0 *l = &((DynLight738df0 *)&g_dynamicLights)[i];
    if (((char *)&g_dynamicLightUsed)[i] && l->f4 && l->f12e4 == 0) {
      if (l->f0 == 0) {
        g_unk029e6380.nuspecial_shadow_manager = l;
      } else {
        (*(DynList738df0 *)&g_unk029e6380.f_4).items[(*(DynList738df0 *)&g_unk029e6380.f_4).count] = (int)l;
        (*(DynList738df0 *)&g_unk029e6380.f_4).count++;
      }
      l->f12e4 = 1;
      ((Frustum00736e20 *)l)->FUN_00737020();
    }
  }
}

struct __declspec(align(16)) ClipV4 {
  f32 x, y, z, w;
  void SumTo(ClipV4 *r, const ClipV4 *o) const {
    r->x = x + o->x;
    r->y = y + o->y;
    r->z = z + o->z;
  }
  void Set(f32 v) {
    x = v;
    y = v;
    z = v;
    w = v;
  }
  ClipV4 &operator=(const ClipV4 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
    return *this;
  }
};
struct ClipV3 {
  f32 x, y, z;
};
struct ClipBox00738e60 {
  ClipV4 mn;
  ClipV4 mx;
};

// Local copies of the vec4 min/max statics of unk_007040c0.cpp (register
// convention only reproduces with a same-TU definition).
__declspec(noinline) static ClipV4 *ClipVec4Min(ClipV4 *out, const ClipV4 *a,
                                                const ClipV4 *b) {
  struct {
    f32 x, y, z, w;
  } r;
  r.w = a->w < b->w ? a->w : b->w;
  r.z = a->z < b->z ? a->z : b->z;
  r.y = a->y < b->y ? a->y : b->y;
  r.x = a->x < b->x ? a->x : b->x;
  out->x = r.x;
  out->y = r.y;
  out->z = r.z;
  out->w = r.w;
  return out;
}
__declspec(noinline) static ClipV4 *ClipVec4Max(ClipV4 *out, const ClipV4 *a,
                                                const ClipV4 *b) {
  struct {
    f32 x, y, z, w;
  } r;
  r.w = a->w > b->w ? a->w : b->w;
  r.z = a->z > b->z ? a->z : b->z;
  r.y = a->y > b->y ? a->y : b->y;
  r.x = a->x > b->x ? a->x : b->x;
  out->x = r.x;
  out->y = r.y;
  out->z = r.z;
  out->w = r.w;
  return out;
}

struct ClipLight738e60 {
  i32 type;
  char pad04[0x2e0 - 4];
  ClipBox00738e60 boxes[1]; // stride 0x2d0
  char pad300[0x1260 - 0x300];
  i32 count;
  int FUN_00738e60(ClipV4 *a, ClipV4 *b);
  int FUN_00735180(ClipV4 *a, ClipV4 *b);
  int FUN_00736250(ClipV4 *a, ClipV4 *b);
};
class PCFrustumClipSet {
public:
  bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);
};

// GLOBAL: LEGOBATMAN 0x009a2338
f32 g_unk009a2338 = 0.02f;
// GLOBAL: LEGOBATMAN 0x009a233c
f32 g_unk009a233c = 0.005f;

void FUN_00688a70(NUMTX *mtx, f32 w, f32 h, f32 n, f32 f);
// GLOBAL: LEGOBATMAN 0x009a2340
f32 g_unk009a2340 = 110.0f;

static inline void ClipSubTo(NUVEC *r, const NUVEC *a, const NUVEC *b) {
  r->x = a->x - b->x;
  r->y = a->y - b->y;
  r->z = a->z - b->z;
}
static inline void ClipAddTo(NUVEC *r, const NUVEC *a, const NUVEC *b) {
  r->x = a->x + b->x;
  r->y = a->y + b->y;
  r->z = a->z + b->z;
}
static inline void ClipHalf(NUVEC *r, const NUVEC *a) {
  r->x = a->x * 0.5;
  r->y = a->y * 0.5;
  r->z = a->z * 0.5;
}
static inline f32 ClipLenSq(const NUVEC *a) {
  return (a->x * a->x) + (a->y * a->y) + (a->z * a->z);
}
static inline f32 ClipFabs(f32 v) {
  f32 rv;
  *(i32 *)&rv = *(i32 *)&v & 0x7fffffff;
  return rv;
}

struct ClipShadowItem { // stride 0x2d0
  NUMTX view;
  NUMTX proj;     // 0x40
  NUMTX viewproj; // 0x80
  f32 fc0;
  f32 fc4;
  char padc8[0x160 - 0xc8];
  ClipV4 mn; // 0x160
  ClipV4 mx; // 0x170
  char pad180[0x2d0 - 0x180];
};
struct ClipSpotLight { // ClipLight738e60 of type 1
  i32 type;
  char pad04[0xc];
  NUVEC pos; // 0x10
  char pad1c[0x34 - 0x1c];
  f32 range; // 0x34
  char pad38[0x180 - 0x38];
  ClipShadowItem items[6]; // 0x180
  i32 count;               // 0x1260
};

// Finds or makes the shadow frustum of a point light that covers the box a-b;
// returns the bit of the frustum used, 0 when there is none.
// FUNCTION: LEGOBATMAN 0x00735180
int ClipLight738e60::FUN_00735180(ClipV4 *a, ClipV4 *b) {
  ClipSpotLight *light = (ClipSpotLight *)this;
  ClipV4 corner[8];
  corner[0].x = a->x;
  corner[0].y = a->y;
  corner[0].z = a->z;
  corner[0].w = 1.0f;
  corner[1].x = a->x;
  corner[1].y = b->y;
  corner[1].z = a->z;
  corner[1].w = 1.0f;
  corner[2].x = b->x;
  corner[2].y = b->y;
  corner[2].z = a->z;
  corner[2].w = 1.0f;
  corner[3].x = b->x;
  corner[3].y = a->y;
  corner[3].z = a->z;
  corner[3].w = 1.0f;
  corner[4].x = a->x;
  corner[4].y = a->y;
  corner[4].z = b->z;
  corner[4].w = 1.0f;
  corner[5].x = a->x;
  corner[5].y = b->y;
  corner[5].z = b->z;
  corner[5].w = 1.0f;
  corner[6].x = b->x;
  corner[6].y = b->y;
  corner[6].z = b->z;
  corner[6].w = 1.0f;
  corner[7].x = b->x;
  corner[7].y = a->y;
  corner[7].z = b->z;
  corner[7].w = 1.0f;

  f32 range_sq = light->range * light->range;
  i32 i;
  bool in_range = false;
  for (i = 0; i != 8; i++) {
    ClipV4 d;
    ClipSubTo((NUVEC *)&d, (NUVEC *)&corner[i], &light->pos);
    f32 dist_sq = ClipLenSq((NUVEC *)&d);
    if (dist_sq < range_sq) {
      in_range = true;
      break;
    }
  }
  if (!in_range) {
    return 0;
  }

  {
    ClipV4 sum;
    ClipAddTo((NUVEC *)&sum, (NUVEC *)a, (NUVEC *)b);
    ClipV4 centre;
    ClipHalf((NUVEC *)&centre, (NUVEC *)&sum);
    ClipV4 dir;
    dir.x = centre.x - light->pos.x;
    dir.y = centre.y - light->pos.y;
    dir.z = centre.z - light->pos.z;
    NuVecNorm((nuvec_s *)&dir, (nuvec_s *)&dir);
    dir.w = 1.0f;
    f32 step = light->range / 3.0;
    dir.x = step * dir.x;
    dir.y = step * dir.y;
    dir.z = step * dir.z;
    NUVEC pts[8];
    for (i = 0; i != 8; i++) {
      pts[i] = *(NUVEC *)&corner[i];
    }
    if (FUN_00716930((nuvec_s *)pts, 8, NULL)) {
      bool visible = false;
      for (i = 0; i != 3; i++) {
        for (i32 k = 0; k != 8; k++) {
          pts[k].x += dir.x;
          pts[k].y += dir.y;
          pts[k].z += dir.z;
        }
        if (!FUN_00716930((nuvec_s *)pts, 8, NULL)) {
          visible = true;
          break;
        }
      }
      if (!visible) {
        return 0;
      }
    }
  }

  f32 fov = g_unk009a2340;
  f32 half = fov * 0.5;
  f32 tangent = NuSinApprox((i32)(half * 182.04444885253906)) /
                NuSinApprox(0x4000 - (i32)(half * -182.04444885253906));
  i32 best = -1;
  NUMTX best_view;
  NUMTX best_proj;
  NUMTX best_viewproj;
  for (i = 0; i != light->count; i++) {
    ClipShadowItem *it = &light->items[i];
    ClipV4 t0;
    ClipV4 t1;
    ClipV4 sum;
    ClipVec4Max(&t1, &it->mx, b)->SumTo(&sum, ClipVec4Min(&t0, &it->mn, a));
    ClipV4 at;
    at.x = sum.x * 0.5;
    at.y = sum.y * 0.5;
    at.z = sum.z * 0.5;
    NUVEC up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    NUMTX view;
    NuMtxLookAtD3D(&view, &light->pos, (NUVEC *)&at, &up);
    NUMTX proj;
    FUN_006889b0(&proj, fov, 1.0f, 1.0f, 100.0f);
    NUMTX viewproj;
    NuMtxMulH(&viewproj, &view, &proj);
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k != 8; k++) {
      ClipV4 p;
      NuVec4MtxTransformH((nuvec4_s *)&p, (const nuvec4_s *)&corner[k],
                          &viewproj);
      if (p.w < 0.0f) {
        mx.w = -1.0f;
        break;
      }
      p.x /= p.w;
      p.y /= p.w;
      p.z /= p.w;
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &p);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &p);
    }
    if (mx.w <= 0.0f) {
      continue;
    }
    if (mn.w <= 0.0f) {
      return 0;
    }
    if (mx.x > 1.0f || mx.y > 1.0f || mn.x < -1.0f || mn.y < -1.0f) {
      continue;
    }
    ClipV4 mn2;
    ClipV4 mx2;
    mn2.Set(3.4028234663852886e+38f);
    mx2.Set(-3.4028234663852886e+38f);
    ClipV4 corner2[8];
    corner2[0].x = it->mn.x;
    corner2[0].y = it->mn.y;
    corner2[0].z = it->mn.z;
    corner2[0].w = 1.0f;
    corner2[1].x = it->mn.x;
    corner2[1].y = it->mx.y;
    corner2[1].z = it->mn.z;
    corner2[1].w = 1.0f;
    corner2[2].x = it->mx.x;
    corner2[2].y = it->mx.y;
    corner2[2].z = it->mn.z;
    corner2[2].w = 1.0f;
    corner2[3].x = it->mx.x;
    corner2[3].y = it->mn.y;
    corner2[3].z = it->mn.z;
    corner2[3].w = 1.0f;
    corner2[4].x = it->mn.x;
    corner2[4].y = it->mn.y;
    corner2[4].z = it->mx.z;
    corner2[4].w = 1.0f;
    corner2[5].x = it->mn.x;
    corner2[5].y = it->mx.y;
    corner2[5].z = it->mx.z;
    corner2[5].w = 1.0f;
    corner2[6].x = it->mx.x;
    corner2[6].y = it->mx.y;
    corner2[6].z = it->mx.z;
    corner2[6].w = 1.0f;
    corner2[7].x = it->mx.x;
    corner2[7].y = it->mn.y;
    corner2[7].z = it->mx.z;
    corner2[7].w = 1.0f;
    for (i32 k = 0; k != 8; k++) {
      ClipV4 p;
      NuVec4MtxTransformH((nuvec4_s *)&p, (const nuvec4_s *)&corner2[k],
                          &viewproj);
      if (p.w < 0.0f) {
        mn2.w = -1.0f;
        break;
      }
      p.x /= p.w;
      p.y /= p.w;
      p.z /= p.w;
      ClipV4 lo;
      mn2 = *ClipVec4Min(&lo, &mn2, &p);
      ClipV4 hi;
      mx2 = *ClipVec4Max(&hi, &mx2, &p);
    }
    if (mn2.w <= 0.0f) {
      continue;
    }
    if (mx2.x > 1.0f || mx2.y > 1.0f || mn2.x < -1.0f || mn2.y < -1.0f) {
      continue;
    }
    f32 mw = MAX(MAX(mx2.x, mx.x), MAX(ClipFabs(mn2.x), ClipFabs(mn.x)));
    f32 mh = MAX(MAX(mx2.y, mx.y), MAX(ClipFabs(mn2.y), ClipFabs(mn.y)));
    f32 w = mw * tangent;
    f32 h = mh * tangent;
    f32 zn = MAX(0.05f, MIN(mn2.w, mn.w));
    w *= zn;
    h *= zn;
    f32 zf = MAX(mx2.w, mx.w);
    FUN_00688a70(&proj, w * 2.0, h * 2.0, zn, zf);
    if (best >= 0) {
      f32 size = 1.0f / MIN(proj.m00, proj.m11);
      f32 best_size = 1.0f / MIN(best_proj.m00, best_proj.m11);
      if (!(size < best_size)) {
        continue;
      }
    }
    best = i;
    best_view = view;
    best_proj = proj;
    NuMtxMulH(&best_viewproj, &best_view, &best_proj);
  }

  if (best == -1) {
    best = light->count++;
    if (light->count >= 6) {
      light->count--;
      return 0;
    }
    {
      ClipV4 sum;
      sum.x = a->x + b->x;
      sum.y = a->y + b->y;
      sum.z = a->z + b->z;
      ClipV4 at;
      at.x = sum.x * 0.5;
      at.y = sum.y * 0.5;
      at.z = sum.z * 0.5;
      NUVEC up;
      up.x = 0.0f;
      up.y = 1.0f;
      up.z = 0.0f;
      NuMtxLookAtD3D(&light->items[best].view, &light->pos, (NUVEC *)&at, &up);
    }
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k != 8; k++) {
      ClipV4 p;
      NuVec4MtxTransform((nuvec4_s *)&p, (NUVEC *)&corner[k],
                         &light->items[best].view);
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &p);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &p);
    }
    f32 zn = MAX(0.05f, mn.z);
    f32 w = mx.x - mn.x;
    f32 h = mx.y - mn.y;
    f32 ratio = MAX(w, h) * 0.5 / zn;
    if (ratio > tangent) {
      light->count--;
      return 0;
    }
    FUN_00688a70(&light->items[best].proj, w, h, zn, light->range);
    NuMtxMulH(&light->items[best].viewproj, &light->items[best].view,
              &light->items[best].proj);
    *((u32 **)NuDisplayListStreamCursor) =
        (u32 *)(((u32) * ((u32 **)NuDisplayListStreamCursor) + 15) & ~15);
    VARIPTR end = *(VARIPTR *)(u32 *)&g_unk029ee87c;
    ((Unk72b080 *)&light->items[best])
        ->FUN_0072b080((u32 *)((u32 **)NuDisplayListStreamCursor), end);
    light->items[best].fc0 = g_unk009a2338;
    light->items[best].fc4 = g_unk009a233c;
  } else {
    ClipShadowItem *it = &light->items[best];
    it->view = best_view;
    it->proj = best_proj;
    it->viewproj = best_viewproj;
  }
  ClipShadowItem *it = &light->items[best];
  {
    ClipV4 lo;
    it->mn = *ClipVec4Min(&lo, &it->mn, a);
  }
  {
    ClipV4 hi;
    it->mx = *ClipVec4Max(&hi, &it->mx, b);
  }
  return 1 << best;
}

// FUNCTION: LEGOBATMAN 0x00736250
int ClipLight738e60::FUN_00736250(ClipV4 *a, ClipV4 *b) {
  ClipV4 corner[8];
  NUMTX view;
  NUMTX proj;
  i32 best = -1;
  bool refit = false;

  corner[0].x = a->x;
  corner[0].y = a->y;
  corner[0].z = a->z;
  corner[0].w = 1.0f;
  corner[1].x = a->x;
  corner[1].y = b->y;
  corner[1].z = a->z;
  corner[1].w = 1.0f;
  corner[2].x = b->x;
  corner[2].y = b->y;
  corner[2].z = a->z;
  corner[2].w = 1.0f;
  corner[3].x = b->x;
  corner[3].y = a->y;
  corner[3].z = a->z;
  corner[3].w = 1.0f;
  corner[4].x = a->x;
  corner[4].y = a->y;
  corner[4].z = b->z;
  corner[4].w = 1.0f;
  corner[5].x = a->x;
  corner[5].y = b->y;
  corner[5].z = b->z;
  corner[5].w = 1.0f;
  corner[6].x = b->x;
  corner[6].y = b->y;
  corner[6].z = b->z;
  corner[6].w = 1.0f;
  corner[7].x = b->x;
  corner[7].y = a->y;
  corner[7].z = b->z;
  corner[7].w = 1.0f;

  for (i32 i = 0; i != count; i++) {
    char *it = (char *)this + 0x180 + i * 0x2d0;
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k < 8; k++) {
      ClipV4 v;
      NuVecMtxTransform((nuvec_s *)&v, (nuvec_s *)&corner[k], (numtx_s *)it);
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &v);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &v);
    }
    mx.z += 20.0;
    f32 sx = 1.0f / *(f32 *)(it + 0x40);
    f32 sy = 1.0f / *(f32 *)(it + 0x54);
    if (mn.x >= -sx && mn.y >= -sy && mx.x <= sx && mx.y <= sy) {
      best = i;
      refit = false;
      f32 zn = -*(f32 *)(it + 0x78) / *(f32 *)(it + 0x68);
      f32 zf = zn + 1.0f / *(f32 *)(it + 0x68);
      f32 z0 = MIN(zn, mn.z);
      f32 z1 = MAX(zf, mx.z);
      NuMtxSetOrthoD3D((numtx_s *)(it + 0x40), -sx, sx, -sy, sy, z0, z1);
      break;
    }
    f32 w = MAX(mx.x, sx) - MIN(mn.x, -sx);
    f32 h = MAX(mx.y, sy) - MIN(mn.y, -sy);
    if (MAX(w, h) < 10.0f) {
      if (best >= 0) {
        f32 current = 2.0 / MIN(proj.m00, proj.m11);
        if (!(MAX(w, h) < current)) {
          continue;
        }
      }
      best = i;
      refit = true;
      f32 zn = -*(f32 *)(it + 0x78) / *(f32 *)(it + 0x68);
      f32 zf = zn + 1.0f / *(f32 *)(it + 0x68);
      f32 z0 = MIN(zn, mn.z);
      f32 z1 = MAX(zf, mx.z);
      view = *(NUMTX *)it;
      view.m30 -=
          (MAX(mx.x - sx, 0.0f) + (mn.x + sx < 0.0f ? sx + mn.x : 0.0f)) * 0.5;
      view.m31 -= (MAX(mx.y - sy, 0.0f) + MIN(mn.y + sy, 0.0f)) * 0.5;
      NuMtxSetOrthoD3D(&proj, -w * 0.5, w * 0.5, -h * 0.5, h * 0.5, z0, z1);
    }
  }

  if (best == -1) {
    best = count;
    count = best + 1;
    if (count >= 6) {
      count--;
      return 0;
    }
    char *it = (char *)this + 0x180 + best * 0x2d0;
    {
      ClipV4 sum;
      sum.x = a->x + b->x;
      sum.y = a->y + b->y;
      sum.z = a->z + b->z;
      ClipV4 c;
      c.x = sum.x * 0.5;
      c.y = sum.y * 0.5;
      c.z = sum.z * 0.5;
      f32 *dir = (f32 *)((char *)this + 0x20);
      ClipV4 back;
      back.x = dir[0] * 100.0;
      back.y = dir[1] * 100.0;
      back.z = dir[2] * 100.0;
      ClipV4 eye;
      eye.x = c.x - back.x;
      eye.y = c.y - back.y;
      eye.z = c.z - back.z;
      ClipV4 up;
      up.x = 0.0f;
      up.y = 1.0f;
      up.z = 0.0f;
      NuMtxLookAtD3D((NUMTX *)it, (NUVEC *)&eye, (NUVEC *)&c, (NUVEC *)&up);
    }
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k < 8; k++) {
      ClipV4 v;
      NuVecMtxTransform((nuvec_s *)&v, (nuvec_s *)&corner[k], (numtx_s *)it);
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &v);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &v);
    }
    mx.z += 20.0;
    NuMtxSetOrthoD3D((numtx_s *)(it + 0x40), mn.x, mx.x, mn.y, mx.y, mn.z,
                     mx.z);
    NuMtxMulH((numtx_s *)(it + 0x80), (numtx_s *)it, (numtx_s *)(it + 0x40));
    *((u32 **)NuDisplayListStreamCursor) =
        (u32 *)(((u32) * ((u32 **)NuDisplayListStreamCursor) + 15) & ~15);
    VARIPTR end = *(VARIPTR *)(u32 *)&g_unk029ee87c;
    ((Unk72b080 *)it)
        ->FUN_0072b080((u32 *)((u32 **)NuDisplayListStreamCursor), end);
    *(f32 *)(it + 0xc0) = g_unk009a2338;
    *(f32 *)(it + 0xc4) = g_unk009a233c;
  } else if (refit) {
    char *it = (char *)this + 0x180 + best * 0x2d0;
    *(NUMTX *)it = view;
    *(NUMTX *)(it + 0x40) = proj;
    NuMtxMulH((numtx_s *)(it + 0x80), (numtx_s *)&view, (numtx_s *)&proj);
  }
  char *it = (char *)this + 0x180 + best * 0x2d0;
  {
    ClipV4 lo;
    *(ClipV4 *)(it + 0x160) = *ClipVec4Min(&lo, (ClipV4 *)(it + 0x160), a);
  }
  {
    ClipV4 hi;
    *(ClipV4 *)(it + 0x170) = *ClipVec4Max(&hi, (ClipV4 *)(it + 0x170), b);
  }
  return 1 << best;
}

// FUNCTION: LEGOBATMAN 0x00738e60
int ClipLight738e60::FUN_00738e60(ClipV4 *a, ClipV4 *b) {
  i32 i = 0;
  if (((char)g_PCSettings.shadows_enabled) == 0 ||
      g_PCSettings.shadow_method != 2) {
    return 0;
  }
  ClipV4 mn;
  i = 0;

  ClipV4 mx;
  ClipVec4Min(&mn, a, b);
  ClipVec4Max(&mx, a, b);
  if (type == 1) {
    return FUN_00735180(&mn, &mx);
  }
  if (type == 0 && g_unk00adf718 != 0 && g_unk00adf71c != 0) {
    return FUN_00736250(&mn, &mx);
  }
  i32 mask = 0;
  if (count != 0) {
    char *box = (char *)this + 0x2e8;
    do {
      if (((PCFrustumClipSet *)this)->TestBox((NUVEC *)&mn, (NUVEC *)&mx, i)) {
        ClipV4 t0;
        ClipV4 t1;
        ClipBox00738e60 *bx = (ClipBox00738e60 *)(box - 8);
        mask |= 1 << i;
        ClipV4 *r0 = ClipVec4Min(&t0, &bx->mn, &mn);
        bx->mn.x = r0->x;
        bx->mn.y = r0->y;
        bx->mn.z = r0->z;
        bx->mn.w = r0->w;
        ClipV4 *r1 = ClipVec4Max(&t1, &bx->mx, &mx);
        bx->mx.x = r1->x;
        bx->mx.y = r1->y;
        bx->mx.z = r1->z;
        bx->mx.w = r1->w;
      }
      i++;
      box += 0x2d0;
    } while (i != count);
  }
  return mask;
}

// FUNCTION: LEGOBATMAN 0x00738fb0
Unk738fb0 *Unk738fb0::FUN_00738fb0() {
  f0c0 = 0.01f;
  f2cc = 0;
  f240 = 0;
  f0c4 = 0.0f;
  f0d0 = 1.0f;
  i32 *p = e;
  for (int i = 2; i != 0; i--) {
    *(void **)(p + 2) = g_pool029f5580.Alloc();
    *p = 0;
    p++;
  }
  return this;
}

struct Item739020 {
  numtx_s m0;
  numtx_s proj;
  char pad80[0x2d0 - 0x80];
};

struct Unk739020Light {
  i32 type;
  u8 b4;
  u8 b5;
  u8 b6;
  u8 pad7[9];
  nuvec_s pos;
  u32 pad1c;
  nuvec_s dir;
  u32 pad2c;
  f32 f30, f34, f38, f3c, f40;
  i32 i44;
  nuvec_s colour;
  f32 f54, f58, f5c;
  numtx_s m60;
  char pad_a0[0x180 - 0xa0];
  Item739020 items[6];
  i32 count;
};

struct Vec4_739020 {
  f32 x, y, z, w;
};

struct Unk739020Out {
  i32 type;
  u8 b4, b5, pad6[2];
  nuvec_s pos;
  nuvec_s dir;
  Vec4_739020 tpos;
  nuvec_s tdir;
  u32 pad3c;
  f32 f40, f44, f48, f4c, f50;
  i32 i54;
  numtx_s inv;
  u8 b98;
  u8 pad99[3];
  nuvec_s colour;
  f32 fa8, fac, fb0;
  Vec4_739020 v_b4;
  f32 fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
  numtx_s sm;
  i32 count;
  i32 *arr;
  char padx[0x23c - 0x12c];
};

struct Src007396f0;
struct Unk707840Dest;
struct Unk707840Light;
static __declspec(noinline) void FUN_00707840(Unk707840Dest *dest,
                                              Unk707840Light *light, i32 face);
extern "C++" int NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);
void NuMtxGetPerspectiveD3D(numtx_s *m, f32 *fovy, f32 *aspect, f32 *zn,
                            f32 *zf);

static inline void SetCorner739020(nuvec_s *v, f32 x, f32 y, f32 z) {
  v->x = x;
  v->y = y;
  v->z = z;
}

#ifdef LB1_GOG
// Only the GOG build compiles this block: prototype changes must reach it too.
// 1 when no corner is inside the view on any axis.
static __forceinline i32 ClipCorners739020(nuvec_s *pts, i32 count,
                                           numtx_s *m) {
  for (i32 i = 0; i != count; i++) {
    Vec4_739020 p;
    NuVec4MtxTransform((nuvec4_s *)&p, (NUVEC *)&pts[i], (NUMTX *)m);
    if (ClipFabs(p.x / p.w) <= 1.0f || ClipFabs(p.y / p.w) <= 1.0f ||
        p.z >= 0.0f || p.z / p.w <= 1.0) {
      return 0;
    }
  }
  return 1;
}
#endif

// FUNCTION: LEGOBATMAN 0x00739020
void FUN_00739020(Unk739020Light *l, char **cursor, i32 arg, void **arr,
                  i32 *out) {
  *out = 0;
#ifndef LB1_GOG // GOG's does not clip the light's sphere
  f32 radius = l->f34;
  if (NuCameraClipTestSphere(&l->pos, radius, &numtx_identity)) {
    return;
  }
#endif
  if (l->b5 != 0) {
    Unk739020Out *d = (Unk739020Out *)(((u32)*cursor + 0xf) & ~0xf);
    *cursor = (char *)d + 0x23c;
    arr[*out] = d;
    *out += 1;
    d->type = 1;
    d->b4 = 1;
    d->b5 = 0;
    d->pos = l->pos;
    NuVecMtxTransform((nuvec_s *)&d->tpos, &l->pos, &l->m60);
    d->f40 = l->f30;
    d->f44 = l->f34;
    d->colour = l->colour;
    d->fa8 = l->f54;
    d->fac = l->f58;
    d->fb0 = l->f5c;
    d->v_b4 = d->tpos;
    d->v_b4.w = 1.0f / (d->f44 - d->f40);
    d->fc4 = d->colour.x;
    d->fc8 = d->colour.y;
    d->fcc = d->colour.z;
    d->fd0 = d->f40;
    d->fd4 = d->fb0;
    d->fd8 = d->fa8;
    d->fdc = d->fac;
    d->fe0 = 0.0f;
  }
  u8 shadow = l->b6;
  if (((char)g_PCSettings.shadows_enabled) == 0 ||
      g_PCSettings.shadow_method != 2) {
    shadow = 0;
  }
  if (shadow != 0) {
#ifdef LB1_GOG
    numtx_s viewproj;
    NuMtxMulH(&viewproj, &l->m60, (numtx_s *)l->pad_a0);
#endif
    for (i32 i = 0; i != l->count; i++) {
      Item739020 *item = &l->items[i];
      numtx_s invm;
      f32 fovy, aspect, zn, zf;
      NuMtxInv(&invm, &item->m0);
      NuMtxGetPerspectiveD3D(&item->proj, &fovy, &aspect, &zn, &zf);
      i32 ang = (i32)((f32)(fovy * 0.5) * (f64)182.04445f);
      f32 h = (f32)((NuSinApprox(ang) * zn) / NuSinApprox(ang + 0x4000));
      f32 w = h * aspect;
      f32 r = zf / zn;
      nuvec_s pts[8];
      SetCorner739020(&pts[0], -w, -h, zn);
      SetCorner739020(&pts[1], -w, h, zn);
      SetCorner739020(&pts[2], w, h, zn);
      SetCorner739020(&pts[3], w, -h, zn);
      SetCorner739020(&pts[4], -w * r, -h * r, zn * r);
      SetCorner739020(&pts[5], -w * r, h * r, zn * r);
      SetCorner739020(&pts[6], w * r, h * r, zn * r);
      SetCorner739020(&pts[7], w * r, -h * r, zn * r);
#ifdef LB1_GOG // GOG's clips the corners here
      numtx_s clip;
      NuMtxMulH(&clip, &invm, &viewproj);
      if (ClipCorners739020(pts, 8, &clip)) {
        continue;
      }
#else
      if (FUN_00716930(pts, 8, &invm)) {
        continue;
      }
#endif
      Unk739020Out *d = (Unk739020Out *)new (cursor) u8[0x23c];
      arr[*out] = d;
      *out += 1;
      d->type = 2;
      d->b4 = 0;
      d->b5 = 1;
      d->pos = l->pos;
      d->dir.x = *(f32 *)((u8 *)item + 0x00);
      d->dir.y = *(f32 *)((u8 *)item + 0x10);
      d->dir.z = *(f32 *)((u8 *)item + 0x20);
      NuVecMtxTransform((nuvec_s *)&d->tpos, &l->pos, &l->m60);
      NuVecMtxRotate(&d->tdir, &d->dir, &l->m60);
      d->f40 = l->f30;
      d->f44 = l->f34;
      d->colour = l->colour;
      d->fa8 = l->f54;
      d->fac = l->f58;
      d->fb0 = l->f5c;
      d->f48 = fovy;
      d->f50 = aspect;
      d->f4c = zn;
      d->i54 = -1;
      d->inv = invm;
      d->v_b4 = d->tpos;
      d->b98 = 1;
      d->v_b4.w = 1.0f / (d->f44 - d->f40);
      d->fc4 = d->colour.x;
      d->fc8 = d->colour.y;
      d->fcc = d->colour.z;
      d->fd0 = d->f40;
      d->fd4 = d->fb0;
      d->fd8 = d->fa8;
      d->fdc = d->fac;
      d->fe0 = 0.0f;
      NuMtxInv(&d->sm, &l->m60);
      NuMtxMulH(&d->sm, &d->sm, &item->m0);
      NuMtxMulH(&d->sm, &d->sm, &item->proj);
      NuMtxTranspose(&d->sm, &d->sm);
      d->count = 1;
      d->arr = (i32 *)new (cursor) u32[d->count];
      *d->arr = (i32)FUN_00737320((Src00737320 *)l, (Item00737320 *)item,
                                  cursor, arg);
      FUN_00707840((Unk707840Dest *)d, (Unk707840Light *)l, i);
    }
  }
}

struct Src007396f0 {
  char pad0[0x180];
  char items[1];
  char pad1[0x1260 - 0x181];
  int count;
};

struct Dst007396f0 {
  char pad0[0x124];
  int count;
  void **arr;
};

struct Src007395c0 {
  char pad0[6];
  char f6;
  char pad7[0x10 - 7];
  int f10, f14, f18;
  char pad1c[4];
  int f20, f24, f28;
  char pad2c[0x180 - 0x2c];
  char items[1];
  char pad181[0x1260 - 0x181];
  int count;
};

struct Dst007395c0 {
  int f0;
  char f4;
  char f5;
  char pad6[2];
  int f8, fc, f10, f14, f18, f1c;
  char pad20[0x124 - 0x20];
  int f124;
  int *f128;
  char pad12c[0x23c - 0x12c];
};

struct Unk707840Face {
  Unk707da0Mtx m; // 0x0
  u8 pad40[0xc0 - 0x40];
  f32 f0c0;
  f32 f0c4;
  u8 pad0c8[0x2d0 - 0xc8];
};
struct Unk707840Light {
  i32 type; // 0x0
  u8 pad4;
  u8 f05;
  u8 pad6[0x60 - 6];
  Unk707da0Mtx m60;
  u8 pada0[0xe0 - 0xa0];
  Unk707da0Mtx me0;
  u8 pad120[0x160 - 0x120];
  f32 f160;
  f32 f164;
  f32 f168;
  f32 f16c;
  f32 f170;
  f32 f174;
  u8 pad178[8];
  Unk707840Face faces[5]; // 0x180
  u8 padf90[0x1268 - 0xf90];
  f32 f1268;
};
struct Unk707840View {
  u8 pad0[0x10];
  Unk707da0Mtx m10;
  Unk707da0Mtx m50;
};
struct Unk707840Entry {
  Unk707da0Mtx m;
  f32 a[4];
  f32 b[4];
  f32 c[4];
};
struct Unk707840Dest {
  u8 pad0[0x20];
  f32 f20, f24, f28, f2c;
  u8 pad30[0x40 - 0x30];
  f32 f40, f44;
  u8 pad48[4];
  f32 f4c;
  u8 pad50[0x124 - 0x50];
  i32 count;
  Unk707840View **views;
  f32 f12c, f130, f134, f138;
  f32 f13c;
  f32 f140, f144;
  f32 f148;
  f32 f14c, f150, f154, f158;
  Unk707840Entry entries[1]; // 0x15c
};
static __declspec(noinline) void FUN_00707840(Unk707840Dest *dest,
                                              Unk707840Light *light, i32 face) {
  Unk707da0Mtx inv;
  Unk707da0Mtx tmp;
  Unk707da0Mtx bias;
  i32 i;
  NUVEC *dir;
  f32 far_plane;
  Unk707840Face *src;
  if (light->type == 0) {
    NuMtxInvH((NUMTX *)&inv, (NUMTX *)&light->me0);
    dest->f12c = 0.0f;
    dir = (NUVEC *)&dest->f12c;
    dest->f130 = 0.0f;
    dest->f134 = -1.0f;
    dest->f138 = 0.0f;
    NuVecMtxRotate(dir, dir, (numtx_s *)&inv);
    NuVecMtxRotate(dir, dir, (numtx_s *)&light->m60);
    NuVecNorm(dir, dir);
  } else {
    struct V4 {
      f32 x, y, z, w;
    };
    *(V4 *)&dest->f12c = *(V4 *)&dest->f20;
  }
  // Both arms are the same in the original: the flag is still tested.
  if (light->f05) {
    dest->f13c = light->f160;
  } else {
    dest->f13c = light->f160;
  }
  dest->f140 = light->f164 > 0.0f ? 1.0f / light->f164 : 0.0f;
  dest->f144 = 1.0f - light->f168;
  dest->f148 = light->f16c;
  far_plane = dest->count == 1 ? 1000.0f : light->f1268;
  dest->f14c = far_plane;
  dest->f150 = dest->f40;
  dest->f154 = 1.0f / (dest->f44 - dest->f40);
  dest->f158 = dest->f4c;
  bias.f[0] = 0.5f;
  bias.f[1] = 0.0f;
  bias.f[2] = 0.0f;
  bias.f[3] = 0.0f;
  bias.f[4] = 0.0f;
  bias.f[5] = -0.5f;
  bias.f[6] = 0.0f;
  bias.f[7] = 0.0f;
  bias.f[8] = 0.0f;
  bias.f[9] = 0.0f;
  bias.f[10] = 0.5f;
  bias.f[11] = 0.0f;
  bias.f[12] = 0.5f;
  bias.f[13] = 0.5f;
  bias.f[14] = 0.5f;
  bias.f[15] = 1.0f;
  for (i = 0; i < dest->count; i++) {
    Unk707840View *view = dest->views[i];
    src = light->type == 1 ? &light->faces[face] : &light->faces[i];
    NuMtxInvH((NUMTX *)&tmp, (NUMTX *)&src->m);
    NuMtxTranspose((numtx_s *)&dest->entries[i].m, (numtx_s *)&view->m50);
    NuMtxMulH((NUMTX *)&inv, (NUMTX *)&tmp, (NUMTX *)&view->m10);
    NuMtxMulH((NUMTX *)&inv, (NUMTX *)&inv, (NUMTX *)&bias);
    NuMtxInvH((NUMTX *)&inv, (NUMTX *)&inv);
    dest->entries[i].a[0] = inv.f[2];
    dest->entries[i].a[1] = inv.f[6];
    dest->entries[i].a[2] = inv.f[10];
    dest->entries[i].a[3] = inv.f[14];
    dest->entries[i].b[0] = inv.f[3];
    dest->entries[i].b[1] = inv.f[7];
    dest->entries[i].b[2] = inv.f[11];
    dest->entries[i].b[3] = inv.f[15];
    dest->entries[i].c[0] = src->f0c0;
    dest->entries[i].c[1] = 1.0f - src->f0c4;
    dest->entries[i].c[2] = light->f170;
    dest->entries[i].c[3] = 1.0f / (light->f174 - light->f170);
  }
}

// FUNCTION: LEGOBATMAN 0x007395c0
static void FUN_007395c0(Src007395c0 *src, char **cursor, int arg, void **arr,
                         int *out) {
  *out = 0;
  if (src->f6 == 0) {
    return;
  }
  for (int i = 0; i != src->count; i++) {
    char *item = src->items + i * 0x2d0;
    Dst007395c0 *d = (Dst007395c0 *)(((unsigned)*cursor + 0xf) & ~0xf);
    *cursor = (char *)d + 0x23c;
    arr[*out] = d;
    *out += 1;
    d->f5 = 1;
    d->f0 = 0;
    d->f4 = 0;
    d->f8 = src->f10;
    d->fc = src->f14;
    d->f10 = src->f18;
    d->f14 = src->f20;
    d->f18 = src->f24;
    d->f1c = src->f28;
    d->f124 = 1;
    d->f128 = (int *)new (cursor) u32[d->f124];
    *d->f128 = (int)FUN_00737320((Src00737320 *)src, (Item00737320 *)item,
                                 cursor, arg);
    FUN_00707840((Unk707840Dest *)d, (Unk707840Light *)src, i);
  }
}

inline void *operator new[](size_t sz, VARIPTR *cur) {
  cur->addr = (cur->addr + 15) & ~15;
  void *p = cur->void_ptr;
  cur->addr += sz;
  return p;
}

struct Obj007396d0 {
  char pad0[0x128];
  ShadowSet00737410 **sets; // 0x128
};

// FUNCTION: LEGOBATMAN 0x007396d0
void FUN_007396d0(Obj007396d0 *obj, i32 index) {
  FUN_00737410(obj->sets[index]);
}

// FUNCTION: LEGOBATMAN 0x007396f0
static void FUN_007396f0(Dst007396f0 *self, Src007396f0 *src, char **cursor,
                         int arg) {
  self->count = src->count;
  self->arr = new ((VARIPTR *)cursor) void *[self->count];
  for (int i = 0; i < self->count; i++) {
    void *p =
        FUN_00737320((Src00737320 *)src,
                     (Item00737320 *)(src->items + i * 0x2d0), cursor, arg);
    self->arr[i] = p;
  }
}

struct M16_00739780 {
  f32 m[16];
};
struct Set00739780 {
  char pad00[0x124];
  i32 count;
  i32 *sets;
};
struct NuTexMat16;
// GLOBAL: LEGOBATMAN 0x00b109d0
extern NuTexMat16 g_unk00b109d0;
struct numtx_s;
// GLOBAL: LEGOBATMAN 0x029965b0
extern numtx_s g_unk029965b0;
// GLOBAL: LEGOBATMAN 0x029dcbec
extern void *g_nutex_029dcbec;
// GLOBAL: LEGOBATMAN 0x029dcbf0
extern void *g_nutex_029dcbf0;
void FUN_006ea560(char flag);

// FUNCTION: LEGOBATMAN 0x00739780
void NuDeferredFilterGen::FUN_00739780(Set00739780 *set) {
  M16_00739780 saved_a = (*(M16_00739780 *)&g_unk00b109d0);
  M16_00739780 saved_b = (*(M16_00739780 *)&g_unk029965b0);
  Set00739780 *set_local = set;
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
  NuShaderManagerBindShader(0);
  for (i32 i = 0; i < set_local->count; i++) {
    FUN_006f4a80(shadow_color[i], shadow_depth[i], 0);
    if (d3dCore.f750 == 0) {
      FUN_006ea560(1);
    }
    NuMovieGrabClear(0x300, 0xffffffff, 1.0f);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0x17, 4);
    FUN_00737410((ShadowSet00737410 *)set_local->sets[i]);
    if (d3dCore.f750 == 0) {
      FUN_006ea560(0);
    }
  }
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e7280((numtx_s *)&saved_a, (numtx_s *)&saved_b);
}

// FUNCTION: LEGOBATMAN 0x007398c0
void *FUN_007398c0(Hdr00737650 *block, int tag) {
  int fixed = 0;
  void *r = block;
  if (tag == 0) {
    return 0;
  }
  if ((*(u32 *)((char *)block + 4) & 0xffffff00) == 0x414e4900) {
    fixed = 1;
    r = NuPtrBlockFix(block);
  }
  block = (Hdr00737650 *)r;
  if (fixed == 0) {
    r = FUN_00737650(tag, &block);
  }
  return r;
}

extern int nuspecial_nshadowlights;
extern struct nulight_s *nuspecial_shadowlights[4];
struct QFntViewUnk;
// GLOBAL: LEGOBATMAN 0x029ee850
extern int nuspecial_shadowLightClipOverrides[4];
extern int nuspecial_shadowLightHaveClipOverrides;

// FUNCTION: LEGOBATMAN 0x00739910
extern "C" i32 _NuSpecialClipTestShadowLights(ClipV3 *minimum, ClipV3 *maximum,
                                              i32 force) {
  i32 any = 0;
  if (force) {
    nuspecial_shadowLightHaveClipOverrides = 0;
  }
  if (nuspecial_shadowLightHaveClipOverrides) {
    for (i32 light = 0; light != nuspecial_nshadowlights; ++light) {
      if (nuspecial_shadowLightClipOverrides[light] > 0) {
        any = 1;
        break;
      }
    }
  } else {
    ClipV4 min_copy;
    ClipV4 max_copy;
    for (i32 light = 0; light != nuspecial_nshadowlights; ++light) {
      ClipLight738e60 *clip = (ClipLight738e60 *)nuspecial_shadowlights[light];
      *(ClipV3 *)&min_copy = *minimum;
      *(ClipV3 *)&max_copy = *maximum;
      ClipV4 min_box;
      ClipV4 max_box;
      max_box.x = max_copy.x;
      max_box.y = max_copy.y;
      max_box.z = max_copy.z;
      max_box.w = max_copy.w;
      min_box.x = min_copy.x;
      min_box.y = min_copy.y;
      min_box.z = min_copy.z;
      min_box.w = min_copy.w;
      i32 result = clip->FUN_00738e60(&min_box, &max_box);
      nuspecial_shadowLightClipOverrides[light] = result;
      if (result > 0) {
        any = 1;
      }
    }
    nuspecial_shadowLightHaveClipOverrides = 1;
  }
  return any;
}

// GLOBAL: LEGOBATMAN 0x009a6dd0
extern f32 qfnt_justify_squash;
// GLOBAL: LEGOBATMAN 0x009a6dd4
extern f32 qfnt_justify_stretch;

static inline void SetICGap739a50(VUFNT *font, f32 ic_gap) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    font->ic_gap = ic_gap;
  }
}

static inline void SetSpaceWidth739a50(VUFNT *font, f32 width) {
  nuqfnt_space_width = width;
}

static inline f32 PrintLen739a50(VUFNT *font, u16 *text) {
  return NuQFntPrintLenW((QFntViewUnk *)font, text);
}

static inline void SetMtx739a50(void *stream, VUFNT *font, NUMTX *matrix) {
  font->platform_data->matrix = *matrix;
}

static inline void SetScale739a50(void *stream, VUFNT *font, f32 x_scale,
                                  f32 y_scale) {
  VUFNT *vufnt = font;
  *vufnt->x_scale = x_scale;
  if ((*(i32 *)&NuQFntMode) & 4) {
    *vufnt->y_scale = y_scale;
  } else {
    *vufnt->y_scale = (f32)(y_scale * 0.5);
  }
}

static inline void SetColour739a50(void *stream, VUFNT *font, u32 colour) {
  font->platform_data->colour = colour;
}

static inline void Move739a50(void *stream, VUFNT *font, f32 x, f32 y, f32 z) {
  if (g_unk029f3f34 != 4) {
    x = x * qfnt_rezscale_w + qfnt_offscale_x;
    y = y * qfnt_rezscale_h + g_unk029f3f28 - font->baseline * *font->y_scale;
  }
  font->platform_data->x = x;
  font->platform_data->y = y;
  font->platform_data->z = z;
}

// from saga-pc nu2api/nu3d_includes.cpp (NuQFntPrintJustifiedRSW)
// FUNCTION: LEGOBATMAN 0x00739a50
f32 NuQFntPrintJustifiedRSW(void *stream, VUFNT *font, u16 *text, f32 x, f32 y,
                            f32 z, f32 sx, f32 sy, f32 width, f32 line_spacing,
                            u32 colour, NUMTX *matrix) {
  u16 line[256];
  u16 *word_start;
  u16 *line_start;
  i32 length;
  i32 words;
  i32 line_number;
  i32 punctuation_spaces;
  i32 extra_spaces;
  f32 word_width;
  f32 printed_space_width;
  f32 words_width;
  f32 line_height;
  f32 space_width;
  f32 saved_space_width;
  f32 saved_ic_gap;
  f32 scale;
  u16 hyphen;
  {
    // Scoped: the original shares this slot with word_start and scale.
    u16 encoded_space[2] = {0x20, 0};
    saved_space_width = nuqfnt_space_width;
    saved_ic_gap = font->ic_gap;
    space_width =
        nuqfnt_space_width == 0.0f ? font->space_width : nuqfnt_space_width;
    SetColour739a50(stream, font, colour);
    SetScale739a50(stream, font, sx, sy);
    SetSpaceWidth739a50(font, space_width);
    printed_space_width = PrintLen739a50(font, encoded_space);
  }
  line_number = 0;
  if (matrix != NULL) {
    SetMtx739a50(stream, font, matrix);
  }
  line_height = font->height * *font->y_scale * qfnt_height_scale;
  hyphen = UnicodeToIndexFast(font->unicode_map, font->unicode_count, '-');
  do {
    words = 0;
    words_width = 0.0f;
    punctuation_spaces = 0;
    line_start = text;
    SetICGap739a50(font, saved_ic_gap);
    SetScale739a50(stream, font, sx, sy);
    for (;;) {
      word_start = text;
      length = 0;
      extra_spaces = 0;
      while (*text != 0 && *text != hyphen &&
             (*text != 0x20 || text[1] == '!' || text[1] == '?' ||
              text[1] == '.' || text[1] == ',')) {
        if (*text == 0x20) {
          ++extra_spaces;
        } else {
          line[length] = *text;
          line[length + 1] = 0;
          if (PrintLen739a50(font, line) > width) {
            line[length] = 0;
            break;
          }
          ++length;
        }
        ++text;
      }
      if (length > 256) {
        NuErrorUnk006fceb0();
      }
      if (*text == hyphen) {
        line[length++] = hyphen;
        ++text;
      }
      while (*text == 0x20) {
        ++text;
      }
      line[length] = 0;
      word_width = PrintLen739a50(font, line);
      if (words == 0 || (f32)(words + punctuation_spaces + extra_spaces) *
                                    printed_space_width +
                                (word_width + words_width) <=
                            width * qfnt_justify_squash) {
        words_width += word_width;
        ++words;
        punctuation_spaces += extra_spaces;
      } else {
        text = word_start;
        break;
      }
      if (*text == 0) {
        word_start = text;
        break;
      }
    }
    if ((word_start - line_start) > 256) {
      NuErrorUnk006fceb0();
    }
    length = 0;
    while (line_start < word_start) {
      if (*line_start == 0x20) {
        line[length++] = *line_start++;
        while (*line_start == 0x20) {
          ++line_start;
        }
      } else {
        line[length++] = *line_start++;
      }
    }
    line[length] = 0;
    if (*text == 0) {
      scale = MIN(1.0f, width / ((f32)(words - 1 + punctuation_spaces) *
                                     printed_space_width +
                                 words_width));
    } else if (words == 1) {
      scale = width / words_width;
    } else {
      scale = MIN(
          qfnt_justify_stretch,
          width / ((f32)(words - 1 + punctuation_spaces) * printed_space_width +
                   words_width));
    }
    SetScale739a50(stream, font, sx * scale, sy);
    words_width *= scale;
    if (*text == 0) {
      SetSpaceWidth739a50(font, space_width * scale);
    } else if (words == 1) {
      SetSpaceWidth739a50(font, space_width);
    } else {
      SetSpaceWidth739a50(font, (width - words_width) * space_width /
                                    (scale * printed_space_width *
                                     MAX(0, words - 1 + punctuation_spaces)));
    }
    Move739a50(stream, font, x,
               (f32)line_number * line_height * line_spacing + y, z);
    if (matrix != NULL) {
      NuQFntPrintCharW(font, line, 4);
    } else {
      NuQFntPrintCharW(font, line, 0);
    }
    ++line_number;
  } while (*text != 0);
  SetSpaceWidth739a50(font, saved_space_width);
  SetICGap739a50(font, saved_ic_gap);
  return (f32)line_number * line_height * line_spacing;
}

#include "../nu2api_types.h"
#include "nu3d_types.h"
#include "nuspecial.h"

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct font_stream_anchor_s { // size 0x5
  u8 prefix[4];                       // 0x0
  u8 stream_anchor;                   // 0x4
} FONT_STREAM_ANCHOR;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNTRNDR;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00739f90
extern "C" f32 NuQFntPrintJustifiedW(VUFNTRNDR *font, u16 *text, f32 x, f32 y,
                                     f32 z, f32 sx, f32 sy, f32 width,
                                     f32 line_spacing, u32 colour,
                                     NUMTX *matrix) {
  if (font == NULL) {
    font = (VUFNTRNDR *)system_qfont;
  }
  if (font == NULL) {
    return 0.0f;
  }
  return NuQFntPrintJustifiedRSW(
      &((FONT_STREAM_ANCHOR *)font->material)->stream_anchor, (VUFNT *)font,
      text, x, y, z, sx, sy, width, line_spacing, colour, matrix);
}

// Display-list view of a material.
struct Unk73a000Material {
  u8 pad0[0x30];
  Unk73a000Material *next; // 0x30
  u8 pad34[8];
  struct Unk73a000List *list; // 0x3c
  u8 pad40[0x5a];
  u8 override_slot; // 0x9a
  u8 pad9b[0x5d];
  u8 blend_ops[3]; // 0xf8
  u8 padfb[0xf5];
  i32 vertex_format; // 0x1f0
  u8 pad1f4[0x74];
  u8 shadow_set : 4; // 0x268
};

struct Unk73a000Scene {
  u8 pad0[0x58];
  u8 *material_used[2]; // 0x58
  u8 pad60[0x14];
  u32 flags; // 0x74
};

struct Unk73a000Item {
  u8 type;
  u8 id;
  u8 pad2[2];
  void *next;
  u32 pad8[2];
};

struct Unk73a000List {
  void *scene; // 0x00
  i32 material_id;
  u8 pad8[0x1c];
  Unk73a000Item *items; // 0x24
};

struct Unk73a000Object {
  i32 material_count;
  i32 *material_ids;
  i32 *item_indices;
};

struct Unk73a000Special {
  u8 pad0[0x80];
  NUVEC bounds_min; // 0x80
  u32 pad8c;
  NUVEC bounds_max; // 0x90
  u8 pad9c[0x14];
  Unk73a000Object *clip_objects; // 0xb0
  u32 padb4;
  u32 flags;       // 0xb8
  f32 *clip_range; // 0xbc
  i32 instance_ix; // 0xc0
  u32 padc4;
  i16 wind_scale; // 0xc8
  i16 wind_speed; // 0xca
};

struct Unk73a000Display {
  u8 pad0[8];
  Unk73a000Item *items; // 0x08
  f32 *fade_ranges;     // 0x0c
  u8 pad10[0x38];
  i8 *visibility_flags; // 0x48
  u32 pad4c;
  Unk73a000Material **materials; // 0x50
};

struct Unk73a000GScene {
  u8 pad0[0x110];
  Unk73a000Display *display_list; // 0x110
};

struct Unk73a000Handle {
  Unk73a000GScene *scene;
  u32 pad4;
  Unk73a000Special *display_special; // 0x08
};

struct Unk73a000Light {
  u8 pad0[0x404];
  u8 sets[6 * 0x2d0]; // shadow list pairs, one per 0x2d0 record
  u8 pad14e4[1];
};

struct nuspecial_s;
struct PartList_s;
struct Unk006f16d0Item;
struct Unk006f5070List;
struct Unk006f5070State;
struct Unk728050Obj;

void Unk_006f5070(Unk006f5070List *list, Unk006f5070State *src);
void FUN_00703f10(char *a);
void WindShear(NUMTX *output, NUMTX *input, i32 wind_scale, i32 wind_speed);
f32 DisplaySceneDistanceFadePC(f32 distance, f32 start, f32 end);
Unk728050Obj *FUN_00728050(Unk728050Obj *a, void *b);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

extern int nuspecial_clip_state;
extern i32 nuspecial_nshadowlights;
extern i32 nuspecial_shadowLightHaveClipOverrides;
extern i32 PCDeviceHardwareVertexProcessingPC;
// GLOBAL: LEGOBATMAN 0x029f3f60
extern i32 g_unk029f3f60;
// GLOBAL: LEGOBATMAN 0x029f3f64
extern void *nurndr_forced_mtl;
struct Unk73a000Material;
// GLOBAL: LEGOBATMAN 0x029f3f68
extern Unk73a000Material **nurndr_forced_mtl_table;
// GLOBAL: LEGOBATMAN 0x029f3f20
extern i32 g_nuRndrUnk029f3f20;
// GLOBAL: LEGOBATMAN 0x029edc84
extern struct nulight_s *nuspecial_shadowlights[4];
extern i32 nuspecial_shadowLightClipOverrides[4];
extern NUVEC g_unk029f3d50;

struct DLVari;
struct DLMtx;
struct DLVec;
union SkinCursor;
struct SkinWeights;
struct SkinGeometry;
struct Unk006f1c80Obj;
struct Unk006f1cd0Obj;
void *DisplayListCreateGeomTransformPS(DLVari *buffer, DLMtx *matrix,
                                       void *material, void *geometry,
                                       void *existing);
void *FUN_006f18c0(SkinCursor *buffer, numtx_s *skin, SkinWeights *weights,
                   SkinGeometry *geometry_in, void **render_geometry,
                   void *unused);
DLMtx *FUN_006f17b0(DLVari *buffer, DLMtx *matrix, DLVec *vec, i32 *flag);
void Unk_006f1cd0(Unk006f1cd0Obj *obj, i32 b, i32 c);

static __forceinline Unk73a000Item *AppendCall73a000(Unk73a000List *list,
                                                     u8 type, void *next) {
  list->items->type = type;
  list->items->id = 3;
  list->items->next = next;
  list->items++;
  return list->items - 1;
}
static __forceinline void *ItemNext73a000(Unk73a000Item *item) {
  return item->next;
}

// Stand-in for 0x00721e50 (lives in nulgt_unk.cpp): gives
// NuDisplayListRndrSpecial the register convention of the calls.
static void DisplayListProcessGeomPC(Unk73a000List *list,
                                     Unk73a000Item *geometry,
                                     Unk73a000Item **output, void *matrix,
                                     void **packet, f32 alpha, i32 shadow) {
  VARIPTR *buffer =
      (variptr_u *)NuDisplayListLinkItems((Unk006f16d0Item *)list, 2);
  void *next = geometry->next;
  void *prepared = (void *)Unk_006f18b0(
      (i32)buffer, (i32)next,
      (i32)((Unk73a000Display *)list->scene)->materials[list->material_id]);
  void *transform = DisplayListCreateGeomTransformPS(
      (DLVari *)buffer, (DLMtx *)matrix,
      ((Unk73a000Display *)list->scene)->materials[list->material_id], prepared,
      *packet);
  *packet = transform;
  output[0] = AppendCall73a000(list, 0x8c, transform);
  output[1] = AppendCall73a000(list, 0x82, prepared);
  NuSetInnerClamped((Unk006f1c80Obj *)output[0], (i32)output[1], alpha);
  Unk_006f1cd0((Unk006f1cd0Obj *)output[0], (i32)output[1], shadow);
}

// Stand-in for 0x00721f10 (lives in nulgt_unk.cpp): gives
// NuDisplayListRndrSpecial the register convention of the calls.
static void DisplayListProcessLightmappedPC(Unk73a000List *list,
                                            Unk73a000Item *geometry,
                                            Unk73a000Item **output,
                                            void *matrix, void **packet,
                                            f32 alpha) {
  *(u32 *)(*(u32 ***)&NuDisplayListStreamCursor) =
      (*(u32 *)((u32 **)NuDisplayListStreamCursor) + 15) & ~15;
  VARIPTR *buffer =
      (variptr_u *)NuDisplayListLinkItems((Unk006f16d0Item *)list, 3);
  void *next = geometry->next;
  void *lightmap = geometry[-2].next;
  output[0] = AppendCall73a000(list, geometry[-2].type, lightmap);
  void *transform = DisplayListCreateGeomTransformPS(
      (DLVari *)buffer, (DLMtx *)matrix,
      ((Unk73a000Display *)list->scene)->materials[list->material_id], next,
      *packet);
  *packet = transform;
  output[1] = AppendCall73a000(list, 0x8c, transform);
  output[2] = AppendCall73a000(list, 0x82, next);
  NuSetInnerClamped((Unk006f1c80Obj *)output[1], (i32)output[2], alpha);
}

// Stand-in for 0x00721ff0 (lives in nulgt_unk.cpp): gives
// NuDisplayListRndrSpecial the register convention of the calls.
static void DisplayListProcessSkinPC(Unk73a000List *list,
                                     Unk73a000Item *geometry,
                                     Unk73a000Item **output, void *matrix,
                                     void **packet, numtx_s *skin,
                                     void *weights, i32 shadow) {
  *(u32 *)(*(u32 ***)&NuDisplayListStreamCursor) =
      (*(u32 *)((u32 **)NuDisplayListStreamCursor) + 15) & ~15;
  VARIPTR *buffer =
      (variptr_u *)NuDisplayListLinkItems((Unk006f16d0Item *)list, 3);
  void *next = geometry->next;
  void *render_geometry;
  void *skin_packet =
      FUN_006f18c0((SkinCursor *)buffer, skin, (SkinWeights *)weights,
                   (SkinGeometry *)next, &render_geometry, output + 2);
  void *transform = DisplayListCreateGeomTransformPS(
      (DLVari *)buffer, (DLMtx *)matrix,
      ((Unk73a000Display *)list->scene)->materials[list->material_id],
      render_geometry, *packet);
  *packet = transform;
  output[0] = AppendCall73a000(list, 0x8c, transform);
  output[1] = AppendCall73a000(list, 0x99, skin_packet);
  output[1] = AppendCall73a000(list, 0x98, render_geometry);
  NuSetInnerClamped((Unk006f1c80Obj *)output[0], (i32)output[1], 1.0f);
  Unk_006f1cd0((Unk006f1cd0Obj *)output[0], (i32)output[1], shadow);
}

// Stand-in for 0x007220f0 (lives in nulgt_unk.cpp): gives
// NuDisplayListRndrSpecial the register convention of the calls.
static void DisplayListProcessFaceonPC(Unk73a000List *list,
                                       Unk73a000Item *geometry,
                                       Unk73a000Item **output, void *matrix,
                                       f32 alpha) {
  VARIPTR *buffer =
      (variptr_u *)NuDisplayListLinkItems((Unk006f16d0Item *)list, 2);
  void *packet = FUN_006f17b0(
      (DLVari *)buffer, (DLMtx *)matrix,
      (DLVec *)((Unk73a000Display *)list->scene)->materials[list->material_id],
      (i32 *)ItemNext73a000(geometry));
  output[0] = AppendCall73a000(list, 0x90, packet);
  packet = (void *)Unk_006f1b10((i32)buffer, (i32)ItemNext73a000(geometry),
                                (i32)matrix);
  output[1] = AppendCall73a000(list, 0x8f, packet);
  NuSetInnerClamped((Unk006f1c80Obj *)output[0], (i32)output[1], alpha);
}

// Stand-in for 0x00722190 (lives in nulgt_unk.cpp): gives
// NuDisplayListRndrSpecial the register convention of the calls.
static void DisplayListProcessSpecialItemPC(
    Unk73a000Material *material, Unk73a000List *list, Unk73a000Item *geometry,
    i32 index, Unk73a000Item **output, void *matrix, void **packet,
    numtx_s *skin, void *weights, f32 alpha, i32 shadow) {
  if (geometry->type != 0x8f) {
    if (skin == NULL) {
      if ((*(u32 *)((u8 *)material + 0xb4) & 0x80000000u) != 0 && index > 1 &&
          (geometry[-2].type == 0xb0 || geometry[-2].type == 0xae ||
           geometry[-2].type == 0xaf)) {
        DisplayListProcessLightmappedPC(list, geometry, output, matrix, packet,
                                        alpha);
      } else {
        DisplayListProcessGeomPC(list, geometry, output, matrix, packet, alpha,
                                 shadow);
      }
    } else {
      DisplayListProcessSkinPC(list, geometry, output, matrix, packet, skin,
                               weights, shadow);
    }
  } else {
    DisplayListProcessFaceonPC(list, geometry, output, matrix, alpha);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073a000
extern "C" int NuDisplayListRndrSpecial(nuhspecial_s *sp, numtx_s *matrix,
                                        int skinned, int skin, int weights) {
  Unk73a000Handle *handle = (Unk73a000Handle *)sp;
  NUMTX wind_matrix;
  NUVEC center;
  NUVEC minimum;
  NUVEC maximum;
  Unk73a000Item *first_and_last[3];
  Unk73a000Item *shadow_first_and_last[3];
  void *packet;
  if (handle == NULL) {
    return 0;
  }
  Unk73a000Special *special = handle->display_special;
  if (special->flags & 0x1000) {
    FUN_00703f10((char *)matrix);
  }
  if (handle->display_special->wind_speed != 0) {
    WindShear(&wind_matrix, matrix, special->wind_speed, special->wind_scale);
    matrix = &wind_matrix;
  }
  i32 clip;
  if (nuspecial_clip_state == -1) {
    clip = NuCameraClipTestExtents(&special->bounds_min, &special->bounds_max,
                                   matrix, 0.0f, 0);
  } else {
    clip = nuspecial_clip_state;
  }
  Unk73a000Display *scene = handle->scene->display_list;
  i32 previous_shadow;
  i32 shadow_clip;
  if ((scene->visibility_flags[special->instance_ix] & 0x20) != 0 &&
      nuspecial_nshadowlights > 0) {
    previous_shadow = nuspecial_shadowLightHaveClipOverrides;
    NuVecMtxTransform(&minimum, &special->bounds_min, matrix);
    NuVecMtxTransform(&maximum, &special->bounds_max, matrix);
    shadow_clip = _NuSpecialClipTestShadowLights((ClipV3 *)&minimum,
                                                 (ClipV3 *)&maximum, 0);
  } else {
    previous_shadow = 0;
    shadow_clip = 0;
  }
  if (clip == 0 && shadow_clip == 0) {
    if (previous_shadow == 0) {
      nuspecial_shadowLightHaveClipOverrides = 0;
    }
    return 0;
  }
  NuVecAdd(&center, &special->bounds_min, &special->bounds_max);
  NuVecScale(&center, &center, 0.5f);
  NuVecMtxTransform(&center, &center, matrix);
  f32 distance = NuVecDistSqr(&center, &g_unk029f3d50, NULL);
  if (distance < 0.0f) {
    distance = 0.0f;
  }
  Unk73a000Object *object;
  if (special->clip_range[0] != 0.0f) {
    if (g_unk029f3f60 != 0) {
      i32 lod = 0;
      while (special->clip_range[lod] != 0.0f && lod != g_unk029f3f60) {
        ++lod;
      }
      object = &special->clip_objects[lod];
    } else {
      i32 lod = 0;
      while (distance < special->clip_range[lod]) {
        ++lod;
      }
      object = &special->clip_objects[lod];
    }
  } else {
    object = special->clip_objects;
  }
  f32 alpha = 1.0f;
  if (scene->fade_ranges != NULL &&
      (scene->visibility_flags[special->instance_ix] & 0x40) != 0) {
    alpha = DisplaySceneDistanceFadePC(
        distance, scene->fade_ranges[special->instance_ix * 2],
        scene->fade_ranges[special->instance_ix * 2 + 1]);
    if (alpha == 0.0f) {
      return 0;
    }
  }
  packet = NULL;
  for (u32 i = 0; i < (u32)object->material_count; ++i) {
    Unk73a000Material *material = scene->materials[object->material_ids[i]];
    Unk73a000Material *replacement = NULL;
    if (nurndr_forced_mtl_table != NULL && material->override_slot != 0) {
      if (nurndr_forced_mtl_table[material->override_slot] != NULL) {
        replacement = nurndr_forced_mtl_table[material->override_slot];
      }
    } else if (((Unk73a000Material *)nurndr_forced_mtl) != NULL) {
      replacement = ((Unk73a000Material *)nurndr_forced_mtl);
    }
    if (replacement != NULL) {
      if (material->vertex_format != replacement->vertex_format) {
        material = (Unk73a000Material *)FUN_00728050((Unk728050Obj *)material,
                                                     replacement);
      } else {
        material = replacement;
      }
    }
    for (; material != NULL; material = material->next) {
      bool draw;
      if (PCDeviceHardwareVertexProcessingPC == 1) {
        draw = material->blend_ops[0] == 255 ||
               material->blend_ops[0] + material->blend_ops[1] +
                       material->blend_ops[2] ==
                   0;
      } else {
        draw = material->blend_ops[0] != 255;
      }
      if (!draw) {
        continue;
      }
      if (clip != 0) {
        Unk73a000List *list = material->list;
        ((Unk73a000Scene *)list->scene)->flags |= 2;
        ((Unk73a000Scene *)list->scene)
            ->material_used[(((Unk73a000Scene *)list->scene)->flags >> 15) & 1]
                           [list->material_id / 8] |=
            1 << (list->material_id % 8);
        FUN_006f4d60((PartList_s *)list, &render_state);
        i32 index = object->item_indices[i];
        Unk73a000Item *geometry = scene->items + index;
        DisplayListProcessSpecialItemPC(
            material, list, geometry, index, first_and_last, matrix, &packet,
            (numtx_s *)skin, (void *)weights, alpha,
            (scene->visibility_flags[special->instance_ix] & 0x20) > 0);
      }
      if (shadow_clip != 0 && g_nuRndrUnk029f3f20 == 0) {
        for (i32 n = 0; n != nuspecial_nshadowlights; ++n) {
          u8 *light = (u8 *)nuspecial_shadowlights[n];
          const i32 count = *(i32 *)(light + 0x1260);
          i32 visible = nuspecial_shadowLightHaveClipOverrides == 0
                            ? -1
                            : ((u32 *)&nuspecial_shadowLightClipOverrides)[n];
          for (i32 set = 0; set < count; ++set) {
            if (((visible >> set) & 1) == 0) {
              continue;
            }
            Unk73a000List *list =
                material->shadow_set > 0
                    ? *(Unk73a000List **)(light + 0x408 + set * 0x2d0)
                    : *(Unk73a000List **)(light + 0x404 + set * 0x2d0);
            list->scene = scene;
            NuDisplayListLinkItems((Unk006f16d0Item *)list, 1);
            list->items->type = 0x80;
            list->items->id = 3;
            list->items->next = material;
            list->items++;
            Unk_006f5070((Unk006f5070List *)list,
                         (Unk006f5070State *)&render_state);
            i32 index = object->item_indices[i];
            Unk73a000Item *geometry = scene->items + index;
            DisplayListProcessSpecialItemPC(
                material, list, geometry, index, shadow_first_and_last, matrix,
                &packet, (numtx_s *)skin, (void *)weights, alpha, 1);
          }
        }
      }
    }
  }
  if (previous_shadow == 0) {
    nuspecial_shadowLightHaveClipOverrides = 0;
  }
  return clip;
}

// FUNCTION: LEGOBATMAN 0x0073a5b0
NuDynamicLight::NuDynamicLight() {
  char *p = (char *)data + 0x180; // six of 0x2d0
  for (int i = 5; i >= 0; i--) {
    ((Unk738fb0 *)p)->FUN_00738fb0();
    p += 0x2d0;
  }
}

struct Src007395c0;
struct Dst007396f0;
struct Src007396f0;
struct Unk707840Light;
struct Unk707840Dest;

// Light description read by the display list builder.
struct Unk73a5e0Light {
  i32 type; // 0x00: 0 point/dir, 1, 2 spot
  u8 b4;    // 0x04
  u8 b5;    // 0x05
  u8 b6;    // 0x06
  u8 pad7[9];
  nuvec_s pos; // 0x10
  u32 pad1c;
  nuvec_s dir; // 0x20
  u32 pad2c;
  f32 f30;        // 0x30
  f32 f34;        // 0x34
  f32 f38;        // 0x38
  f32 f3c;        // 0x3c
  f32 f40;        // 0x40
  i32 i44;        // 0x44
  nuvec_s colour; // 0x48
  f32 f54;        // 0x54
  f32 f58;        // 0x58
  f32 f5c;        // 0x5c
  numtx_s m60;    // 0x60
  numtx_s ma0;    // 0xa0
  numtx_s me0;    // 0xe0
  numtx_s m120;   // 0x120
};

struct Unk73a5e0Out {
  i32 type; // 0x00
  u8 b4;    // 0x04
  u8 b5;    // 0x05
  u8 pad6[2];
  nuvec_s pos;      // 0x08
  nuvec_s dir;      // 0x14
  Vec4_739020 tpos; // 0x20
  nuvec_s tdir;     // 0x30
  u32 pad3c;
  f32 f40;     // 0x40
  f32 f44;     // 0x44
  f32 f48;     // 0x48
  f32 f4c;     // 0x4c
  f32 f50;     // 0x50
  i32 i54;     // 0x54
  numtx_s inv; // 0x58
  u8 b98;      // 0x98
  u8 pad99[3];
  nuvec_s colour;   // 0x9c
  f32 fa8;          // 0xa8
  f32 fac;          // 0xac
  f32 fb0;          // 0xb0
  Vec4_739020 v_b4; // 0xb4
  f32 fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
  numtx_s sm; // 0xe4
  char padx[0x23c - 0x124];
};

// GLOBAL: LEGOBATMAN 0x00adf718
extern i32 g_unk00adf718;
// GLOBAL: LEGOBATMAN 0x00adf71c
extern i32 g_unk00adf71c;

static inline void NuVecScaleInline(nuvec_s *out, nuvec_s *v, f32 s) {
  out->x = v->x * s;
  out->y = v->y * s;
  out->z = v->z * s;
}

static inline void NuVecAddInline(nuvec_s *out, nuvec_s *a, nuvec_s *b) {
  out->x = a->x + b->x;
  out->y = a->y + b->y;
  out->z = a->z + b->z;
}

extern "C++" int NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);

// FUNCTION: LEGOBATMAN 0x0073a5e0
void FUN_0073a5e0(Unk73a5e0Light *light, char **cursor, i32 arg, void **arr,
                  i32 *out) {
#ifndef LB1_GOG
  __declspec(align(16)) nuvec_s a;
  __declspec(align(16)) nuvec_s b;
#endif
  Unk73a5e0Out *d;
  u8 shadow;
  if (light->b4 == 0) {
    *out = 0;
    return;
  }
  if (light->type == 0 && light->b6 == 0) {
    *out = 0;
    return;
  }
  if (light->type == 1) {
    FUN_00739020((Unk739020Light *)light, cursor, arg, arr, out);
    return;
  }
  if (light->type == 0 && g_unk00adf718 != 0 && g_unk00adf71c != 0) {
    FUN_007395c0((Src007395c0 *)light, cursor, arg, arr, out);
    return;
  }
#ifndef LB1_GOG // GOG's does not clip these against the camera
  if (light->type == 2) {
    NuVecScaleInline(&b, &light->dir, light->f34 * 0.5);
    NuVecAddInline(&a, &light->pos, &b);
    b = a;
    f32 len = light->f34;
    if (NuCameraClipTestSphere(&b, 0.5 * len, &numtx_identity) != 0)
      return;
  }
#endif
  d = (Unk73a5e0Out *)(((u32)*cursor + 0xf) & 0xfffffff0);
  *cursor = (char *)d + 0x23c;
  d->type = light->type;
  d->b4 = light->b5;
  d->b5 = light->b6;
  d->pos = light->pos;
  d->dir = light->dir;
  NuVecMtxTransform((nuvec_s *)&d->tpos, &light->pos, &light->m60);
  NuVecMtxRotate(&d->tdir, &light->dir, &light->m60);
  d->f40 = light->f30;
  d->f44 = light->f34;
  if (light->type == 2) {
    d->f48 = light->f38;
    d->f50 = light->f40;
    d->f4c = light->f3c;
    d->i54 = light->i44;
  }
  d->colour = light->colour;
  d->fa8 = light->f54;
  d->fac = light->f58;
  d->fb0 = light->f5c;
  d->b98 = 0;
  if (light->type == 2)
    NuMtxInv(&d->inv, &light->me0);
  if (light->b5 != 0) {
    d->v_b4 = d->tpos;
    d->v_b4.w = 1.0f / (d->f44 - d->f40);
    d->fc4 = d->colour.x;
    d->fc8 = d->colour.y;
    d->fcc = d->colour.z;
    d->fd0 = d->f40;
    d->fd4 = d->fb0;
    d->fd8 = d->fa8;
    d->fdc = d->fac;
    d->fe0 = 0.0f;
    if (light->type == 2) {
      NuMtxInv(&d->sm, &light->m60);
      NuMtxMulH(&d->sm, &d->sm, &light->me0);
      NuMtxMulH(&d->sm, &d->sm, &light->m120);
      NuMtxTranspose(&d->sm, &d->sm);
    }
  }
  shadow = light->b6;
  if (((char)g_PCSettings.shadows_enabled) == 0 ||
      g_PCSettings.shadow_method != 2) {
    shadow = 0;
  }
  if (shadow != 0) {
    FUN_007396f0((Dst007396f0 *)d, (Src007396f0 *)light, cursor, arg);
    FUN_00707840((Unk707840Dest *)d, (Unk707840Light *)light, -1);
  }
  *arr = d;
  *out = 1;
}

// FUNCTION: LEGOBATMAN 0x0073a920
int NuDeferredFilterGen::FUN_0073a920(nueffecttex_s *a, nueffecttex_s *b) {
  int i;
  int n;
  int total;
  for (i = 0; i != 16; i++) {
    PCDeviceSamplerInvalidation[i][0] = -1;
    PCDeviceSamplerInvalidation[i][1] = -1;
  }
  Unk0073a920Item *first = first_light;
  total = 0;
  if (first) {
    total = 1;
  }
  for (i = 0; i != light_count; i++) {
    if (lights[i]->flag5) {
      total++;
    }
  }
  tex14 = (total % 2) ? tex0c : tex10;
  n = 0;
  if (first) {
    FUN_00739780((Set00739780 *)first);
    FUN_007082f0((DeferredLight7082f0 *)first_light, 1, a, b);
    n = 1;
  }
  for (i = 0; i != light_count; i++) {
    if (lights[i]->flag5) {
      FUN_00739780((Set00739780 *)lights[i]);
      FUN_007082f0((DeferredLight7082f0 *)lights[i], n == 0, a, b);
      n++;
    }
  }
  return n > 0;
}

// FUNCTION: LEGOBATMAN 0x0073aa10
extern "C" int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx) {
  if (sp && sp->scene && sp->display_special)
    return NuDisplayListRndrSpecial(sp, mtx, 0, 0, 0);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0073aa40
i32 NuSpecialDrawSmoothSkin(nuhspecial_s *special, numtx_s *skin_matrices,
                            numtx_s *world_matrix) {
  if (special->scene == NULL) {
    return 0;
  }
  if (special->display_special == NULL) {
    return 0;
  }
  return NuDisplayListRndrSpecial(special, world_matrix, 2, (int)skin_matrices,
                                  0);
}

// FUNCTION: LEGOBATMAN 0x0073aa70
i32 NuSpecialDrawSmoothSkinDwa(nuhspecial_s *special, numtx_s *skin_matrices,
                               numtx_s *world_matrix, void *blend_values) {
  if (special->scene == NULL) {
    return 0;
  }
  if (special->display_special == NULL) {
    return 0;
  }
  return NuDisplayListRndrSpecial(special, world_matrix, 2, (int)skin_matrices,
                                  (int)blend_values);
}

#include "../numath/nuvec4.h"

#include "nugscn_unk.h"

void NuDisplaySceneRndr(struct nudisplay_list_s *);

// FUNCTION: LEGOBATMAN 0x0073aaa0
i32 NuSpecialDrawWith(nuhspecial_s *special, NUMTX *matrix) {
  NUMTX combined;
  if (special->scene == NULL) {
    return 0;
  }
  if (special->display_special != NULL) {
    NuMtxMul(&combined, &special->display_special->instance_mtx, matrix);
    return NuDisplayListRndrSpecial(special, &combined, 0, 0, 0);
  }
  NuMtxMul(&combined, (numtx_s *)special->special, matrix);
  return (i32)NuRndrGobj(
      special->scene->objects[special->special->instance->object_index],
      &combined);
}

struct Unk73ab20Part {
  const char *name;
  nuhspecial_s **rigid;
  nuhspecial_s *smooth;
  nuhspecial_s **alt_rigid;
  nuhspecial_s *alt_smooth;
};

struct Unk73ab20Hier {
  char pad0[0x168];
  i32 joint_count;
  char pad16c[0x174 - 0x16c];
  NUMTX *inverse_bind;
  char pad178[0x190 - 0x178];
  i32 render_count;
  Unk73ab20Part *parts;
  char pad198[4];
  void *shadow_groups;
  char pad1a0[0x1fc - 0x1a0];
  u8 *remap;
  Unk73ab20Hier *alt;
};

struct Unk6eac90Obj;
struct Unk006f2db0Obj;
struct NUHGOBJ_EVAL;

// GLOBAL: LEGOBATMAN 0x029e6514
extern i32 nuspecial_nshadowlights;
// GLOBAL: LEGOBATMAN 0x029f1964
extern i32 nuspecial_shadowLightHaveClipOverrides;
// GLOBAL: LEGOBATMAN 0x009a248c
extern int nuspecial_clip_state;
union variptr_u;
extern variptr_u *NuDisplayListStreamCursor;

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
void NuMtxMulArrayVU0(NUMTX *out, NUMTX *left, NUMTX *right, i32 count);
extern "C" i32 _NuSpecialClipTestShadowLights(struct ClipV3 *minimum,
                                              struct ClipV3 *maximum,
                                              i32 force);
i32 Unk_006f2db0(Unk006f2db0Obj *obj);
void FUN_006eac90(Unk6eac90Obj *obj, NUMTX *parent, NUMTX *base, u8 *remap);
i32 FUN_0073c990(f32 value);
void *NuScratchAlloc128(i32 size);
extern "C" void NuScratchRelease(void);

// FUNCTION: LEGOBATMAN 0x0073ab20
extern "C" i32 NuHGobjRndrMtxDwa(Unk73ab20Hier *hier, NUMTX *world,
                                 i32 render_count, i16 *render_indices,
                                 NUMTX *joints, void **weights, i32 flags) {
  NUMTX matrix;
  NUVEC min, max;
  i32 scratch_depth = 0;
  void *blend;
  void *skin;
  i32 drawn;
  i32 index;
  i32 shadow;
  i32 clip;
  i32 old_clip;
  Unk73ab20Hier *src = hier;
  i32 remap = 0;
  u8 *remap_table = NULL;
  i32 i;

  if (nuspecial_clip_state != -1) {
    clip = nuspecial_clip_state;
  } else {
    clip = FUN_00719db0((NUHGOBJ_EVAL *)hier, world, joints);
  }
  if (nuspecial_nshadowlights <= 0) {
    shadow = 0;
  } else {
    min.z = min.y = min.x = 3.402823466e+38f;
    max.z = max.y = max.x = -3.402823466e+38f;
    for (i = 0; i < hier->joint_count; i++) {
      NuMtxMulVU0(&matrix, &joints[i], world);
      if (!(min.x < matrix.m30))
        min.x = matrix.m30;
      if (!(min.y < matrix.m31))
        min.y = matrix.m31;
      if (!(min.z < matrix.m32))
        min.z = matrix.m32;
      if (!(matrix.m30 < max.x))
        max.x = matrix.m30;
      if (!(matrix.m31 < max.y))
        max.y = matrix.m31;
      if (!(matrix.m32 < max.z))
        max.z = matrix.m32;
    }
    const f64 grid = 0.2f;
    const f64 pad = grid * 0.6f;
    min.x -= grid;
    min.y -= grid;
    min.z -= grid;
    max.x += grid;
    max.y += grid;
    max.z += grid;
    min.x = (f32)(i32)((min.x - pad) / grid) * grid;
    min.y = (f32)(i32)((min.y - pad) / grid) * grid;
    min.z = (f32)(i32)((min.z - pad) / grid) * grid;
    max.x = (f32)(i32)((max.x + pad) / grid) * grid;
    max.y = (f32)(i32)((max.y + pad) / grid) * grid;
    max.z = (f32)(i32)((max.z + pad) / grid) * grid;
    shadow = _NuSpecialClipTestShadowLights((ClipV3 *)&min, (ClipV3 *)&max, 1);
  }
  if (clip != 0 || shadow != 0) {
    old_clip = nuspecial_clip_state;
    nuspecial_clip_state = clip;
    if (Unk_006f2db0((Unk006f2db0Obj *)hier)) {
      remap = 1;
      if (hier->shadow_groups == NULL && hier->alt != NULL) {
        src = hier->alt;
      }
      remap_table = src->remap;
    }
    FUN_006eac90((Unk6eac90Obj *)src, world, joints, remap_table);
    if (remap) {
      for (i = 0; i < hier->joint_count; i++) {
        if (hier->remap[i] != i) {
          joints[i] = joints[hier->remap[i]];
        }
      }
    }
    drawn = 0;
    for (index = 0; index < render_count; index++) {
      i32 layer;
      if (render_indices != NULL) {
        layer = render_indices[index];
        if (layer < 0 || layer >= hier->render_count) {
          continue;
        }
      } else {
        render_count = 1;
        layer = 0;
      }
      if (hier->parts[layer].smooth != NULL ||
          hier->parts[layer].alt_smooth != NULL) {
        *(u32 *)(*(u32 ***)&NuDisplayListStreamCursor) =
            (*(u32 *)((u32 **)NuDisplayListStreamCursor) + 15) & ~15u;
        skin = NuScratchAlloc128(hier->joint_count << 6);
        scratch_depth++;
      }
      blend = weights != NULL ? weights[index] : NULL;
      if (hier->parts[layer].rigid != NULL) {
        for (i = 0; i < hier->joint_count; i++) {
          if (hier->parts[layer].rigid[i] != NULL) {
            nuhspecial_s *h;
            NuMtxMulVU0(&matrix, &joints[i], world);
            h = hier->parts[layer].rigid[i];
            drawn |=
                (h != NULL && h->scene != NULL && h->display_special != NULL)
                    ? NuDisplayListRndrSpecial(h, &matrix, 0, 0, 0)
                    : 0;
          }
        }
      }
      if (hier->parts[layer].alt_rigid != NULL) {
        for (i = 0; i < hier->joint_count; i++) {
          if (hier->parts[layer].alt_rigid[i] != NULL) {
            nuhspecial_s *h;
            NuMtxMulVU0(&matrix, &joints[i], world);
            h = hier->parts[layer].alt_rigid[i];
            drawn |=
                (h != NULL && h->scene != NULL && h->display_special != NULL)
                    ? NuDisplayListRndrSpecial(h, &matrix, 0, 0, 0)
                    : 0;
          }
        }
      }
      if (hier->parts[layer].smooth != NULL ||
          hier->parts[layer].alt_smooth != NULL) {
        NUMTX wcopy;
        nuhspecial_s *h;
        NuMtxMulArrayVU0((NUMTX *)skin, hier->inverse_bind, joints,
                         hier->joint_count);
        wcopy = *world;
        h = hier->parts[layer].smooth;
        if (h != NULL) {
          drawn |= (h->scene == NULL)
                       ? 0
                       : ((h->display_special == NULL)
                              ? 0
                              : NuDisplayListRndrSpecial(
                                    h, &wcopy, 2, (int)skin, (int)blend));
        }
        h = hier->parts[layer].alt_smooth;
        if (h != NULL) {
          drawn |= (h->scene == NULL)
                       ? 0
                       : ((h->display_special == NULL)
                              ? 0
                              : NuDisplayListRndrSpecial(
                                    h, &wcopy, 2, (int)skin, (int)blend));
        }
      }
      if (scratch_depth > 0) {
        NuScratchRelease();
        scratch_depth--;
      }
    }
    nuspecial_clip_state = old_clip;
    nuspecial_shadowLightHaveClipOverrides = 0;
    return drawn;
  }
  nuspecial_shadowLightHaveClipOverrides = 0;
  return 0;
}

struct Unk73b110Entry {
  char pad0[0xb8];
  u8 flags;
  char padb9[7];
  i32 idx;
  i32 handle;
  char pad[0xd0 - 0xc8];
};

struct Unk73b110Item {
  char pad0[0x48];
  u8 *bits;
  char pad4c[0x20];
  i32 count;
  Unk73b110Entry *entries;
  char pad74[2];
  u8 flags;
  char pad77;
  void *vis;
};

struct Unk73b110Vis {
  char pad0[0x18];
  i32 f18;
  u8 *bits;
};

struct Unk73b110Local {
  i32 pad0[0x44];
  Unk73b110Item *item;
  i32 pad114[0x52];
};

i32 g_unk009a7270 = 1;
i32 g_unk029f4618;
struct DynLight738df0;
void *FUN_007380a0(void *a, void *b);

// FUNCTION: LEGOBATMAN 0x0073b110
void FUN_0073b110(Unk73b110Item *item, Unk73b110Vis *vis, i32 param3) {
  i32 a, b, i;
  Unk73b110Local local;
  void *p;
  Unk73b110Entry *e;
  struct {
    void *scene;
    void *special;
    void *e;
  } h;

  vis = (Unk73b110Vis *)FUN_007380a0(item->vis, &param3);
  a = (vis != 0 && g_unk009a7270 != 0 && vis->f18 != 0 && PCPortalsEnabled != 0);
  b = (g_unk029f2b30.f_38 != 0 && g_unk029e6380.nuspecial_shadow_manager != 0);
  if ((item->flags & 1) == 0 && g_unk029f4618 == 0) {
    p = item->vis;
    if (p == 0) {
      local.item = item;
      h.scene = &local;
    } else {
      h.scene = p;
    }
    for (i = 0; i < item->count; i++) {
      if ((item->entries[i].flags & 2) == 0) {
        continue;
      }
      e = &item->entries[i];
      h.e = e;
      if (b != 0 && (item->bits[e->idx] & 0x20) == 0) {
        continue;
      }
      if (a != 0 && (item->bits[e->idx] & 8) == 0 &&
          ((vis->bits[e->idx >> 3] >> (e->idx & 7)) & 1) == 0) {
        continue;
      }
      if (e != 0 && e->handle != -1 && e->handle != 0) {
        NuDisplayListRndrSpecial((nuhspecial_s *)&h, (numtx_s *)e->handle, 0, 0,
                                 0);
      } else {
        NuDisplayListRndrSpecial((nuhspecial_s *)&h,
                                 (numtx_s *)((char *)e + 0x40), 0, 0, 0);
      }
    }
  }
}

struct nudisplay_list_s {
  u32 pad0[3];
  f32 *fade_ranges; // 0x0c
  i32 clip_count;   // 0x10
  u32 pad14[5];
  f32 *fade_levels; // 0x28
  u32 pad2c[6];
  NUVEC4 *clip_bounds;  // 0x44
  u8 *visibility_flags; // 0x48
  u32 pad4c[8];
  i32 special_count;        // 0x6c
  Unk73b110Entry *specials; // 0x70
  u32 render_flags;         // 0x74: bit 2 clipped, byte 0x76 bit 0 hidden
  Unk73b110Item *gscene;    // 0x78
  u32 pad7c;
  struct nuglobalrndrstate_s *local_state; // 0x80
};

// GLOBAL: LEGOBATMAN 0x029f4614
i32 g_unk029f4614;
// GLOBAL: LEGOBATMAN 0x029f4624
i32 PCShadowPacketSequence;
i32 PCShadowPacketCount;
// GLOBAL: LEGOBATMAN 0x029f4630
i32 g_unk029f4630;
// GLOBAL: LEGOBATMAN 0x029f4634
i32 g_unk029f4634;
// GLOBAL: LEGOBATMAN 0x029f4638
char *g_unk029f4638;
// GLOBAL: LEGOBATMAN 0x029f463c
u32 g_unk029f463c;
// GLOBAL: LEGOBATMAN 0x029f4644
struct nulst_s *g_unk029f4644;

void FUN_006eb810(nuglobalrndrstate_s *p);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073b270
void NuDisplaySceneRndr(nudisplay_list_s *scene) {
  u8 visibility_context[0x2800];
  Unk73b110Local temporary_scene;
  Unk73b110Vis *visibility;
  Unk73b110Item *gscene;
  struct {
    void *scene;
    void *special;
    void *e;
  } handle;
  i32 portal_filter;
  if (g_unk029f4614 != 0) {
    return;
  }
  if ((scene->render_flags & 4) != 0) {
    NuErrorUnk006fcec0();
    return;
  }
  FUN_006eb810(scene->local_state);
  visibility = (Unk73b110Vis *)FUN_007380a0(scene->gscene, visibility_context);
  if (g_unk029f2b30.f_38 != 0 && g_unk029e6380.nuspecial_shadow_manager != 0) {
    if (visibility == 0 || (*((u8 *)visibility + 0x28) & 1) == 0) {
      FUN_00733bf0((ClipScene7338b0 *)scene);
    }
  } else {
    if (visibility == 0 || (*((u8 *)visibility + 0x28) & 1) == 0) {
      FUN_007338b0((ClipScene7338b0 *)scene,
                   (ClipVisibility7338b0 *)visibility);
    }
  }
  if (scene->clip_count != 0) {
    scene->render_flags |= 4;
  }
  Unk_006f1b00(scene);
  gscene = scene->gscene;
  if (gscene == 0) {
    temporary_scene.item = (Unk73b110Item *)scene;
    handle.scene = &temporary_scene;
  } else {
    handle.scene = gscene;
  }
  portal_filter =
      g_unk009a7270 != 0 && visibility->f18 != 0 && PCPortalsEnabled != 0;
  if ((*((u8 *)scene + 0x76) & 1) != 0 || g_unk029f4618 != 0) {
    return;
  }
  for (i32 i = 0; i < scene->special_count; ++i) {
    if ((scene->specials[i].flags & 2) == 0) {
      continue;
    }
    handle.e = &scene->specials[i];
    Unk73b110Entry *special = &scene->specials[i];
    if (portal_filter != 0 &&
        (scene->visibility_flags[special->idx] & 8) == 0 &&
        ((visibility->bits[special->idx >> 3] >> (special->idx & 7)) & 1) ==
            0) {
      continue;
    }
    if (special != 0 && special->handle != -1 && special->handle != 0) {
      NuDisplayListRndrSpecial((nuhspecial_s *)&handle,
                               (numtx_s *)special->handle, 0, 0, 0);
    } else {
      NuDisplayListRndrSpecial((nuhspecial_s *)&handle,
                               (numtx_s *)((char *)special + 0x40), 0, 0, 0);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x029f3e2c
extern nushaderprogram_s *g_unk029f3e2c;

void FUN_006f49e0(i32 mode);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

// Stand-in for 0x006fe540 (lives in numainfilter_gen_unk.cpp): gives
// 0x0073b9c0 its register convention.
static void Nu3dSetShaders(nushaderprogram_s *shaders) {
  if (shaders != 0) {
    if (g_nutex_029dcbec != shaders->vertex) {
      PCDeviceSetVertexShader(shaders->vertex);
      g_nutex_029dcbec = shaders->vertex;
    }
    if (g_nutex_029dcbf0 != shaders->pixel) {
      PCDeviceSetPixelShader(shaders->pixel);
      g_nutex_029dcbf0 = shaders->pixel;
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
}
void FUN_006e84a0();
void Unk_006ea580(i32 *width, i32 *height);

struct SscVec {
  f32 x, y, z;
};
static inline f32 SscLenSq(const SscVec &v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}
static inline f32 SscDot(const SscVec &a, const SscVec &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
static inline void SscSub(SscVec &o, const SscVec &a, const SscVec &b) {
  o.x = a.x - b.x;
  o.y = a.y - b.y;
  o.z = a.z - b.z;
}

// Stand-in for 0x007069d0 (lives in unk_007040c0.cpp): gives
// FUN_0073b470 its register convention.
static __declspec(noinline) i32 ShadowSegmentClip(const SscVec *start,
                                                  const SscVec *end,
                                                  const SscVec *point,
                                                  f32 radius0, f32 radius1) {
  __declspec(align(16)) SscVec segment;
  SscVec delta;
  SscSub(segment, *end, *start);
  f32 length = SscLenSq(segment);
  SscSub(delta, *point, *start);
  f32 dot = SscDot(segment, delta);
  f32 inverse = 1.0f / length;
  f32 projection = inverse * dot;
  projection *= projection > 0.0f;
  projection = (projection > 1.0f) + projection * (projection <= 1.0f);
  f32 distance = SscLenSq(delta);
  distance =
      distance + length * projection * projection - dot * 2.0f * projection;
  f64 sum = (f64)radius0 + radius1;
  if (distance > (f32)(sum * sum)) {
    return 0;
  }
  f64 difference = (f64)radius0 - radius1;
  f32 difference_squared = difference * difference;
  return difference_squared > distance ? 1 : 2;
}

struct Unk73b470Item {
  u8 type;
  u8 id;
  u8 pad2[2];
  void *next;
  u32 pad8[2];
};

struct Unk73b470List {
  u8 pad0[0x14];
  Unk73b470Item *mtl_last;         // 0x14
  Unk73b470Item *dynamic_geometry; // 0x18
  u8 pad1c[8];
  Unk73b470Item *items; // 0x24
  u8 pad28[0x1c];
};

struct Unk73b470Record {
  u8 pad0[0x260];
  SscVec endpoint0; // 0x260
  u32 pad26c;
  SscVec endpoint1; // 0x270
  u32 pad27c;
  f32 shadow_radius;       // 0x280
  Unk73b470List *lists[2]; // 0x284
  u8 pad28c[8];
  Unk73b470Item *cursor[2]; // 0x294
  Unk73b470Item *first[2];  // 0x29c
  Unk73b470Item *last[2];   // 0x2a4
  u8 pad2ac[0x2d0 - 0x2ac];
};

struct Unk73b470Material {
  u8 pad0[0x268];
  u8 shadow_set : 4; // 0x268
};

struct Unk73b470Object {
  i32 material_count;
  i32 *material_ids;
  i32 *item_indices;
};

struct Unk73b470Display {
  u8 pad0[8];
  Unk73b470Item *items; // 0x08
  u32 pad0c;
  i32 clip_count;                // 0x10
  Unk73b470Object *clip_objects; // 0x14
  u8 pad18[0x10];
  f32 *fade_levels; // 0x28
  u8 pad2c[0x18];
  NUVEC4 *clip_bounds;  // 0x44
  u8 *visibility_flags; // 0x48
};

struct Unk73b470Bounds {
  NUVEC4 center;
  NUVEC4 extent;
};

struct Unk73b470Scene {
  u8 pad0[0xc];
  Unk73b470Material **materials; // 0x0c
  u8 pad10[0xec];
  Unk73b470Bounds *portal_boxes; // 0xfc
  u8 pad100[0x10];
  Unk73b470Display *display_list; // 0x110
};

// GLOBAL: LEGOBATMAN 0x029f3d50
extern NUVEC g_unk029f3d50;

struct Unk73b470Shadows {
  u8 pad0[0x180];
  Unk73b470Record render_sets[6]; // 0x180
  i32 render_set_count;           // 0x1260
  void FUN_0073b470(Unk73b470Scene *scene);
};

struct __declspec(align(16)) Unk73b470Vec {
  f32 x, y, z, w;
};

static inline void Unk73b470VecSub(Unk73b470Vec &difference,
                                   const Unk73b470Vec &a,
                                   const Unk73b470Vec &b) {
  difference.x = a.x - b.x;
  difference.y = a.y - b.y;
  difference.z = a.z - b.z;
}

static inline void Unk73b470VecAdd(Unk73b470Vec &sum, const Unk73b470Vec &a,
                                   const Unk73b470Vec &b) {
  sum.x = a.x + b.x;
  sum.y = a.y + b.y;
  sum.z = a.z + b.z;
}

static inline u32 *Unk73b470StreamAlign16() {
  *(u32 *)(*(u32 ***)&NuDisplayListStreamCursor) =
      (*(u32 *)((u32 **)NuDisplayListStreamCursor) + 15) & ~15u;
  return (u32 *)((u32 **)NuDisplayListStreamCursor);
}

static inline void Unk73b470ItemSetCall(Unk73b470Item *item) { item->id = 3; }

static inline void Unk73b470ItemInit(Unk73b470Item *item, u8 type, u8 op,
                                     void *next) {
  item->type = type;
  item->next = next;
  item->id = op;
}

static inline void Unk73b470AppendItem(Unk73b470List *list, u8 type,
                                       void *next) {
  list->items->type = type;
  Unk73b470ItemSetCall(list->items);
  list->items->next = next;
  list->items++;
}

struct Unk73b440Eval {
  Unk73ab20Hier *hier;
};

// GLOBAL: LEGOBATMAN 0x009a7888
i16 g_unk009a7888[32] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31};

// FUNCTION: LEGOBATMAN 0x0073b440
i32 FUN_0073b440(Unk73b440Eval *eval, NUMTX *world, NUMTX *joints) {
  return NuHGobjRndrMtxDwa(eval->hier, world, eval->hier->render_count,
                           g_unk009a7888, joints, NULL, 0);
}

static inline void Unk73b470AppendJump(Unk73b470List *list, void *next,
                                       Unk73b470Item *item) {
  list->mtl_last->next = next;
  Unk73b470Item *target = &list->dynamic_geometry[1];
  item->type = 0x8d;
  item->next = target;
  item->id = 1;
  list->mtl_last = item;
}

// An empty function (0x006fceb0 is a lone `ret`), see nu3d_includes.cpp.

// from saga-pc nu2api/nu3d_includes.cpp
// (PC_SPECIAL_SHADOW_LIGHT::RenderSceneShadow)
// FUNCTION: LEGOBATMAN 0x0073b470
void Unk73b470Shadows::FUN_0073b470(Unk73b470Scene *scene) {
  if (g_unk00adf718 != 0 && g_unk00adf71c != 0) {
    return;
  }
  i32 set;
  for (set = 0; set < render_set_count; ++set) {
    for (i32 variant = 0; variant < 2; ++variant) {
      render_sets[set].last[variant] = render_sets[set].first[variant] =
          render_sets[set].cursor[variant] = 0;
    }
  }
  Unk73b470Display *display = scene->display_list;
  i32 instance = 0;
  for (i32 clip = 0; clip < display->clip_count; ++clip) {
    if ((display->visibility_flags[instance] & 0x21) != 0x21) {
      while (display->fade_levels[clip] != 0.0f) {
        ++clip;
      }
      ++instance;
      continue;
    }
    NUVEC4 *bounds = display->clip_bounds + instance * 2;
    __declspec(align(16)) NUVEC delta = {g_unk029f3d50.x - bounds->x,
                                         g_unk029f3d50.y - bounds->y,
                                         g_unk029f3d50.z - bounds->z};
    f32 fade_level = display->fade_levels[clip];
    if (fade_level != 0.0f) {
      f32 distance =
          (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
      while (display->fade_levels[clip] > distance) {
        ++clip;
      }
    }
    Unk73b470Object *object = &display->clip_objects[clip];
    for (set = 0; set < render_set_count; ++set) {
      Unk73b470Record &record = render_sets[set];
      Unk73b470Vec sphere;
      sphere.x = scene->portal_boxes[instance].center.x;
      sphere.y = scene->portal_boxes[instance].center.y;
      sphere.z = scene->portal_boxes[instance].center.z;
      sphere.w = scene->portal_boxes[instance].center.w;
      if (ShadowSegmentClip(&render_sets[set].endpoint0,
                            &render_sets[set].endpoint1, (SscVec *)&sphere,
                            render_sets[set].shadow_radius,
                            scene->portal_boxes[instance].center.w) != 0) {
        Unk73b470Vec extent;
        Unk73b470Vec center;
        extent.x = scene->portal_boxes[instance].extent.x;
        extent.y = scene->portal_boxes[instance].extent.y;
        extent.z = scene->portal_boxes[instance].extent.z;
        center.x = scene->portal_boxes[instance].center.x;
        center.y = scene->portal_boxes[instance].center.y;
        center.z = scene->portal_boxes[instance].center.z;
        Unk73b470Vec minimum;
        Unk73b470Vec maximum;
        Unk73b470VecSub(minimum, center, extent);
        Unk73b470VecAdd(maximum, center, extent);
        if (((PCFrustumClipSet *)this)
                ->TestBox((NUVEC *)&minimum, (NUVEC *)&maximum, set)) {
          for (i32 i = 0; i < object->material_count; ++i) {
            Unk73b470Material *material =
                scene->materials[object->material_ids[i]];
            Unk73b470List *list =
                material->shadow_set > 0 ? record.lists[1] : record.lists[0];
            i32 variant = list - record.lists[0];
            if (record.cursor[variant] >= record.last[variant]) {
              if (record.cursor[variant] > record.last[variant]) {
                NuErrorUnk006fceb0();
              }
              u32 *stream = Unk73b470StreamAlign16();
              record.cursor[variant] = (Unk73b470Item *)((*stream + 15) & ~15u);
              *stream = ((*stream + 15) & ~15u) + 0x310;
              if (record.last[variant] != 0) {
                Unk73b470ItemInit(record.last[variant], 0x8d, 1,
                                  record.cursor[variant]);
              } else {
                record.first[variant] = record.cursor[variant];
              }
              record.last[variant] = (Unk73b470Item *)(*stream - 0x10);
            }
            Unk73b470ItemInit(record.cursor[variant], 0x80, 3,
                              scene->materials[object->material_ids[i]]);
            record.cursor[variant][1] =
                display->items[object->item_indices[i] - 1];
            record.cursor[variant][2] = display->items[object->item_indices[i]];
            Unk73b470ItemSetCall(&record.cursor[variant][1]);
            Unk73b470ItemSetCall(&record.cursor[variant][2]);
            record.cursor[variant] += 3;
          }
        }
      }
    }
    while (display->fade_levels[clip] != 0.0f) {
      ++clip;
    }
    ++instance;
  }
  FUN_0073b110((Unk73b110Item *)display, 0, 0);
  for (set = 0; set < render_set_count; ++set) {
    Unk73b470Record &record = render_sets[set];
    for (i32 variant = 0; variant < 2; ++variant) {
      Unk73b470List *list = record.lists[variant];
      if (record.first[variant] != 0) {
        NuDisplayListLinkItems((Unk006f16d0Item *)list, 1);
        Unk73b470AppendItem(list, 0x80, scene->materials[0]);
        Unk73b470AppendJump(record.lists[variant], record.first[variant],
                            record.cursor[variant]);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0073b9c0
void NuDeferredFilterGen::render() {
  nueffecttex_s *tex = d3dCore.render_textures[0];
  i32 mode = g_unk029dcc24;
  nueffecttex_s *b = d3dCore.render_textures[2];
  nueffecttex_s *a = d3dCore.render_textures[1];
  nueffecttex_s *c = d3dCore.depth_texture != 0 ? d3dCore.depth_texture
                                                : d3dCore.render_textures[3];
  i32 width;
  NuMovieGrabClear(0x800, 0, 1.0f);
  char ok = (char)FUN_0073a920(a, c);
  FUN_006f49e0(mode);
  if (mode == 3) {
    Nu3dSetShaders(g_unk029f3e2c);
    if (tex != 0) {
      u32 *s = PCGraphicsEffectTextureSampler(tex);
      if (PCDeviceSamplerInvalidation[0][0] != s[0] ||
          PCDeviceSamplerInvalidation[0][1] != s[1]) {
        PCGraphicsSetSamplerTuple(0, PCGraphicsEffectTextureSampler(tex));
      }
    }
    PCGraphicsBindEffectTexture(tex, 0);
    FUN_006e84a0();
  }
  i32 w = 0;
  i32 h = 0;
  Unk_006ea580(&w, &h);
  i32 filter;
  width = PCGraphicsEffectTextureWidth(b);
  if (width == w && PCGraphicsEffectTextureHeight(b) == h) {
    filter = 1;
  } else {
    filter = 2;
  }
  PCGraphicsEffectTextureSetFilterFields(a, 1, 1, 0);
  PCGraphicsEffectTextureSetFilterFields(b, filter, filter, 0);
  PCGraphicsEffectTextureSetFilterFields(c, 1, 1, 0);
  FUN_00708c80(b, a, c);
  if (ok != 0) {
    FUN_00708a40(b, a, c);
  }
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 2);
  PCGraphicsBindEffectTexture(0, 6);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  PCDeviceSetRenderState(0x34, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073bb60
void NuGScnRndr(NUGSCN *scene) {
  if (scene->additional_scenes != NULL && scene->frame_reset_marker > 0) {
    NuDisplaySceneRndr(
        scene->additional_scenes[scene->frame_reset_marker - 1]->display_list);
  } else {
    NuDisplaySceneRndr(scene->display_list);
  }
  ++scene->frame_reset_marker;
}

// FUNCTION: LEGOBATMAN 0x0073bbb0
void FUN_0073bbb0(Unk73b470Shadows *shadows, Unk73b470Scene *scene) {
  shadows->FUN_0073b470(scene);
}
