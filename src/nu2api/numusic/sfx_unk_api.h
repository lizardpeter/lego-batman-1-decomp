#pragma once
// What other files use of nu2api/numusic/sfx_unk.cpp.

#include "../nucore/common.h"

struct debris_info_s;
struct debris_key_s;
struct debris_render_chunk_s;
struct numtl_s;
struct nuvec_s;
struct sfx_file_info_s;

#ifdef __cplusplus
extern "C" {
#endif
i32 GetSfxId(const char *name);
void PlaySfxAndSetPitch(char *name, struct nuvec_s *position, f32 pitch);
struct numtl_s *CreateCopyMat(struct numtl_s *source, i32 enable_uv_mode,
                              i32 alpha_mode, i32 depth_mode, i32 filter_mode);
void AddChunkToRenderStack(struct debris_render_chunk_s *chunk,
                           struct debris_render_chunk_s **stack);
void DebrisStatusAlwaysOff(i32 *handle);
void DebrisStatusAlwaysOn(i32 *handle);
void DebFreeOrphansInstantly(struct debris_info_s *effect);
void DebrisDrawCalculateClipBoxes(struct debris_info_s *effect,
                                  struct debris_key_s *key);
void DebrisProcessControlChunks(i32 panel_time);
i32 LookupDebrisEffectPageIgnore(char *name, i8 page, i32 ignore);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
void SetSfxGlobalF32(f32 v);
void SfxSetFileTable(struct sfx_file_info_s *records);
void DebrisInfoLock(i32 index);
#endif
