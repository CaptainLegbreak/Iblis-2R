#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_141040120 { int x; Value_141040120() {} explicit Value_141040120(int x_) : x(x_) {} };

// A stream of values; a uniform one (no stride) keeps a single value.
struct Stream_141040120
{
    const Value_141040120* pData;       // 0x00
    unsigned int nCount;                 // 0x08
    unsigned int nStride;                // 0x0C

    __forceinline const Value_141040120* Begin() const { return pData; }
    __forceinline const Value_141040120* End() const { return Begin() + nCount; }
};

static __forceinline __m128i Op(__m128i a, __m128i b) { return _mm_add_epi32(a, b); }
static __forceinline Value_141040120 Scale(const Value_141040120& v, int f) { Value_141040120 r; r.x = v.x * f; return r; }
static __forceinline __m128 OpP(__m128 a, __m128 b) { return _mm_castsi128_ps(_mm_add_epi32(_mm_castps_si128(a), _mm_castps_si128(b))); }
static __forceinline __m128i Masked(__m128 vMask, const float* p) { return _mm_castps_si128(_mm_and_ps(vMask, _mm_load_ps(p))); }
static __forceinline int Times(int a, int b) { return a * b; }

// The running values over whole steps of twelve lanes, then the tail under a mask; the end is stepped back for the
// loop and restored after it.
static __forceinline void Reduce(__m128i (&v)[3], const float* p, const float* pEnd)
{
    if ((unsigned long long)(pEnd - p) >= 12)
    {
        pEnd -= 12;
        for (; p <= pEnd; p += 12)
        {
            v[0] = Op(v[0], _mm_castps_si128(_mm_load_ps(p)));
            v[1] = Op(v[1], _mm_castps_si128(_mm_load_ps(p + 4)));
            v[2] = Op(v[2], _mm_castps_si128(_mm_load_ps(p + 8)));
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
            v[2] = Op(v[2], Masked(vMask, p + 8));
            vMask = vAll;
        }
        if (p + 4 < pEnd)
        {
            v[1] = Op(v[1], Masked(vMask, p + 4));
            vMask = vAll;
        }
        v[0] = Op(v[0], Masked(vMask, p));
    }
}

// 0x0000000141040120
Value_141040120 sub_0000000141040120(const Stream_141040120* pStream)
{
    if (!pStream->nStride)
    {
        const Value_141040120& v = *pStream->pData;
        const int f = pStream->nCount;
        return Scale(v, f);
    }
    __m128i v[3];
    for (int i = 0; i < 3; ++i)
        v[i] = _mm_setzero_si128();
    const float* pEnd = (const float*)pStream->End();
    const float* p = (const float*)pStream->Begin();
    Reduce(v, p, pEnd);
    __m128 q = _mm_castsi128_ps(Op(Op(v[0], v[1]), v[2]));
    q = OpP(q, _mm_shuffle_ps(q, q, 0x4E));
    q = OpP(q, _mm_shuffle_ps(q, q, 0xB1));
    const __m128i r = _mm_castps_si128(q);
    return *(const Value_141040120*)&r;
}
