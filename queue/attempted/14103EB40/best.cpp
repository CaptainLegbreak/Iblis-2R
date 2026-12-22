#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_14103EB40 { int x; Value_14103EB40() {} };

// A stream of values; a uniform one (no stride) keeps a single value.
struct Stream_14103EB40
{
    const Value_14103EB40* pData;       // 0x00
    unsigned int nCount;                 // 0x08
    unsigned int nStride;                // 0x0C

    __forceinline const Value_14103EB40* Begin() const { return pData; }
    __forceinline const Value_14103EB40* End() const { return Begin() + nCount; }
};

// Twelve lanes.
struct Block { __m128i r[3]; };

static __forceinline __m128i I(__m128 v) { return _mm_castps_si128(v); }
static __forceinline __m128 F(const __m128i& v) { return _mm_castsi128_ps(v); }
static __forceinline __m128i Load(const float* p) { return I(_mm_load_ps(p)); }
static __forceinline __m128i Select(__m128i m, __m128i a, __m128i b) { return _mm_or_si128(_mm_and_si128(a, m), _mm_andnot_si128(m, b)); }
static __forceinline __m128i Op(__m128i a, __m128i b) { return Select(_mm_cmpgt_epi32(a, b), a, b); }
static __forceinline __m128i Blend(const __m128& m, __m128i a, const __m128i& b) { return I(_mm_or_ps(_mm_andnot_ps(m, F(b)), _mm_and_ps(m, F(a)))); }
template <int N> static __forceinline __m128i Shuffle(__m128i a, __m128i b) { return I(_mm_shuffle_ps(F(a), F(b), N)); }
static __forceinline void Mix(__m128i& a, __m128 m, __m128i x) { a = Blend(m, Op(a, x), a); }
static __forceinline Block OpB(const Block& a, const Block& b) { Block o; for (int i = 0; i < 3; ++i) o.r[i] = Op(a.r[i], b.r[i]); return o; }

// The running values over whole steps of twelve lanes, then the tail under a mask; the end is stepped back for the
// loop and restored after it.
static __forceinline void Reduce(Block& v, const float* p, const float* pEnd)
{
    if ((unsigned long long)(pEnd - p) >= 12)
    {
        pEnd -= 12;
        for (; p <= pEnd; p += 12)
        {
            v.r[0] = Op(v.r[0], Load(p));
            v.r[1] = Op(v.r[1], Load(p + 4));
            v.r[2] = Op(v.r[2], Load(p + 8));
        }
        pEnd += 12;
    }
    if (p != pEnd)
    {
        const __m128 vAll = g_00000001416D1CF0[0];
        const __m128 vTail = _mm_loadu_ps((const float*)g_00000001416D1CF0 + (((unsigned int)(unsigned long long)pEnd - (unsigned int)(unsigned long long)p) & 15));
        __m128 vMask = vTail;
        if (p + 8 < pEnd)
        { const __m128i t = Op(v.r[2], Load(p + 8)); const __m128 m = vMask; vMask = vAll; v.r[2] = Blend(m, t, v.r[2]); }
        if (p + 4 < pEnd)
        { const __m128i o = v.r[1]; const __m128i t = Op(o, Load(p + 4)); v.r[1] = Blend(vMask, t, o); vMask = vAll; } 
        { v.r[0] = Blend(vMask, Op(v.r[0], Load(p)), v.r[0]); }
    }
}

// 0x000000014103EB40
Value_14103EB40 sub_000000014103EB40(const Stream_14103EB40* pStream)
{
    if (!pStream->nStride)
        return *pStream->pData;
    Block v;
    for (int i = 0; i < 3; ++i)
        v.r[i] = _mm_set1_epi32((int)0x80000000);
    const float* pEnd = (const float*)pStream->End();
    const float* p = (const float*)pStream->Begin();
    Reduce(v, p, pEnd);
    __m128i r = Op(Op(v.r[0], v.r[1]), v.r[2]);
    r = Op(Shuffle<0x4E>(r, r), r);
    r = Op(Shuffle<0xB1>(r, r), r);
    return *(const Value_14103EB40*)&r;
}
