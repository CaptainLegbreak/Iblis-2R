#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_141040300 { int x, y, z; Value_141040300() {} Value_141040300(int x_, int y_, int z_) : x(x_), y(y_), z(z_) {} };

// A stream of values; a uniform one (no stride) keeps a single value.
struct Stream_141040300
{
    const Value_141040300* pData;       // 0x00
    unsigned int nCount;                 // 0x08
    unsigned int nStride;                // 0x0C

    __forceinline const Value_141040300* Begin() const { return pData; }
    __forceinline const Value_141040300* End() const { return Begin() + nCount; }
};

// Twelve lanes.
struct Block { __m128i r[3]; };

static __forceinline __m128i Op(__m128i a, __m128i b) { return _mm_add_epi32(a, b); }
static __forceinline Value_141040300 Scale(const Value_141040300& v, int f) { Value_141040300 r; r.x = v.x * f; r.y = v.y * f; r.z = v.z * f; return r; }
static __forceinline __m128i Masked(__m128 vMask, const float* p) { return _mm_castps_si128(_mm_and_ps(vMask, _mm_load_ps(p))); }
template <int N> static __forceinline __m128i Shuffle(__m128i a, __m128i b)
{
    return _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(a), _mm_castsi128_ps(b), N));
}

static __forceinline __m128 P(const __m128i& v) { return _mm_castsi128_ps(v); }
static __forceinline __m128i I(const __m128& v) { return _mm_castps_si128(v); }
static __forceinline __m128i J1(const Block& v) { const __m128i c = I(_mm_shuffle_ps(P(v.r[2]), P(v.r[2]), 0x39)); const __m128i b = I(_mm_shuffle_ps(P(v.r[1]), P(v.r[2]), 0x4E)); const __m128i a = I(_mm_shuffle_ps(P(I(_mm_shuffle_ps(P(v.r[0]), P(v.r[1]), 0x4E))), P(v.r[1]), 0x99));  return Op(Op(v.r[0], a), Op(b, c)); }
static __forceinline __m128i J2(Block v) { const __m128i c = I(_mm_shuffle_ps(P(v.r[2]), P(v.r[2]), 0x39)); const __m128i b = I(_mm_shuffle_ps(P(v.r[1]), P(v.r[2]), 0x4E)); const __m128i a = I(_mm_shuffle_ps(P(I(_mm_shuffle_ps(P(v.r[0]), P(v.r[1]), 0x4E))), P(v.r[1]), 0x99));  return Op(Op(v.r[0], a), Op(b, c)); }
static __forceinline __m128i J3(__m128i x, __m128i y, __m128i z) { const __m128i c = I(_mm_shuffle_ps(P(z), P(z), 0x39)); const __m128i b = I(_mm_shuffle_ps(P(y), P(z), 0x4E)); const __m128i a = I(_mm_shuffle_ps(P(I(_mm_shuffle_ps(P(x), P(y), 0x4E))), P(y), 0x99));  return Op(Op(x, a), Op(b, c)); }
static __forceinline __m128i J4(const __m128i& x, const __m128i& y, const __m128i& z) { const __m128i c = I(_mm_shuffle_ps(P(z), P(z), 0x39)); const __m128i b = I(_mm_shuffle_ps(P(y), P(z), 0x4E)); const __m128i a = I(_mm_shuffle_ps(P(I(_mm_shuffle_ps(P(x), P(y), 0x4E))), P(y), 0x99));  return Op(Op(x, a), Op(b, c)); }
// The running values over whole steps of twelve lanes, then the tail under a mask; the end is stepped back for the
// loop and restored after it.
static __forceinline void Reduce(Block& v, const float* p, const float* pEnd)
{
    if ((unsigned long long)(pEnd - p) >= 12)
    {
        pEnd -= 12;
        for (; p <= pEnd; p += 12)
        {
            const Block x = *(const Block*)p;
            for (int i = 0; i < 3; ++i)
                v.r[i] = Op(v.r[i], x.r[i]);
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
            v.r[2] = Op(v.r[2], Masked(vMask, p + 8));
            vMask = vAll;
        }
        if (p + 4 < pEnd)
        {
            v.r[1] = Op(v.r[1], Masked(vMask, p + 4));
            vMask = vAll;
        }
        v.r[0] = Op(v.r[0], Masked(vMask, p));
    }
}

// 0x0000000141040300
Value_141040300 sub_0000000141040300(const Stream_141040300* pStream)
{
    if (!pStream->nStride)
    {
        const Value_141040300& v = *pStream->pData;
        const int f = pStream->nCount;
        return Scale(v, f);
    }
    Block v = { _mm_setzero_si128(), _mm_setzero_si128(), _mm_setzero_si128() };
    const float* pEnd = (const float*)pStream->End();
    const float* p = (const float*)pStream->Begin();
    Reduce(v, p, pEnd);
    const __m128i r = J1(v);
    return *(const Value_141040300*)&r;
}
