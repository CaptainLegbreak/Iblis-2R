#include <xmmintrin.h>
#include <math.h>

struct Vec4_14071C830 { float x, y, z, w; };

struct Points_14071C830
{
    unsigned char pad0[0x10];
    Vec4_14071C830* pPoints;         // 0x10
    unsigned char pad18[0x18];
    int nCount;                      // 0x30
};

// 0x000000014071C830
float sub_000000014071C830(const Points_14071C830* pSet)
{
    __m128 vMax = _mm_setzero_ps();
    for (long long i = 0; i < pSet->nCount; ++i)
    {
        __m128 v = _mm_loadu_ps(&pSet->pPoints[i].x);
        v = _mm_mul_ps(v, v);
        __m128 vLen = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0x00)), _mm_shuffle_ps(v, v, 0xAA));
        vMax = _mm_max_ss(vMax, vLen);
    }
    return sqrtf(_mm_cvtss_f32(vMax));
}
