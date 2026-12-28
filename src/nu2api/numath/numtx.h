#pragma once
// Layout from ref/saga/src/nu2api/numath/numtx.h.

#include "nuvec.h"

#include "nuvec4_unk_api.h"

typedef struct numtx_s {
  union {
    struct {
      f32 m00; // 0x0
      f32 m01; // 0x4
      f32 m02; // 0x8
      f32 m03; // 0xc
      f32 m10; // 0x10
      f32 m11; // 0x14
      f32 m12; // 0x18
      f32 m13; // 0x1c
      f32 m20; // 0x20
      f32 m21; // 0x24
      f32 m22; // 0x28
      f32 m23; // 0x2c
      f32 m30; // 0x30
      f32 m31; // 0x34
      f32 m32; // 0x38
      f32 m33; // 0x3c
    };
    f32 m[4][4]; // 0x0
    struct {
      f32 f_0[12]; // 0x0
      f32 pos[3];  // 0x30
    };
    f32 m_0[16]; // 0x0
    u32 v[16];   // 0x0
  };
} NUMTX;

// GLOBAL: LEGOBATMAN 0x009696f0
extern NUMTX numtx_identity;

// 0x692930: forwards its three stack args to the D3DXMatrixMultiply import
// thunk (0x76a176) and returns its result: dst = a * b.
