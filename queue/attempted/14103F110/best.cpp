#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_14103F110 { int x, y, z, w; Value_14103F110() {} };

// A stream of values; a uniform one (no stride) keeps a single value.
struct Stream_14103F110
{
    const Value_14103F110* pData;       // 0x00
    unsigned int nCount;                 // 0x08
    unsigned int nStride;                // 0x0C

    __forceinline const Value_14103F110* Begin() const { return pData; }
    __forceinline const Value_14103F110* End() const { return Begin() + nCount; }
};

static __forceinline __m128i F2I(const __m128& v) { return _mm_castps_si128(v); }
static __forceinline __m128 I2F(const __m128i& v) { return _mm_castsi128_ps(v); }
typedef __m128i Acc; static __forceinline __m128i AI(const Acc& v) { return v; } static __forceinline __m128 AF(const Acc& v) { return I2F(v); } static __forceinline Acc FA(const __m128& v) { return F2I(v); } static __forceinline Acc IA(const __m128i& v) { return v; }
struct Block { __m128i r[3]; };
static __forceinline Acc Load(const float* p) { return FA(_mm_load_ps(p)); }
static __forceinline __m128i Select(__m128i m, __m128i a, __m128i b) { return _mm_or_si128(_mm_and_si128(a, m), _mm_andnot_si128(m, b)); }
static __forceinline Acc Op(const Acc& a0, const Acc& b0) { const __m128i a = AI(a0), b = AI(b0); return IA(Select(_mm_cmpgt_epi32(a, b), a, b)); } 
static __forceinline Acc Blend(__m128 m, const Acc& a, const Acc& b) { return FA(_mm_or_ps(_mm_and_ps(AF(a), m), _mm_andnot_ps(m, AF(b)))); }
template <int N> static __forceinline Acc Shuffle(Acc a, Acc b)
{
    return FA(_mm_shuffle_ps(AF(a), AF(b), N));
}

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
            const __m128 m = vMask; vMask = vAll; v.r[2] = Blend(m, Op(v.r[2], Load(p + 8)), v.r[2]);
        }
        if (p + 4 < pEnd)
        {
            v.r[1] = Blend(vMask, Op(v.r[1], Load(p + 4)), v.r[1]);
            vMask = vAll;
        }
        v.r[0] = Blend(vMask, Op(v.r[0], Load(p)), v.r[0]);
    }
}

// 0x000000014103F110
Value_14103F110 sub_000000014103F110(const Stream_14103F110* pStream)
{
    if (!pStream->nStride)
        return *pStream->pData;
    Block v = { _mm_set1_epi32((int)0x80000000), _mm_set1_epi32((int)0x80000000), _mm_set1_epi32((int)0x80000000) };
    const float* pEnd = (const float*)pStream->End();
    const float* p = (const float*)pStream->Begin();
    Reduce(v, p, pEnd);
    const Acc r = Op(Op(v.r[0], v.r[1]), v.r[2]);
    return *(const Value_14103F110*)&r;
}


