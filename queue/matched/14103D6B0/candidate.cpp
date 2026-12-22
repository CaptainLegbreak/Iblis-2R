#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_14103D6B0 { int x, y, z; Value_14103D6B0() {} };

// A stream of values; a uniform one (no stride) keeps a single value.
struct Stream_14103D6B0
{
    const Value_14103D6B0* pData;       // 0x00
    unsigned int nCount;                 // 0x08
    unsigned int nStride;                // 0x0C

    __forceinline const Value_14103D6B0* Begin() const { return pData; }
    __forceinline const Value_14103D6B0* End() const { return Begin() + nCount; }
};

static __forceinline __m128 Op(__m128 a, __m128 b) { return _mm_and_ps(a, b); }
static __forceinline __m128 Not(__m128 vMask) { const __m128i vOnes = _mm_set1_epi32(-1); return _mm_xor_ps(_mm_castsi128_ps(vOnes), vMask); }

// The running values over whole steps of twelve lanes, then the tail under a mask; the end is stepped back for the loop
// and restored after it.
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
        {
            v[2] = Op(v[2], _mm_or_ps(Not(vMask), _mm_load_ps(p + 8)));
            vMask = vAll;
        }
        if (p + 4 < pEnd)
        {
            v[1] = Op(v[1], _mm_or_ps(Not(vMask), _mm_load_ps(p + 4)));
            vMask = vAll;
        }
        v[0] = Op(v[0], _mm_or_ps(Not(vMask), _mm_load_ps(p)));
    }
}

// 0x000000014103D6B0
Value_14103D6B0 sub_000000014103D6B0(const Stream_14103D6B0* pStream)
{
    if (!pStream->nStride)
        return *pStream->pData;
    __m128 v[3];
    for (int i = 0; i < 3; ++i)
        *(__m128i*)&v[i] = _mm_set1_epi32(-1);
    const float* pEnd = (const float*)pStream->End();
    const float* p = (const float*)pStream->Begin();
    Reduce(v, p, pEnd);
    const __m128 a0 = _mm_shuffle_ps(v[0], v[1], 0x4E); const __m128 a = _mm_shuffle_ps(a0, v[1], 0x99);
    const __m128 b = _mm_shuffle_ps(v[1], v[2], 0x4E);
 const __m128 k = v[2];   const __m128 c = _mm_shuffle_ps(k, k, 0x39);
    __m128 r = Op(Op(v[0], a), Op(b, c));
    return *(Value_14103D6B0*)&r;
}
