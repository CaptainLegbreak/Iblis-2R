#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_14103F890 { int x; Value_14103F890() {} explicit Value_14103F890(int x_) : x(x_) {} };
struct Flags_14103F890 { int x; };

// A stream of values; a uniform one (no stride) keeps a single value.
struct Stream_14103F890
{
    const Flags_14103F890* pData;       // 0x00
    unsigned int nCount;                 // 0x08
    unsigned int nStride;                // 0x0C

    __forceinline const Flags_14103F890* Begin() const { return pData; }
    __forceinline const Flags_14103F890* End() const { return Begin() + nCount; }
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
static __forceinline Value_14103F890 Select(const Flags_14103F890& v, const Value_14103F890& a, const Value_14103F890& b)
{
    return Value_14103F890(v.x ? a.x : b.x);
}

static __forceinline Value_14103F890 Sel(int x, int n) { Value_14103F890 r; r.x = x == 0 ? 0 : n; return r; }
static __forceinline Value_14103F890 SelR(const Flags_14103F890& v, int n) { return Sel(v.x, n); }
static __forceinline Value_14103F890 SelR2(const Flags_14103F890& v, int n) { Value_14103F890 r; r.x = v.x == 0 ? 0 : n; return r; }
static __forceinline Value_14103F890 SelB(const Flags_14103F890& b, const Value_14103F890& p, const Value_14103F890& q) { const int z = q.x; const int n = p.x; return Value_14103F890(b.x == 0 ? z : n); }
static __forceinline Value_14103F890 SelC(const Flags_14103F890& b, int p, int q) { return Value_14103F890(b.x == 0 ? q : p); }
static __forceinline Value_14103F890 SelD(const Flags_14103F890& b, Value_14103F890 p, Value_14103F890 q) { return Value_14103F890(b.x == 0 ? q.x : p.x); }
static __forceinline int SelE(int b, int p, int q) { return b ? p : q; }
static __forceinline int SelF(int b, int p, int q) { return b == 0 ? q : p; }
static __forceinline Value_14103F890 SelG(const Flags_14103F890& b, int n) { Value_14103F890 r(n); if (b.x == 0) r.x = 0; return r; }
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

// 0x000000014103F890
Value_14103F890 sub_000000014103F890(const Stream_14103F890* pStream)
{
    if (!pStream->nStride)
        return Value_14103F890(SelF(pStream->pData->x, pStream->nCount, 0));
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
    return *(const Value_14103F890*)&r;
}
