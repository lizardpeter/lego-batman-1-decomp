// batman/job_occlusion.cpp (anchors 0x0073bbc0 and 0x0073c770).
// This TU is unoptimized in the original (frame pointers, spilled locals).

#include "job_occlusion_api.h"

#include "../nu2api/nucore/numem_unk_api.h"
#include "../nu2api/numath/nuvec_unk_api.h"
#include "../nu2api/nustreamprocess/nustreamprocess.h"
#pragma optimize("", off)
#pragma inline_depth(0)
#include "../nu2api/nucore/nuvuvec_consts.h"

// The headers', this file's copies.
// FUNCTION: LEGOBATMAN 0x0073bd30
static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x0073bda0
void JobOccVec4Mul(float *d, const float *a, const float *b) {
  d[0] = a[0] * b[0];
  d[1] = a[1] * b[1];
  d[2] = a[2] * b[2];
  d[3] = a[3] * b[3];
}

// FUNCTION: LEGOBATMAN 0x0073bdf0
void JobOccVec4Copy(float *d, const float *s) {
  d[0] = s[0];
  d[1] = s[1];
  d[2] = s[2];
  d[3] = s[3];
}

// FUNCTION: LEGOBATMAN 0x0073be30
void JobOccVec3Add(float *d, const float *a, const float *b) {
  d[0] = a[0] + b[0];
  d[1] = a[1] + b[1];
  d[2] = a[2] + b[2];
}

// FUNCTION: LEGOBATMAN 0x0073be70
void JobOccVec3Transform(float *d, const float *v, const float *m) {
  d[0] = v[0] * m[0] + v[1] * m[4] + v[2] * m[8] + m[12];
  d[1] = v[0] * m[1] + v[1] * m[5] + v[2] * m[9] + m[13];
  d[2] = v[0] * m[2] + v[1] * m[6] + v[2] * m[10] + m[14];
  d[3] = v[0] * m[3] + v[1] * m[7] + v[2] * m[11] + m[15];
}

// FUNCTION: LEGOBATMAN 0x0073bf40
void JobOccVec3Scale(float *d, const float *a, float s) {
  d[0] = a[0] * s;
  d[1] = a[1] * s;
  d[2] = a[2] * s;
}

// FUNCTION: LEGOBATMAN 0x0073bf70
void JobOccVec3Sub(float *d, const float *a, const float *b) {
  d[0] = a[0] - b[0];
  d[1] = a[1] - b[1];
  d[2] = a[2] - b[2];
}

// FUNCTION: LEGOBATMAN 0x0073c110
bool JobOccGetBit(unsigned int index, const unsigned char *bits) {
  unsigned int byteIndex = index >> 3;
  unsigned int bitIndex = index - (byteIndex << 3);
  bool result = (bits[byteIndex] >> bitIndex) & 1;
  return result;
}

// FUNCTION: LEGOBATMAN 0x0073c1d0
int JobOccGet2Bits(const unsigned char *bits, unsigned int index) {
  return (bits[index >> 2] >> ((index & 3) << 1)) & 3;
}

// FUNCTION: LEGOBATMAN 0x0073bd60
void JobOccUnk0073bd60(float *a, float *b, float *c) {
  NuVecMin((nuvec_s *)a, (nuvec_s *)b, (nuvec_s *)c);
}

// FUNCTION: LEGOBATMAN 0x0073bd80
void JobOccUnk0073bd80(float *a, float *b, float *c) {
  NuVecMax((nuvec_s *)a, (nuvec_s *)b, (nuvec_s *)c);
}

// Transform a 3-vector by a 4x4 matrix (16 floats, m[col*4+row]) into a
// 4-vector. FUNCTION: LEGOBATMAN 0x0073be70
void JobOccVec3TransformMtx(float *d, const float *v, const float *m) {
  d[0] = v[0] * m[0] + v[1] * m[4] + v[2] * m[8] + m[12];
  d[1] = v[0] * m[1] + v[1] * m[5] + v[2] * m[9] + m[13];
  d[2] = v[0] * m[2] + v[1] * m[6] + v[2] * m[10] + m[14];
  d[3] = v[0] * m[3] + v[1] * m[7] + v[2] * m[11] + m[15];
}

// `mask` must be block-scoped: /Od places inner-block locals below the
// function-scope ones.
// FUNCTION: LEGOBATMAN 0x0073c150
void JobOccSet2Bits(unsigned char *bits, unsigned int index,
                    unsigned char value) {
  unsigned int byteIndex = index >> 2;
  unsigned int shift = (index & 3) << 1;
  {
    unsigned char mask = 3 << shift;
    bits[byteIndex] |= mask;
    bits[byteIndex] ^= mask;
  }
  bits[byteIndex] |= value << shift;
}

