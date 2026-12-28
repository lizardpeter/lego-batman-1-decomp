// gameapi/unk_005a1700.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_005a1700_api.h"

#include "../batman/players_unk_vars.h"
#include "../batman/unk_0041d1c0_vars.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

#include "../nu2api/numath/numath_includes_api.h"
#include "utilities_unk_api.h"

// FUNCTION: LEGOBATMAN 0x005a1700
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005a1700(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
#include "../batman/worldinfo_unk.h"
#include "gamepads_unk.h"
#include "../batman/leveldata_unk.h"
#include "../batman/gamecamera_s.h"

typedef struct KEEP_SCREEN_PLANE { // size 0x18
  NUVEC point;                     // 0x00
  NUVEC normal;                    // 0x0c
} KEEP_SCREEN_PLANE;

struct GAMECAMERA_s;
extern GAMECAMERA_s *GameCam;

struct GAMECAMERA_s;
// FUNCTION: LEGOBATMAN 0x005a1720
void CamResetFloats_005a1720(GAMECAMERA_s *cam_) {
  GAMECAMERA_s *cam = (GAMECAMERA_s *)cam_;
  if (cam == 0) {
    cam = ((GAMECAMERA_s *)GameCam);
  }
  cam->adjusted_pitch_offset = 0.0f;
  cam->adjusted_yaw_offset = 0.0f;
  cam->f230 = 0.0f;
  cam->f234 = 0.0f;
  cam->f228 = 0.0f;
  cam->f22c = 0.0f;
  cam->f218 = 0.0f;
  cam->f21c = 0.0f;
  cam->f220 = 0.0f;
  cam->f224 = 1.0f;
}

f32 SeekLinearF(f32 current, f32 target, f32 step);
f32 SeekValF(f32 current, f32 target, f32 step);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00ab3960
struct GameObject_s;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00a96094
i32 (*g_unk00a96094)(GameObject_s *);
// GLOBAL: LEGOBATMAN 0x0095f740
i32 GAMEPAD_DUP = 4096;
// GLOBAL: LEGOBATMAN 0x0095f744
i32 GAMEPAD_DDOWN = 16384;
// GLOBAL: LEGOBATMAN 0x0095f748
i32 GAMEPAD_DLEFT = 32768;
// GLOBAL: LEGOBATMAN 0x0095f74c
i32 GAMEPAD_DRIGHT = 8192;
// GLOBAL: LEGOBATMAN 0x0095f630
static i32 g_unk0095f630 = 10;
// GLOBAL: LEGOBATMAN 0x0095f634
static i32 g_unk0095f634 = 15;
struct WORLDINFO_s;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00869d58
extern f32 g_unk00869d58;
// GLOBAL: LEGOBATMAN 0x00851084
extern f32 g_unk00851084;

// FUNCTION: LEGOBATMAN 0x005a1770
void CamPadSway_005a1770(GAMECAMERA_s *cam_) {
  GAMECAMERA_s *cam = (GAMECAMERA_s *)cam_;
  if (cam == 0) {
    cam = ((GAMECAMERA_s *)GameCam);
  }
  cam->f228 = 0.0f;
  cam->f22c = 0.0f;
  if (MiniCutCam == 0) {
    f32 n = 0.0f;
    for (i32 i = 0; i < 2; i++) {
      GameObject_s *pl = (GameObject_s *)Player[i];
      if (pl != 0 && (pl->flags1fc & 0x80) && pl->aux->bound_pad != 0) {
        f32 xv, yv;
        i32 mode = 1;
        if (g_unk00a96094 != 0)
          mode = g_unk00a96094(pl);
        if (mode == 2) {
          GAMEPAD_s *pad = ((GameObject_s *)Player[i])->aux;
          if (pad->input_mode == 1) {
            u32 btn = pad->buttons_held;
            u32 m = btn & (GAMEPAD_DLEFT | GAMEPAD_DRIGHT);
            if (m == GAMEPAD_DLEFT)
              xv = -1.0f;
            else if (m == GAMEPAD_DRIGHT)
              xv = 1.0f;
            else
              xv = 0.0f;
            m = btn & (GAMEPAD_DUP | GAMEPAD_DDOWN);
            if (m == GAMEPAD_DUP)
              yv = -1.0f;
            else if (m == GAMEPAD_DDOWN)
              yv = 1.0f;
            else
              yv = 0.0f;
          } else {
            xv = (f32)(((GameObject_s *)Player[i])
                           ->aux->bound_pad->analog_left_x -
                       127.5);
            xv = xv * (1.0f / 127.5f);
            yv = (f32)(((GameObject_s *)Player[i])
                           ->aux->bound_pad->analog_left_y -
                       127.5);
            yv = yv * (1.0f / 127.5f);
          }
          LEVELDATA_s *wx = ((WORLDINFO_s *)WORLD)->current_level;
          cam->f228 =
              (f32)((g_unk0095f630 << 16) / 360) * yv * wx->cam_look_rot_mul_x +
              cam->f228;
          cam->f22c =
              (f32)((g_unk0095f634 << 16) / 360) * xv * wx->cam_look_rot_mul_y +
              cam->f22c;
          n = n + 1.0;
        } else if (mode == 1) {
          nupad_s *raw = ((GameObject_s *)Player[i])->aux->bound_pad;
          xv = (f32)(raw->analog_right_x - 127.5);
          xv = xv * (1.0f / 127.5f);
          yv = (f32)(raw->analog_right_y - 127.5);
          yv = yv * (1.0f / 127.5f);
          LEVELDATA_s *wx = ((WORLDINFO_s *)WORLD)->current_level;
          cam->f228 =
              yv * (f32)((g_unk0095f630 << 16) / 360) * wx->cam_look_rot_mul_x +
              cam->f228;
          cam->f22c =
              (f32)((g_unk0095f634 << 16) / 360) * xv * wx->cam_look_rot_mul_y +
              cam->f22c;
          n = n + 1.0;
        }
      }
      if (n > 1.0f) {
        f32 inv = 1.0f / n;
        cam->f228 = cam->f228 * inv;
        cam->f22c = cam->f22c * inv;
      }
    }
  }
  {
    f32 c1 = cam->f228;
    f32 c2 = cam->f22c;

    if (NuFabs(cam->f228) < 182.0f && NuFabs(cam->f22c) < 182.0f &&
        g_unk00ab399c.f_0_2 >= 10.0f && g_unk00ab399c.f_4 >= 10.0f) {
      cam->f218 = cam->f218 + FRAMETIME;
      if (ParticlesPerSecond(0.333f, FRAMETIME) > 0) {
        f32 a = (g_unk0095f630 << 16) / 360;
        cam->f21c = qrand() * 1.5259021893143654e-5 * a * 2.0 - a;
        f32 b = (g_unk0095f634 << 16) / 360;
        cam->f220 = qrand() * 1.5259021893143654e-5 * b * 2.0 - b;
        if (cam->f218 < 10.0f) {
          f32 s = cam->f218 / 10.0;
          cam->f21c = cam->f21c * s;
          cam->f220 = cam->f220 * s;
        }
      }
      c1 = cam->f21c;
      c2 = cam->f220;
      f32 s3 = FRAMETIME * 3.0;
      cam->f224 = SeekLinearF(cam->f224, 0.075f, s3);
    } else {
      cam->f218 = 0.0f;
      cam->f21c = 0.0f;
      cam->f220 = 0.0f;
      f32 s3 = FRAMETIME * 1.5;
      cam->f224 = SeekLinearF(cam->f224, 1.0f, s3);
    }
    f32 s3 = cam->f224 * 3.0;
    cam->f230 = SeekLinearF(cam->f230, c1,
                            ((g_unk0095f630 << 16) / 360) * FRAMETIME * 2.0f);
    cam->f234 = SeekLinearF(cam->f234, c2,
                            ((g_unk0095f634 << 16) / 360) * FRAMETIME * 2.0f);
    cam->adjusted_pitch_offset =
        SeekValF(cam->adjusted_pitch_offset, cam->f230, s3);
    cam->adjusted_yaw_offset =
        SeekValF(cam->adjusted_yaw_offset, cam->f234, s3);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/camera.cpp
// FUNCTION: LEGOBATMAN 0x005a1db0
static void MakePlayPlane(KEEP_SCREEN_PLANE *plane, NUVEC *a, NUVEC *b,
                          NUVEC *c, NUVEC *d) {
  NUVEC first_edge;
  NUVEC second_edge;
  plane->point.x = (a->x + b->x + c->x + d->x) * 0.25f;
  plane->point.y = (a->y + b->y + c->y + d->y) * 0.25f;
  plane->point.z = (a->z + b->z + c->z + d->z) * 0.25f;
  NuVecSub(&first_edge, b, a);
  NuVecSub(&second_edge, c, a);
  NuVecCross(&plane->normal, &first_edge, &second_edge);
  NuVecNorm(&plane->normal, &plane->normal);
}

struct PlayCorner {
  NUVEC near_point;
  NUVEC far_point;
};
#include "../nu2api/numath/numtx.h"
#include "playcam.h"
extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;
NUVEC PlayPlaneCorners[4] = {{-0.85f, 0.85f, 1.0f},
                             {0.85f, 0.85f, 1.0f},
                             {-0.85f, -0.85f, 1.0f},
                             {0.85f, -0.85f, 1.0f}};
f32 PP_dist = 5.0f;
i32 PlayPlanesUseRenderMtx;

// FUNCTION: LEGOBATMAN 0x005a1e30
void MakePlayPlanes(PlayCam *camera) {
  NUVEC ray;
  PlayCorner corners[4];
  i32 i;
  for (i = 0; i < 4; i++) {
    ray.x = PlayPlaneCorners[i].x * PANEL3DMULX;
    ray.y = PlayPlaneCorners[i].y * PANEL3DMULY;
    ray.z = PlayPlaneCorners[i].z;
    NuVecMtxRotate(&ray, &ray,
                   PlayPlanesUseRenderMtx != 0 ? &camera->render_mtx
                                               : &camera->target_mtx);
    NuVecAdd(&corners[i].near_point, &ray, &camera->position);
    NuVecNorm(&ray, &ray);
    corners[i].far_point.x = corners[i].near_point.x + PP_dist * ray.x;
    corners[i].far_point.y = (PP_dist * ray.y) + corners[i].near_point.y;
    corners[i].far_point.z = corners[i].near_point.z + PP_dist * ray.z;
  }
  // Plane order is near, left, right, top, bottom, far.
  MakePlayPlane(&((KEEP_SCREEN_PLANE *)&PlayPlane)[1], &corners[0].near_point,
                &corners[0].far_point, &corners[2].far_point,
                &corners[2].near_point);
  MakePlayPlane(&((KEEP_SCREEN_PLANE *)&PlayPlane)[2], &corners[1].far_point,
                &corners[1].near_point, &corners[3].near_point,
                &corners[3].far_point);
  MakePlayPlane(&((KEEP_SCREEN_PLANE *)&PlayPlane)[3], &corners[0].near_point,
                &corners[1].near_point, &corners[1].far_point,
                &corners[0].far_point);
  MakePlayPlane(&((KEEP_SCREEN_PLANE *)&PlayPlane)[4], &corners[2].near_point,
                &corners[2].far_point, &corners[3].far_point,
                &corners[3].near_point);
  MakePlayPlane(&((KEEP_SCREEN_PLANE *)&PlayPlane)[0], &corners[0].near_point,
                &corners[2].near_point, &corners[3].near_point,
                &corners[1].near_point);
  MakePlayPlane(&((KEEP_SCREEN_PLANE *)&PlayPlane)[5], &corners[0].far_point,
                &corners[1].far_point, &corners[3].far_point,
                &corners[2].far_point);
}
