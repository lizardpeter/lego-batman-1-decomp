#pragma once

// One of the four floats of an __m128.
#ifdef _MSC_VER
#define M128_F32(v, i) ((v).m128_f32[i])
#else
#define M128_F32(v, i) ((v)[i])
#endif
