#include <xmmintrin.h>

float sub_00000001407E3050();   // 0x00000001407E3050
extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

// Four floats per element; a uniform array keeps a single one.
struct Values_000000014103DD10
{
    const __m128* pData;                    // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Result_000000014103DD10
{
    float a[4];
};

static __forceinline __m128 Blend(__m128 vMask, __m128 vTrue, __m128 vFalse)
{
    return _mm_or_ps(_mm_and_ps(vTrue, vMask), _mm_andnot_ps(vMask, vFalse));
}

// The minimum of every element, component by component: three running values, then the tail under a mask.
// 0x000000014103DD10
Result_000000014103DD10 sub_000000014103DD10(const Values_000000014103DD10* pValues)
{
    if (!pValues->nStride)
        return *(const Result_000000014103DD10*)pValues->pData;
    const float* p = (const float*)pValues->pData;
    const float* pEnd = (const float*)(pValues->pData + pValues->nCount);
    unsigned long long nLeft = pEnd - p;
    __m128 v0 = _mm_set1_ps(sub_00000001407E3050());
    __m128 v1 = _mm_set1_ps(sub_00000001407E3050());
    __m128 v2 = _mm_set1_ps(sub_00000001407E3050());
    if (nLeft >= 12)
    {
        const float* pLast = pEnd - 12;
        for (; p <= pLast; p += 12)
        {
            v0 = _mm_min_ps(v0, _mm_load_ps(p));
            v1 = _mm_min_ps(v1, _mm_load_ps(p + 4));
            v2 = _mm_min_ps(v2, _mm_load_ps(p + 8));
        }
    }
    if (p != pEnd)
    {
        __m128 vMask = _mm_loadu_ps((const float*)&g_00000001416D1CF0[(pEnd - p) & 3]);
        if (p + 8 < pEnd)
        {
            v2 = Blend(vMask, _mm_min_ps(v2, _mm_load_ps(p + 8)), v2);
            vMask = g_00000001416D1CF0[0];
        }
        if (p + 4 < pEnd)
        {
            v1 = Blend(vMask, _mm_min_ps(v1, _mm_load_ps(p + 4)), v1);
            vMask = g_00000001416D1CF0[0];
        }
        v0 = Blend(vMask, _mm_min_ps(v0, _mm_load_ps(p)), v0);
    }
    Result_000000014103DD10 tResult;
    _mm_storeu_ps(tResult.a, _mm_min_ps(_mm_min_ps(v0, v1), v2));
    return tResult;
}
