#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_14103F9A0 { int x, y; Value_14103F9A0() {} Value_14103F9A0(int x_, int y_) : x(x_), y(y_) {} };
struct Flags_14103F9A0 { int x, y; };

// A stream of values; a uniform one (no stride) keeps a single value.
struct Stream_14103F9A0
{
    const Flags_14103F9A0* pData;       // 0x00
    unsigned int nCount;                 // 0x08
    unsigned int nStride;                // 0x0C

    __forceinline const Flags_14103F9A0* Begin() const { return pData; }
    __forceinline const Flags_14103F9A0* End() const { return Begin() + nCount; }
};

static __forceinline __m128i Op(__m128i a, __m128i b) { return _mm_add_epi32(a, b); }
static __forceinline __m128 OpP(__m128 a, __m128 b) { return _mm_castsi128_ps(_mm_add_epi32(_mm_castps_si128(a), _mm_castps_si128(b))); }
// Adds one for each lane whose sign is set.
static __forceinline __m128i Count(__m128i n, __m128i v) { return _mm_sub_epi32(n, _mm_srai_epi32(v, 31)); }
static __forceinline __m128i Masked(__m128 vMask, const float* p) { return _mm_castps_si128(_mm_and_ps(vMask, _mm_load_ps(p))); }
template <int N> static __forceinline __m128i Shuffle(__m128i a, __m128i b)
{
    return _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(a), _mm_castsi128_ps(b), N));
}
// Takes a where the flag is set, b where it is clear.
static __forceinline Value_14103F9A0 Select(const Flags_14103F9A0& v, const Value_14103F9A0& a, const Value_14103F9A0& b)
{
    return Value_14103F9A0(v.x ? a.x : b.x, v.y ? a.y : b.y);
}

// The running values over whole steps of twelve lanes, then the tail under a mask; the end is stepped back for the
// loop and restored after it.
static __forceinline void Reduce(__m128i (&v)[3], const float* p, const float* pEnd)
{
    if ((unsigned long long)(pEnd - p) >= 12)
    {
        pEnd -= 12;
        for (; p <= pEnd; p += 12)
        {
            const __m128i a = _mm_castps_si128(_mm_load_ps(p));
            const __m128i b = _mm_castps_si128(_mm_load_ps(p + 4));
            const __m128i c = _mm_castps_si128(_mm_load_ps(p + 8));
            v[0] = Count(v[0], a);
            v[1] = Count(v[1], b);
            v[2] = Count(v[2], c);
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
            v[2] = Count(v[2], Masked(vMask, p + 8));
            vMask = vAll;
        }
        if (p + 4 < pEnd)
        {
            v[1] = Count(v[1], Masked(vMask, p + 4));
            vMask = vAll;
        }
        v[0] = Count(v[0], Masked(vMask, p));
    }
}

// 0x000000014103F9A0
Value_14103F9A0 sub_000000014103F9A0(const Stream_14103F9A0* pStream)
{
    if (!pStream->nStride)
        return Select(*pStream->pData, Value_14103F9A0(pStream->nCount, pStream->nCount), Value_14103F9A0(0, 0));
    __m128i v[3];
    for (int i = 0; i < 3; ++i)
        v[i] = _mm_setzero_si128();
    const float* pEnd = (const float*)pStream->End();
    const float* p = (const float*)pStream->Begin();
    Reduce(v, p, pEnd);
    __m128 q = _mm_castsi128_ps(Op(Op(v[0], v[1]), v[2]));
    q = OpP(q, _mm_shuffle_ps(q, q, 0x4E));
    const __m128i r = _mm_castps_si128(q);
    return *(const Value_14103F9A0*)&r;
}
