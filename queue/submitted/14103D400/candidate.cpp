#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_14103D400 { int x, y, z, w; Value_14103D400() {} };

// A stream of values; a uniform one keeps a single value.
struct Stream_14103D400
{
    const Value_14103D400* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// The running values over whole steps of twelve lanes, then the tail under a mask; the end is stepped back for the loop
// and restored after it.
static __forceinline void Reduce(__m128 (&v)[3], const float* p, const float* pEnd)
{
    for (int i = 0; i < 3; ++i)
        v[i] = _mm_setzero_ps();
    if ((unsigned long long)(pEnd - p) >= 12)
    {
        pEnd -= 12;
        for (; p <= pEnd; p += 12)
        {
            v[0] = _mm_or_ps(v[0], _mm_load_ps(p));
            v[1] = _mm_or_ps(v[1], _mm_load_ps(p + 4));
            v[2] = _mm_or_ps(v[2], _mm_load_ps(p + 8));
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
            __m128 t = _mm_and_ps(vTail, _mm_load_ps(p + 8));
            vMask = vAll;
            v[2] = _mm_or_ps(v[2], t);
        }
        if (p + 4 < pEnd)
        {
            v[1] = _mm_or_ps(v[1], _mm_and_ps(vMask, _mm_load_ps(p + 4)));
            vMask = vAll;
        }
        v[0] = _mm_or_ps(v[0], _mm_and_ps(vMask, _mm_load_ps(p)));
    }
}

// 0x000000014103D400
Value_14103D400 sub_000000014103D400(const Stream_14103D400* pStream)
{
    const Value_14103D400* p = pStream->pData;
    if (!pStream->nStride)
        return *p;
    __m128 v[3];
    Reduce(v, (const float*)p, (const float*)(p + pStream->nCount));
    __m128 r = _mm_or_ps(_mm_or_ps(v[0], v[1]), v[2]);
    return *(Value_14103D400*)&r;
}
