// gameapi/ai/aisys/AIBugPit.h: grids used by the "bug pit" AI (strings
// "BugPitSplatterGrid" / "BugPitDensityGrid" at 0x006be180). The two grid
// classes are byte-identical except for cell size (48 vs 32); almost
// certainly one template instantiated twice, written out as two classes
// until the harness can address instantiations.

#pragma once
#include "../../gameapi_types.h"

struct __declspec(align(16)) AIVec {
  union {
    struct {
      float x; // 0x0
      float y; // 0x4
      float z; // 0x8
    };
    nuvec_s v; // 0x0
  };
  float w; // 0xc

  AIVec() {}
  AIVec(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
};

// Allocator object at 0x00ad4388; only Free is known.

// GLOBAL: LEGOBATMAN 0x00ad4388
extern GMemPool *g_memPool;

struct AIBugPitCell48 {
  AIVec position;
  float threshold;
  AIBugPitCell48 *target;
  AIBugPitCell48 *n[4];
  int dist;
  unsigned char pad2c[4];
};

struct AIBugPitCell32 {
  float x, y, z, w;
  int cur;
  int next;
  int flag;
  unsigned char pad1c[4];
};

struct AIBugPitGridBase {
  float originX;
  float originY;
  float originZ;
  float pad_c;
  float cellSize;
  float invCellSize;
  int cellCount;
  int width;
  int height;

  void CellOf(int index, int *ix, int *iz);
};

struct AIBugPitGrid48 : AIBugPitGridBase {
  AIBugPitCell48 *cells;
  unsigned char clamp;

  void WorldToCell(const AIVec *pos, int *ix, int *iz);
  int IndexOf(int ix, int iz);
  int IndexOfPos(const AIVec *pos);
  AIVec CellCenter(int ix, int iz);
  int IndexAt(f32 x, f32 z);
  AIBugPitCell48 *At(int index);
  AIVec CellCenterOf(const AIBugPitCell48 *cell);
};

struct AIBugPitGrid32 : AIBugPitGridBase {
  AIBugPitCell32 *cells;
  unsigned char clamp;

  void WorldToCell(const AIVec *pos, int *ix, int *iz);
  int IndexOf(int ix, int iz);
  int IndexOfPos(const AIVec *pos);
  AIVec CellCenter(int ix, int iz);
  AIVec CellCenterOf(const AIBugPitCell32 *cell);
};

// Owned buffer: pointer, byte size, owned flag. Two identical copies exist.
struct AIBugPitBufferA {
  void *data;
  int size;
  unsigned char owned;
  void Free();
  void Release();
};

struct AIBugPitBufferB {
  void *data;
  int size;
  unsigned char owned;
  void Free();
  void Release();
};

// Objects holding such a buffer at +0x2c. Two identical copies exist.
struct AIBugPitOwnerA {
  unsigned char pad[0x2c];
  void *data;
  int size;
  unsigned char owned;
  void Release();
};

struct AIBugPitOwnerB {
  unsigned char pad[0x2c];
  void *data;
  int size;
  unsigned char owned;
  void Release();
};

struct __declspec(align(16)) BugPitFrP {
  f32 x, y, z, w;
  void Set(f32 ix, f32 iy, f32 iz) {
    x = ix;
    y = iy;
    z = iz;
    w = 1.0f;
  }
  BugPitFrP &operator=(const BugPitFrP &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
    return *this;
  }
};

// View frustum: five planes, then the near and far corner points.
struct BugPitFrustum {
  f32 planes[5][4];
  BugPitFrP near_pts[4];
  BugPitFrP far_pts[4];
};

struct BugPitData;
struct BugPitList {
  BugPitData *head;
  BugPitData *tail;
  i32 count;

  void AddLight(AIVec &pos, f32 radius, f32 time);
};

// Current pit at +0, list at +4, node pool at +0x1c.
struct bugThing {
  BugPitData *current;
  BugPitList pits;
  u8 pad10[0x4b0 - 0x10];
  BugPitFrustum frustum; // 0x4b0

  void BugPitAddLight(AIVec &pos, f32 radius, f32 time);
  void BugPitSpecialProcessFunc(struct biospline_s *spline, void *data,
                                float limit, float elapsed);
  void BugPitSpecialRenderFunc(struct biospline_s *spline, void *data, float a2,
                               float a3, float a4);
  void BugPitSpecialParseFunc(struct biospline_s *spline, void *unused,
                              i32 argc, char **argv, void *&out, void *mtx,
                              struct nugscn_s **scenes, i32 a8);
  void BugPitSpecialParseFunc(struct biospline_s *spline, void *unused,
                              i32 argc, char **argv, void *&out, void *mtx,
                              struct nugscn_s *scene);
  void DestroyNode(struct BugPitRawBlock *&blk, BugPitData *&node);
};
