#pragma once

#include "../nu2api/nucore/common.h"

struct SOCK_s;

struct SOCKSYS_s {
  SOCK_s *socks; // 0x00
  i32 count;     // 0x04
};
