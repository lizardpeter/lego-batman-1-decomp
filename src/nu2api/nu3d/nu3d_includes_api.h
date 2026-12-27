#pragma once
// What other files use of nu2api/nu3d/nu3d_includes.cpp.

#include "../nucore/common.h"

struct Unk_006ff540Arg;
struct Blk28;
struct FilterParamsSrc;
struct Unk6ff680Params;
struct nushaderprogram_s;
struct nueffecttex_s;

void Unk_006ffb10(u32, u32);
void Unk_006ffb40(void);
void FUN_007000d0(nueffecttex_s *info, i32 lod, nueffecttex_s *tex0, i32 nib,
                  nushaderprogram_s *shaders, nueffecttex_s *tex1);
void Unk_006fcea0(...);
void Unk_006fceb0(...);
i32 Unk_006fcec0(...);
void Unk_006fced0(...);
void FUN_006ff1a0(i32 flag);
void FUN_006ff600(i32 a, f32 b, f32 c, i32 d);
void FUN_006ff680(Unk6ff680Params *p);
void FUN_006ff7c0(i32 final_pass);
void FilterParamsSet(FilterParamsSrc *s);
i32 NuPostEffectIsInitialised(u32 mask);
void NuPostEffectReset(void);
void NuPostFiltersResetAll(void);
void Unk_006ff500(Blk28 *src);
void Unk_006ff540(Unk_006ff540Arg *a);
void Unk_006ff660(i32 v);

struct nuvec_s;

extern "C" i32 NuIrradianceApply(void *obj, nuvec_s *pv, nuvec_s *pout,
                                 nuvec_s *paxes);

struct Cam00705500;
struct Unk706d40Light;
struct Unk7150Ctl;
struct nucamera_s;
struct nuvec4_s;

void FUN_00706c90(char *p, nushaderprogram_s *);
void FUN_00706d40(Unk706d40Light *light, nueffecttex_s *tex6,
                  nueffecttex_s *tex2, nueffecttex_s *tex0);
void FUN_00707150(Unk7150Ctl *p, i32 level);
extern "C" void NuOcclusionManagerBeginFrame(void);
Cam00705500 *NuDynamicLightAlloc(void);
void PostShadowComputeFrustumCube(const nucamera_s *camera, nuvec4_s *corners,
                                  nuvec4_s *plane);
i32 PostShadowComputePlanes(const nuvec4_s *direction, const nuvec4_s *corners,
                            nuvec4_s *planes);
void PostShadowComputeCapsule(const nuvec4_s *direction,
                              const nuvec4_s *corners, nuvec4_s *center,
                              nuvec4_s *endpoint, f32 *radius);

extern "C" i32 NuMovieGrabFrame(void);

struct AnimHdrView;
union DWA_CURVE_CELL;
struct NUANIM_TIME2;

extern "C" void NuPause(i32 paused);
extern "C" f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *curve, NUANIM_TIME2 *time,
                                     u32 format);
void NuAnimData2CalcTime(AnimHdrView *animation, f32 frame, NUANIM_TIME2 *time);

struct nuinstanim_s;
struct nugscn_s;
struct ANI3_BUFFER;
struct ANI3_JOINT;
struct GScnEndFrameView;
struct InstAnimEndFrameView;
struct NUHGOBJ_EVAL;
struct NUHGOBJ_JOINT_OVERRIDE;
struct SetMtxM;
struct SetMtxSpecial;
struct SetPosSpecial;
struct SpecialEndView;
struct Unk0072d640Anim;
struct ani3_playheader_s;
struct nuhspecial_s;
struct numtx_s;
struct vufnt_s;

void FUN_0070b740(u32 *a, u32 param, u32);
extern "C" f32 NuAnimEndFrameOld(void *animation_data);
f32 NuGScnInstanceAnimEndFrame(nugscn_s *scene,
                               nuinstanim_s *animation_instance);
i32 FUN_0070c860(ani3_playheader_s *anim, f32 frame, ANI3_BUFFER *buffer,
                 i32 joint_count, i32 first_joint, void *object);
