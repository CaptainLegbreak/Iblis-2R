#include <xmmintrin.h>

struct Vec3_140E82A40
{
    float v[3];
};

struct Box_140E82A40
{
    Vec3_140E82A40 vMin;                    // 0x00
    Vec3_140E82A40 vMax;                    // 0x0C
};

static __forceinline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline float Max(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

static __forceinline Vec3_140E82A40 Min(const Vec3_140E82A40& a, const Vec3_140E82A40& b)
{
    float aValues[3] = { Min(a.v[0], b.v[0]), Min(a.v[1], b.v[1]), Min(a.v[2], b.v[2]) };
    Vec3_140E82A40 tResult;
    for (int i = 0; i < 3; ++i)
        tResult.v[i] = aValues[i];
    return tResult;
}

static __forceinline Vec3_140E82A40 Max(const Vec3_140E82A40& a, const Vec3_140E82A40& b)
{
    float aValues[3] = { Max(a.v[0], b.v[0]), Max(a.v[1], b.v[1]), Max(a.v[2], b.v[2]) };
    Vec3_140E82A40 tResult;
    for (int i = 0; i < 3; ++i)
        tResult.v[i] = aValues[i];
    return tResult;
}

// Grows the box to contain the point.
// 0x0000000140E82A40
void sub_0000000140E82A40(Box_140E82A40* pBox, const Vec3_140E82A40& tPoint)
{
    pBox->vMin = Min(pBox->vMin, tPoint);
    pBox->vMax = Max(pBox->vMax, tPoint);
}