// True when the box [min, max] (xy in clip space, z >= 0) is not fully inside.
// FUNCTION: LEGOBATMAN 0x0073c510
bool JobOccBoxOutsideClip(const float *max, const float *min) {
  bool result;
  if (!(min[0] < -1.0) && !(min[1] < -1.0) && !(min[2] < 0.0) &&
      !(max[0] > 1.0) && !(max[1] > 1.0))
    result = false;
  else
    result = true;
  return result;
}

// FUNCTION: LEGOBATMAN 0x0073c590
bool JobOccUnk0073c590(const float *a, const float *b, const float *c,
                       const float *d) {
  bool result;
  if (a[2] > d[2] && a[0] > c[0] && a[1] > c[0] && b[0] < d[0] && b[1] < d[1])
    result = true;
  else
    result = false;
  return result;
}

// FUNCTION: LEGOBATMAN 0x0073c4b0
VuVec VuVec::operator*(const VuVec &other) const {
  VuVec result;
  JobOccVec4Mul(&result.x, &x, &other.x);
  return result;
}

// FUNCTION: LEGOBATMAN 0x0073c610
void JobOccProject(VuVec *vec, const float *m) {
  VuVec t;
  JobOccVec3TransformMtx(&t.x, &vec->x, m);
  *vec = t;
  *vec *= 1.0f / vec->w;
}

// GLOBAL: LEGOBATMAN 0x02a11970
int g_jobOccCubeInitialised;
// GLOBAL: LEGOBATMAN 0x02a11a10
VuVec g_jobOccCube[8];

// FUNCTION: LEGOBATMAN 0x0073bfb0
void JobOccInitCube() {
  if (g_jobOccCubeInitialised == 0) {
    g_jobOccCube[0].Set(1.0f, 1.0f, 1.0f, 1.0f);
    g_jobOccCube[1].Set(1.0f, 1.0f, -1.0f, 1.0f);
    g_jobOccCube[2].Set(-1.0f, 1.0f, -1.0f, 1.0f);
    g_jobOccCube[3].Set(-1.0f, 1.0f, 1.0f, 1.0f);
    g_jobOccCube[4].Set(-1.0f, -1.0f, 1.0f, 1.0f);
    g_jobOccCube[5].Set(-1.0f, -1.0f, -1.0f, 1.0f);
    g_jobOccCube[6].Set(1.0f, -1.0f, -1.0f, 1.0f);
    g_jobOccCube[7].Set(1.0f, -1.0f, 1.0f, 1.0f);
    g_jobOccCubeInitialised = 1;
  }
}

// Counts edges of a 4-vertex polygon crossed by the horizontal ray from p;
// 0 as soon as two are hit.
// FUNCTION: LEGOBATMAN 0x0073c680
unsigned char JobOccPointInQuad(const float *p, VuVec *quad) {
  unsigned int count = 0;
  unsigned int i;
  for (i = 0; i < 4; i++) {
    VuVec *a = &quad[i];
    VuVec *b = &quad[(i + 1) % 4];
    VuVec d = *b - *a;
    float t = (p[1] - a->y) / d.y;
    float x = t * d.x + a->x;
    if (t > 0.0 && t < 1.0 && x > p[0])
      count++;
    if (count == 2)
      return 0;
  }
  return (unsigned char)count;
}

struct JobOccSrc {
  const VuVec *verts; // 0x0, 4 clip-space points per item
  int unk4;
  unsigned int *countPtr; // 0x8
};

// Projects each item's 4 points, builds a min/max pair per item and drops
// the items whose box is outside clip space; returns the number kept.
// FUNCTION: LEGOBATMAN 0x0073c770
int JobOccUnk0073c770(VuVec **out, JobOccSrc *src, const float *m) {
  // The local names and their declaration order give the /Od stack slots.
  VuVec *numP; // corner being projected
  unsigned int j;
  int outs; // first output of this item
  VuVec *max;
  VuVec *loPtr;
  unsigned int box;
  const VuVec *source;
  unsigned int item; // number of items
  int culled;
  item = *src->countPtr;
  source = src->verts;
  culled = 0;
  *out = (VuVec *)NuMemAllocFn(item * 6 * 16, ".\\job_occlusion.cpp", 0xcf);
  for (box = 0; box < item; box++) {
    outs = (box - culled) * 6;
    loPtr = &(*out)[outs + 4];
    max = &(*out)[outs + 5];
    loPtr->Set(2.0f, 2.0f, 2.0f, 1.0f);
    max->Set(-2.0f, -2.0f, -2.0f, 1.0f);
    for (j = 0; j < 4; j++) {
      (*out)[outs + j] = source[j + box * 4];
      numP = &(*out)[outs + j];
      JobOccProject(numP, m);
      loPtr->Min(*numP);
      max->Max(*numP);
    }
    if (JobOccBoxOutsideClip(&loPtr->x, &max->x)) {
      culled++;
    }
  }
  return item - culled;
}

