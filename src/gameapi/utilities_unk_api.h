#pragma once
// What other files use of gameapi/utilities_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct SPLINEPOS_s;
struct WORLDINFO_s;
struct nugspline_s;
struct nuhspecial_s;
struct numtx_s;
struct nuvec_s;

void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *result);
void QuatInterpolateRotationMatrix(numtx_s *result, numtx_s *first,
                                   numtx_s *second, f32 fraction);
void PointAlongSpline(nugspline_s *spline, f32 along, nuvec_s *position,
                      u16 *angle, u16 *pitch, i32 looping);
f32 SplineLength(nugspline_s *spline, i32 closed);
i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction, nuvec_s *center,
                        f32 radius_squared, f32 *distance_squared);
void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);
i32 OutSideSplineArea(nuvec_s *position, nugspline_s *spline, nuvec_s *edge_end,
                      nuvec_s *edge_start, i32 inside);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix,
              i32 include_instance_translation);
void EvalAnim2(nuhspecial_s *special, f32 frame);
void SetAnimFrame(nuhspecial_s *special, f32 frame);
i32 Draw3DObject(WORLDINFO_s *world, i32 object_index, nuvec_s *position,
                 u16 x_rotation, u16 y_rotation, u16 z_rotation, f32 scale_x,
                 f32 scale_y, f32 scale_z, i32 rotate_order);
i32 Draw3DObjectMtx(WORLDINFO_s *world, i32 object_index, numtx_s *mtx);
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                      f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha);
i32 DrawPanel3DObjectMtxNoAlpha(nuhspecial_s *special, numtx_s *matrix);
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);
u8 StreakTimeCharFromFloat(f32 time);
void Unk_005b2cd0(char *, char *);
void InitSplinePosition(SPLINEPOS_s *position, nugspline_s *spline,
                        f32 distance, i32 looping);
i32 qrand(void);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
