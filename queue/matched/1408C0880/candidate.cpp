#include <xmmintrin.h>

struct Vec3_1408C0880
{
    float v[3];
};

struct Box_1408C0880
{
    Vec3_1408C0880 vMin;                    // 0x00
    Vec3_1408C0880 vMax;                    // 0x0C
};

static __forceinline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline float Max(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

static __forceinline Vec3_1408C0880 Min(const Vec3_1408C0880& a, const Vec3_1408C0880& b)
{
    float aValues[3] = { Min(a.v[0], b.v[0]), Min(a.v[1], b.v[1]), Min(a.v[2], b.v[2]) };
    Vec3_1408C0880 tResult;
    for (int i = 0; i < 3; ++i)
        tResult.v[i] = aValues[i];
    return tResult;
}

static __forceinline Vec3_1408C0880 Max(const Vec3_1408C0880& a, const Vec3_1408C0880& b)
{
    float aValues[3] = { Max(a.v[0], b.v[0]), Max(a.v[1], b.v[1]), Max(a.v[2], b.v[2]) };
    Vec3_1408C0880 tResult;
    for (int i = 0; i < 3; ++i)
        tResult.v[i] = aValues[i];
    return tResult;
}

// Grows the box to contain the other one.
// 0x00000001408C0880
void sub_00000001408C0880(Box_1408C0880* pBox, const Box_1408C0880& tOther)
{
    pBox->vMin = Min(pBox->vMin, tOther.vMin);
    pBox->vMax = Max(pBox->vMax, tOther.vMax);
}