// Tests the 8 corners of a box (item origin + cube corners * item extent)
// projected with m against the clip box and the per-entry rectangles in buf
// (0x60 each).
// FUNCTION: LEGOBATMAN 0x0073c1f0
unsigned char JobOccUnk0073c1f0(const VuVec *item, const float *m, void *buf,
                                unsigned int count) {
  const VuVec *a = item;
  const VuVec *b = item + 1;
  VuVec vecs[8];
  VuVec lo(2.0f, 2.0f, 2.0f, 1.0f);
  VuVec hi(-2.0f, -2.0f, -2.0f, 1.0f);
  for (unsigned int i = 0; i < 8; i++) {
    vecs[i] = g_jobOccCube[i] * *b;
    vecs[i] += *a;
    vecs[i].w = 1.0f;
    JobOccProject(&vecs[i], m);
    lo.Min(vecs[i]);
    hi.Max(vecs[i]);
  }
  if (JobOccBoxOutsideClip(&lo.x, &hi.x)) {
    return 1;
  }
  for (unsigned int j = 0; j < count; j++) {
    VuVec *box = (VuVec *)buf + j * 6;
    const float *r0 = &box[4].x;
    const float *r1 = &box[5].x;
    if (!JobOccUnk0073c590(&lo.x, &hi.x, r0, r1)) {
      continue;
    }
    int all = 1;
    for (unsigned int k = 0; k < 8; k++) {
      if (!JobOccPointInQuad(&vecs[k].x, box)) {
        all = 0;
        break;
      }
    }
    if (all == 0) {
      continue;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0073bbc0
// The local names and their declaration order are chosen for their stack
// slots: /Od orders the slots by name hash, then by declaration.
void job_occlusion(_NuStreamProcessArgument **job, u32) {
  unsigned int j;
  unsigned int numEntries;
  VuVec *pBox;
  int pos; // box bit index
  _NuStreamProcessArgument *source;
  unsigned int bit; // enabled-box word
  void *buffer;
  void *keptData; // occluders kept
  _NuStreamProcessArgument *theHeader;
  _NuStreamProcessArgument *boxInfo;
  int countBuf;       // the list's matrix
  unsigned int limit; // number to test
  _NuStreamProcessArgument *flagBits;
  unsigned int occlusion; // 2 result bits per box
  unsigned int n;         // boxes tested
  JobOccInitCube();
  theHeader = job[0];
  flagBits = job[1];
  boxInfo = job[2];
  source = job[3];
  occlusion = theHeader->data;
  bit = flagBits->data;
  countBuf = boxInfo->local_offset;
  limit = *(unsigned int *)theHeader->local_offset;
  buffer = 0;
  keptData = (void *)JobOccUnk0073c770((VuVec **)&buffer, (JobOccSrc *)source,
                                       (const float *)countBuf);
  n = 0;
  pos = 0;
  numEntries = boxInfo->size >> 5;
  pBox = (VuVec *)boxInfo->data;
  for (j = 0; j < numEntries && n < limit; j++) {
    while (!JobOccGetBit(pos, (const unsigned char *)bit))
      pos++;
    int state =
        (signed char)JobOccGet2Bits((const unsigned char *)occlusion, pos);
    if (state == 1) {
      if (JobOccUnk0073c1f0(&pBox[j * 2], (const float *)countBuf,
                            (void *)buffer, (unsigned int)keptData))
        JobOccSet2Bits((unsigned char *)occlusion, pos, 0);
    }
    n++;
    pos++;
  }
  NuMemFreeFn(buffer, ".\\job_occlusion.cpp", 0x124);
}

// Empty functions at the end of the TU's address neighbourhood.
#pragma inline_depth()
#pragma optimize("", on)
// FUNCTION: LEGOBATMAN 0x0073c8fa
void Unk_0073c8fa() {}

// Empty, and variadic as its callers show; one of them uses the result.
#pragma warning(push)
#pragma warning(disable : 4716) // must return a value
// FUNCTION: LEGOBATMAN 0x007958e0
i32 Unk_007958e0(...) {}
#pragma warning(pop)

// FUNCTION: LEGOBATMAN 0x007958f0
void Unk_007958f0() {}
