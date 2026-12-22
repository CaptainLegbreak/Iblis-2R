#include <xmmintrin.h>

struct Vec3_140F06D70
{
    float v[3];
};

struct Box_140F06D70
{
    Vec3_140F06D70 vMin;                    // 0x00
    Vec3_140F06D70 vMax;                    // 0x0C
};

static __forceinline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline float Max(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

static __forceinline Vec3_140F06D70 Min(const Vec3_140F06D70& a, const Vec3_140F06D70& b)
{
    float aValues[3] = { Min(a.v[0], b.v[0]), Min(a.v[1], b.v[1]), Min(a.v[2], b.v[2]) };
    Vec3_140F06D70 tResult;
    for (int i = 0; i < 3; ++i)
        tResult.v[i] = aValues[i];
    return tResult;
}

static __forceinline Vec3_140F06D70 Max(const Vec3_140F06D70& a, const Vec3_140F06D70& b)
{
    float aValues[3] = { Max(a.v[0], b.v[0]), Max(a.v[1], b.v[1]), Max(a.v[2], b.v[2]) };
    Vec3_140F06D70 tResult;
    for (int i = 0; i < 3; ++i)
        tResult.v[i] = aValues[i];
    return tResult;
}

// Grows the box to contain the point.
// 0x0000000140F06D70
void sub_0000000140F06D70(Box_140F06D70* pBox, const Vec3_140F06D70& tPoint)
{
    pBox->vMin = Min(pBox->vMin, tPoint);
    pBox->vMax = Max(pBox->vMax, tPoint);
}