i32 FUN_0070d900(ani3_playheader_s *anim, f32 frame, ANI3_BUFFER *buffer,
                 f32 blend, i32 joint_count, i32 first_joint, f32 *root,
                 void *object);
extern "C" f32 NuSpecialGetAnimEndFrame(SpecialEndView *special);
void FUN_0072d000(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object, numtx_s *matrices,
                  void (*root_fn)(numtx_s *, void *, nuvec_s *, nuvec_s *,
                                  nuvec_s *, f32),
                  nuvec_s *root_translation, void *root_data);
void FUN_0072d530(ANI3_BUFFER *buffer, ani3_playheader_s *anim, f32 frame,
                  i32 blend_anim, f32 blend, i32 first_joint, void *object,
                  ANI3_JOINT *out);
void FUN_0072d640(Unk0072d640Anim *anim, i32 node, f32 frame, numtx_s *matrix);
extern "C" void NuSpecialSetDrawMtx(SetMtxSpecial *special, SetMtxM *matrix);
extern "C" void NuSpecialSetDrawPos(SetPosSpecial *special, nuvec_s *position);
extern "C" void NuSpecialUpdate(nuhspecial_s *special);
extern "C" void NuQFntSetPointSize(vufnt_s *fontp, f32 width, f32 height);
void FUN_0072ffc0(nucamera_s *camera, i32 fast);
void FUN_00730730(f32 *m, nuvec_s *dir);
extern "C" void
NuAnimBuffProceduralAnimation(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object,
                              i32 override_count,
                              NUHGOBJ_JOINT_OVERRIDE *overrides);
extern "C" void NuTimeBarInitEx(variptr_u *buffer, variptr_u end);

struct QFntUtf8Unk;
struct QFntViewUnk;
struct TEXTURE_ANIM_PROGRAM;
struct nugspline_s;
struct numtl_s;
struct vucharidx_s;

i32 NuSpecialFindSubstr(nugscn_s *scene, nuhspecial_s *dest, char *pattern,
                        i32 capacity, i32 flags);
extern "C" nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
extern "C" numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
extern "C" char *NuSpecialGetName(nuhspecial_s *sp);
extern "C" void NuSpecialConstTint(i32 enabled, nuvec_s *tint);
extern "C" i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
extern "C" i32 NuSpecialGetOnScreenFn(nuhspecial_s *special);
extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" numtl_s *NuSpecialGetMtl(nuhspecial_s *special, i32 index);
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max);
extern "C" void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center,
                                   f32 *radius);
extern "C" f32 NuSpecialGetOriginRadius(nuhspecial_s *sp);
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern "C" nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
extern "C" i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
extern "C" nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
extern "C" void NuQFntPushPrintMode(u32 mode);
extern "C" void NuQFntPopPrintMode(void);
f32 NuQFntGetLengthScale(void);
f32 NuQFntGetHeightScale(void);
extern "C" void NuQFntPushCoordinateSystem(i32 mode);
extern "C" void NuQFntPopCoordinateSystem(void);
extern "C" u16 UnicodeToIndexFast(vucharidx_s *map, i32 count, u16 unicode);
extern "C" f32 NuQFntPrintLenW(QFntViewUnk *font, u16 *str);
f32 NuQFntStringWidthUTF8Unk(QFntUtf8Unk *font, char *str);
extern "C" f32 NuQFntHeight(vufnt_s *font);
extern "C" f32 NuQFntBaseline(vufnt_s *font);
extern "C" void NuQFntSet(vufnt_s *font);
extern "C" void NuQFntSetScale(vufnt_s *font, f32 x_scale, f32 y_scale);
extern "C" void NuQFntSetColour(vufnt_s *font, u32 colour);
extern "C" f32 NuQFntPrintLenV(vufnt_s *font, const char *fmt, char *args);
extern "C" void NuQFntMoveRS(void *stream, vufnt_s *font, f32 x, f32 y, f32 z);
extern "C" void NuQFntSetScale2d(vufnt_s *font, f32 x_scale, f32 y_scale);
void Unk_00711090(i32);
extern "C" void NuTexAnimProgInit(TEXTURE_ANIM_PROGRAM *program);
extern "C" void NuTexAnimProgAssembleEnd(TEXTURE_ANIM_PROGRAM *program);
extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name,
                             i32);
extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

struct Blk8;
struct DwaAnim;
struct Unk714980Block;
struct Unk714a70Block;

extern "C" TEXTURE_ANIM_PROGRAM *NuTexAnimProgReadScript(char *path, variptr_u *buffer,
                                                 variptr_u end, i32 fps);
extern "C" void NuHGobjEval(NUHGOBJ_EVAL *object, i32 override_count,
                            NUHGOBJ_JOINT_OVERRIDE *override_data,
                            numtx_s *matrices);
void **NuHGobjEvalDwaBlend(i32 count, i16 *indices, DwaAnim *animation,
                           f32 frame);
extern "C" void **NuHGobjEvalDwaBlend2(i32 count, i16 *indices,
                                       DwaAnim *animation_a, f32 frame_a,
                                       DwaAnim *animation_b, f32 frame_b,
                                       f32 blend);
i32 SetRndrBlock(Blk8 *src, i32 value);
void Unk_SetPostBlock(void *unused, Unk714980Block *src);
void Unk_007149e0(Unk714a70Block *src);
void SetUnk029f2d88(i32 v);
extern "C" i32 NuRndrBeginScene(i32 flags);
i32 FUN_00713aa0(i32, i32, i32);

struct AnimFixHdr0072c390;
struct Unk006efba0Mtl;
struct Unk006efcf0Obj;
struct Unk00731760Scene;
struct Unk007325c0Obj;
struct Unk6f0520Scene;
struct numtlshader_s;
struct nunativetex_s;

extern "C" void NuMtlUpdatePS(numtl_s *material);
void NuMtlSetShaderDesc(numtl_s *mtl, numtlshader_s *src);
void FUN_006efba0(Unk006efba0Mtl *m);
void FUN_006efcf0(Unk006efcf0Obj *obj);
void Unk_006f01e0(numtl_s *, i32);
i32 Unk_006f04e0(i32, i32);
void FUN_00727880(i32, i32);
extern "C" void NuMtlUpdate(numtl_s *mtl);
extern "C" numtl_s *NuMtlCreate(i32 count);
extern "C" numtl_s *NuMtlCreateEx(i32 count, u32 plane);
extern "C" numtl_s *NuMtlCreate3D(i32 count);
extern "C" numtl_s *NuMtlCreateEx3D(i32 count, u32 plane);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
extern "C" void NuMtlDestroy(numtl_s *material);
extern "C" void NuShaderMtlDescInit(numtlshader_s *m);
extern "C" i32 NuTexCreateNative(nunativetex_s *tex);
nunativetex_s *NuTextureGetDimensions(i32 tex_id);
i32 NuTexRegisterDimensions(nunativetex_s *tex);
extern "C" void NuTexDestroy(i32 tex_id);
int FUN_00728340(Unk00731760Scene *scene, int id);
AnimFixHdr0072c390 *FUN_0072c390(AnimFixHdr0072c390 *data, u32 delta,
                                 i32 external_delta, u32 flags);
extern "C" void NuGScnRemove(Unk007325c0Obj *obj);
i32 FUN_007284b0(i32 a, i32 b);
i32 FUN_006f0520(variptr_u *cursor, variptr_u end, i32 file, void *a4,
                 Unk6f0520Scene *scene);

struct ANI3_HEADER;
struct CutDrawHier;
struct Hdr00737650;
struct NUGSCN_s;
struct QFntFile_s;
struct Unk0072eb50Anim;
struct Unk0072eb50Obj;
struct Unk00731950List;
struct Unk00732530Obj;
struct Unk73a5e0Light;
struct Unk73ab20Hier;

extern "C" QFntFile_s *NuQFntDuplicate(QFntFile_s *font, i32 flags, i32 plane,
                                       variptr_u *buffer, variptr_u *end);
extern "C" void *NuQFntLoadPtr(char *name, char *texture_path, i32 flags,
                               i32 plane, variptr_u *buffer, variptr_u *end);
