#pragma once
// What other files use of nu2api/gamelib/unk_0067e270.cpp.

#include "../nucore/common.h"

struct SOCKPOSITION_s;
struct SOCKROT_s;
struct SOCKSYS_s;
struct SOCK_s;
struct nuvec_s;

extern "C" void MoveSockPosition(SOCKSYS_s *system, SOCKPOSITION_s *source,
                                 f32 distance, SOCKPOSITION_s *result);
extern "C" void SetSockPostion(SOCKSYS_s *system, SOCKPOSITION_s *position,
                               u32 index, i32 segment, f32 fraction);
extern "C" f32 MidDistanceFromSockStart(SOCKSYS_s *system,
                                        SOCKPOSITION_s *position);
extern "C" SOCK_s *FindSock(SOCKSYS_s *sys, char *name);
extern "C" void SockSys_GenerateData(SOCKSYS_s *sock_sys, variptr_u *buf,
                                     variptr_u buf_end);
extern "C" i32
SockSysCamera(SOCKSYS_s *sock_sys, nuvec_s *fallback_camera_position,
              i32 socket_changed, nuvec_s *player_camera_positions,
              nuvec_s *player_positions, i32 player_count,
              SOCKPOSITION_s *camera_socket_position, nuvec_s *camera_position,
              nuvec_s *camera_target, f32 *overlap_blend, f32 *position_seek,
              f32 *angle_seek, f32 *camera_shake, f32 *separation_scale);
extern "C" void ComplexSockAngles(SOCKROT_s *angles);
extern "C" void ComplexSockPosition(SOCKSYS_s *sock_sys, nuvec_s *position,
                                    i32 prior_sock, i32 prior_segment,
                                    SOCKPOSITION_s *result);
