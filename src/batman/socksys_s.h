#pragma once

#include "../nu2api/nucore/common.h"

struct SOCK_s;

struct Unk41a080Socket;
struct JSock;
struct SOCKSYS_s {
  union {
    SOCK_s *socks;            // 0x0
    Unk41a080Socket *sockets; // 0x0
    JSock *socks_0;           // 0x0
  };
  i32 count; // 0x4
};