extern "C" void NuQFntMove2d(QFntFile_s *font, f32 x, f32 y, f32 z);
extern "C" void NuHGobjEvalAnim2Root(
    Unk0072eb50Obj *object, Unk0072eb50Anim *animation, f32 time,
    i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides, numtx_s *matrices,
    void (*root_fn)(numtx_s *, void *, nuvec_s *, void *, nuvec_s *, f32),
    void *root_data);
i32 FUN_00731760(Unk00731760Scene *scene, i32 id);
i32 FUN_00731950(Unk00731950List *list, i32 tid);
void NuTexDestroyId(i32 texture_id);
void NuHGobjDestroy(void *obj);
void FUN_007328a0(nuvec_s *p, f32 r, i32 a, i32 b, i32 c, i32 d);
void *FUN_00737650(u16 tag, Hdr00737650 **pp);
extern "C" void NuAnimData2CalcMatrix(i32 a, i32 b, f32 c, numtx_s *d);
void NuQFntPrintV(vufnt_s *font, const char *fmt, char *args);
extern "C" void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation,
                                 f32 time, i32 override_count,
                                 NUHGOBJ_JOINT_OVERRIDE *overrides,
                                 numtx_s *matrices);
void FUN_00737d60(CutDrawHier *a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g,
                  i32 h, numtx_s *i);
void FUN_00737e10(i32);
extern "C" void NuGScnUpdate(NUGSCN_s *scene, f32 delta);
void *FUN_007398c0(Hdr00737650 *block, i32 tag);
extern "C" f32 NuQFntPrintJustifiedW(vufnt_s *font, u16 *text, f32 x, f32 y,
                                     f32 z, f32 sx, f32 sy, f32 width,
                                     f32 line_spacing, u32 colour,
                                     numtx_s *matrix);
extern "C" i32 NuDisplayListRndrSpecial(nuhspecial_s *sp, numtx_s *matrix,
                                        i32 skinned, i32 skin, i32 weights);
void FUN_0073a5e0(Unk73a5e0Light *light, char **cursor, i32 arg, void **arr,
                  i32 *out);
extern "C" i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern "C" i32 NuHGobjRndrMtxDwa(Unk73ab20Hier *hier, numtx_s *world,
                                 i32 render_count, i16 *render_indices,
                                 numtx_s *joints, void **weights, i32 flags);
void *FUN_00737880(i32 a, i32 b, i32 c);
void NuQFntPrintEx(vufnt_s *font, i32 x, i32 y, i32 alignment,
                   const char *format, ...);
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u end, char *path);
extern "C" Unk00732530Obj *NuGHGRead(char *path, variptr_u *buf, variptr_u end);
extern "C" void NuGScnRndr(struct NUGSCN_s *scene);

struct Cam716b20;

extern "C" nucamera_s *NuCameraCreate(void);
nucamera_s *NuCameraGetAxes(void);
numtx_s *NuCameraGetMtx(void);
numtx_s *NuCameraGetViewportMtx(void);
numtx_s *NuCameraGetScissorMtx(void);
extern "C" u8 *NuCameraGetClippingMtx(void);
extern "C" void NuCameraTransformScreenClip(nuvec_s *screen, nuvec_s *world,
                                            i32 count, numtx_s *matrix);
i32 FUN_00716930(nuvec_s *pts, i32 count, numtx_s *m);
f32 DistSqrToUnk716a80(nuvec_s *a);
void GetUnk716ae0(nuvec_s *out);
void SetCameraUnk716b20(Cam716b20 *cam);
extern "C" i32 NuCameraClipTestExtentsAxisAligned(nuvec_s *center,
                                                  nuvec_s *extent,
                                                  f32 far_clip);
extern "C" f32 NuCameraFOVToFocalLen(f32 fov);

struct PortalRefOut;
struct RiaScene;
struct Unk7183e0Result;
struct Unk719950Table;
struct nuplane_s;
struct state_anim_s;

