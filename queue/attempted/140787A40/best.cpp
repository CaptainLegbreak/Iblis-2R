// iblis: fp:fast
#include <intrin.h>
#include <cfloat>

__forceinline __m128 Dot3(__m128 a, __m128 b)
{
    const __m128 m = _mm_mul_ps(a, b);
    return _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(m, m, 0x55), _mm_shuffle_ps(m, m, 0)), _mm_shuffle_ps(m, m, 0xAA));
}

struct Planes_140787A40
{
    float aPoint[4];                        // 0x00
    void* p10;
    const float (*pPlanes)[4];              // 0x18
    char pad20[0x14];
    int nPlanes;                            // 0x34
};

inline float Min(float a, float b) { return b < a ? b : a; }
// The distance of the plane nearest to the point.
// 0x0000000140787A40
float sub_0000000140787A40(const Planes_140787A40* pThis)
{
    float fNearest = FLT_MAX;
    __m128 vNearest = _mm_set_ss(FLT_MAX);
    for (unsigned int i = 0; i < pThis->nPlanes; ++i)
    {
        const __m128 vPlane = _mm_loadu_ps(pThis->pPlanes[i]);
        const __m128 vDistance = _mm_sub_ss(_mm_shuffle_ps(vPlane, vPlane, 0xFF), Dot3(_mm_loadu_ps(pThis->aPoint), vPlane));
        fNearest = Min(fNearest, _mm_cvtss_f32(vDistance));
    }
    return fNearest;
}
