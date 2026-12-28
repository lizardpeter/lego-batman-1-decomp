#pragma once

#include "../nucore/common.h"

struct nulstnode_s;

struct nulst_s {
  nulstnode_s *free;                 // 0x0
  nulstnode_s *free_tail;            // 0x4
  nulstnode_s *head;                 // 0x8
  nulstnode_s *tail;                 // 0xc
  unsigned short element_count;      // 0x10
  unsigned short element_size;       // 0x12
  unsigned short element_size_total; // 0x14
  short used_count;                  // 0x16
  int safe_thread;                   // 0x18
  unsigned char pad1c[4];
};