extern "C" void NuTimeBarSlotReset(i32 set, i32 slot);
void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 value);
i32 NuTimeBarSlotEnd(i32 bar, i32 slot);
extern "C" void NuTimeBarSlotSetEx(i32 bar, i32 slot, i32 a, i32 value);
extern "C" void NuTimeBarSetRender(i32);
extern "C" void NuVisiInstTree(Unk7183e0Result *result, void *scene);
extern "C" void NuPortalSetActive(NUGSCN_s *scene, i32 portal_id, i32 active);
extern "C" void NuPortalMaxDepth(NUGSCN_s *scene, i32 depth);
extern "C" i16 NuPortalWhichRoom(NUGSCN_s *scene, nuvec_s *position);
extern "C" i32 clipTestBox(nuvec_s *minimum, nuvec_s *maximum,
                           nuplane_s *planes, i32 plane_count);
extern "C" i32 StateAnimEvaluate2(state_anim_s *state, u8 *index, u8 *value,
                                  f32 frame);
extern "C" i32 StateAnimEvaluate(Unk719950Table *tbl, u8 *idx, u8 *out, f32 t);
extern "C" state_anim_s *StateAnimFixPtrs(state_anim_s *state, i32 delta);
extern "C" i32 NuGScnNumSpecials(RiaScene *scene);
extern "C" void NuGScnGetSpecial(PortalRefOut *out, RiaScene *scene, i32 idx);
extern "C" i32 NuHGobjGetLayerIndex(const char *name, NUHGOBJ_EVAL *object);
i32 FUN_00719db0(NUHGOBJ_EVAL *object, numtx_s *mtx, numtx_s *mtxs);
extern "C" i32 NuPortalVisibility(struct NUGSCN_s *scene);

struct CurveV4;
struct NURND_VERTEX3D;
struct RndrVtx3d_s;
struct nuvpcurrent_s;

void FUN_0071a710(nuvpcurrent_s *out);
extern "C" char *NuVpGetCurrentViewport(void);
extern "C" void NuRndrRect(f32 x, f32 y, f32 z, f32 width, f32 height, f32 u0,
                           f32 v0, f32 u1, f32 v1, u32 colour,
                           numtl_s *material);
extern "C" void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour,
                              numtl_s *material);
extern "C" void NuRndrRectUV2dNoScale(f32 x, f32 y, f32 z, f32 width,
                                      f32 height, f32 u0, f32 v0, f32 u1,
                                      f32 v1, u32 colour, numtl_s *material);
extern "C" void NuRndrRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0,
                                f32 u1, f32 v1, u32 colour, numtl_s *material);
extern "C" void NuRndrGradRect2di(i32 x, i32 y, i32 w, i32 h, u32 *colours,
                                  numtl_s *material);
extern "C" i32 NuRndrLine3d(RndrVtx3d_s *vertices, numtl_s *material,
                            void *matrix);
extern "C" i32 NuRndrTriStrip3dClip(NURND_VERTEX3D *vertices, i32 count,
                                    numtx_s *matrix, void *material);
extern "C" void NuRndrSphere(nuvec_s *centre, f32 radius, i32 colour,
                             f32 vertical_scale);
extern "C" void NuRndrCurve(CurveV4 *pts, i32 count, i32 sub, f32 width, f32 h,
                            void *material, u32 colour, f32 maxd);
extern "C" void NuRndrGradRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0,
                                    f32 u1, f32 v1, u32 *colours,
                                    numtl_s *material);

struct Unk720f40Special;
struct nudisplay_scene_view_s;
struct nudisplaylistitem_s;
struct nuwind_s;

extern "C" void NuWindAnimate(nuwind_s *wind, f32 frame_time);
void FUN_00720810(nudisplay_scene_view_s *sc, u32 *p);
void FUN_00720900(nudisplay_scene_view_s *sc);
extern "C" void NuDisplayListUpdateSpecial(Unk720f40Special *special);
extern "C" void NuDisplayListAnimateMtls(f32 frame_time);
extern "C" void NuDisplayListExecute(nudisplaylistitem_s *item,
                                     void (**handlers)(void *));
extern "C" void NuLgtLaser(i32 type, f32 width, f32 segment_length,
                           f32 width_wobble, nuvec_s *start, nuvec_s *delta,
                           i32 colour, f32 end_width, f32 length);
void FUN_00725880(u32 *cursor, i32);
void FUN_007216d0(void);
bool IsUnk720790Positive(i32 index);
void Unk_007207b0(void);
void Unk_007207c0(void);
