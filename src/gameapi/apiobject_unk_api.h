#pragma once
// What other files use of gameapi/apiobject_unk.cpp.

#include "../nu2api/nucore/common.h"

struct ANIMPACKET_s;
struct APICHARACTERMODEL;
struct APICHARACTERMODELLIST_s;
struct APIDEBRISSYS_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARACTER_MODEL_LAYERS;
struct MINIANIMPACKET_s;
struct PoiLayersAt59a2c0;
struct numtx_s;
struct nuvec_s;

extern "C" f32 AnimEndFrame(CHARACTERMODEL_s *model, i32 animation);
extern "C" u32 AnimFlags(CHARACTERMODEL_s *model, i32 animation);
extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type,
                             nuvec_s *position);
extern "C" i32 AddGameDebrisMom(APIDEBRISSYS_s *system, i32 type,
                                nuvec_s *position, i32 count,
                                nuvec_s *momentum);
extern "C" APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
extern "C" void APIDumpCharacterModels(i32 mode);
extern "C" i16 FindAnimIX(CHARACTERDATA_s *character, char *name);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);
extern "C" void StoreLocatorCoordinates(PoiLayersAt59a2c0 *layers,
                                        numtx_s *world, numtx_s *joints,
                                        nuvec_s *vecs, numtx_s *mtxs);
extern "C" void EvalModelAnim(CHARACTER_MODEL_LAYERS *model,
                              ANIMPACKET_s *packet, numtx_s *world_matrix,
                              numtx_s *joint_matrices, void ***dwa_output,
                              nuvec_s *locator_positions,
                              numtx_s *locator_matrices, u32 layer_mask);
extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern "C" void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation);
extern "C" void SetAnimTimeRandom(CHARACTERMODEL_s *model,
                                  ANIMPACKET_s *packet);
extern "C" void UpdateAnimPacket(CHARACTER_MODEL_LAYERS *model,
                                 ANIMPACKET_s *packet, f32 frame_step,
                                 f32 movement_speed, f32 blend_step,
                                 f32 backwards_multiplier);
extern "C" void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini_packet,
                                      ANIMPACKET_s *packet);
extern "C" void UpdateMiniAnimPacket(CHARACTER_MODEL_LAYERS *model,
                                     MINIANIMPACKET_s *mini_packet,
                                     f32 frame_step, f32 movement_speed,
                                     f32 blend_step);
extern "C" f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target,
                            i32 source);
extern "C" i32 CurrentAnim(ANIMPACKET_s *packet);
extern "C" i32 AnimSpeedXZ(CHARACTERMODEL_s *model, i32 animation, f32 *x,
                           f32 *z);
extern "C" f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
extern "C" f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
extern "C" f32 AnimStopFrame(CHARACTERMODEL_s *model, i32 animation);
extern "C" void AnimListFrameArray(CHARACTERMODEL_s *model, i32 animation,
                                   f32 *frames);
void FUN_0059b860(char *hierarchy, i32 world, i32 render_count, i16 *indices,
                  i32 joints, i32 weights, i32 render_flags);
extern "C" i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id,
                           i32 *out_index);
extern "C" i32 ActionFromName(const char *name);
extern "C" i32 FindGameDebris(APIDEBRISSYS_s *debris_sys, char *name);
extern "C" i32 AddGameDebrisXYZ(APIDEBRISSYS_s *system, i32 type, f32 x, f32 y,
                                f32 z);
extern "C" APIDEBRISSYS_s *InitGameDebris(variptr_u *cursor, variptr_u *end,
                                          i32 count, i32 flags, char **names,
                                          i32 page);
