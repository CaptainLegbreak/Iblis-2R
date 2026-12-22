#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_14103E990 { int x, y, z, w; Value_14103E990() {}  };

// A stream of values; a uniform one (no stride) keeps a single value.
struct Stream_14103E990
{
    const Value_14103E990* pData;       // 0x00
    unsigned int nCount;                 // 0x08
    unsigned int nStride;                // 0x0C

    __forceinline const Value_14103E990* Begin() const { return pData; }
    __forceinline const Value_14103E990* End() const { return Begin() + nCount; }
};

static __forceinline __m128 Select(__m128 a, __m128 b, __m128i m)
{
    const __m128i x = _mm_castps_si128(a), y = _mm_castps_si128(b);
    return _mm_castsi128_ps(_mm_or_si128(_mm_and_si128(x, m), _mm_andnot_si128(m, y)));
}
static __forceinline __m128 Op(__m128 a, __m128 b) { return Select(a, b, _mm_cmpgt_epi32(_mm_castps_si128(b), _mm_castps_si128(a))); }
static __forceinline __m128 Blend(__m128 vMask, __m128 vTrue, __m128 vFalse)
{
    return _mm_or_ps(_mm_and_ps(vTrue, vMask), _mm_andnot_ps(vMask, vFalse));
}

// The running values over whole steps of twelve lanes, then the tail under a mask; the end is stepped back for the
// loop and restored after it.
static __forceinline void Reduce(__m128 (&v)[3], const float* p, const float* pEnd)
{
    if ((unsigned long long)(pEnd - p) >= 12)
    {
        pEnd -= 12;
        for (; p <= pEnd; p += 12)
        {
            v[0] = Op(v[0], _mm_load_ps(p));
            v[1] = Op(v[1], _mm_load_ps(p + 4));
            v[2] = Op(v[2], _mm_load_ps(p + 8));
        }
        pEnd += 12;
    }
    if (p != pEnd)
    {
        const __m128 vAll = g_00000001416D1CF0[0];
        const __m128 vTail = _mm_loadu_ps((const float*)g_00000001416D1CF0 + (((unsigned int)(unsigned long long)pEnd - (unsigned int)(unsigned long long)p) & 15));
        __m128 vMask = vTail;
        if (p + 8 < pEnd)
        { v[2] = Blend(vMask, Op(v[2], _mm_load_ps(p + 8)), v[2]); vMask = vAll; } 
        if (p + 4 < pEnd)
        { v[1] = Blend(vMask, Op(v[1], _mm_load_ps(p + 4)), v[1]); vMask = vAll; }
        v[0] = Blend(vMask, Op(v[0], _mm_load_ps(p)), v[0]);
    }
}

// 0x000000014103E990
Value_14103E990 sub_000000014103E990(const Stream_14103E990* pStream)
{
    if (!pStream->nStride)
        return *pStream->pData;
    __m128 v[3];
    for (int i = 0; i < 3; ++i)
        *(__m128i*)&v[i] = _mm_set1_epi32(0x7FFFFFFF);
    const float* pEnd = (const float*)pStream->End();
    const float* p = (const float*)pStream->Begin();
    Reduce(v, p, pEnd);
    __m128 r = Op(Op(v[0], v[1]), v[2]);
    return *(const Value_14103E990*)&r;
}
