#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_14103FC20 { int x, y, z, w; Value_14103FC20() {} Value_14103FC20(int x_, int y_, int z_, int w_) : x(x_), y(y_), z(z_), w(w_) {} };
struct Flags_14103FC20 { int x, y, z, w; };

// A stream of values; a uniform one (no stride) keeps a single value.
struct Stream_14103FC20
{
    const Flags_14103FC20* pData;       // 0x00
    unsigned int nCount;                 // 0x08
    unsigned int nStride;                // 0x0C

    __forceinline const Flags_14103FC20* Begin() const { return pData; }
    __forceinline const Flags_14103FC20* End() const { return Begin() + nCount; }
};

// Twelve lanes.
struct Block { __m128i r[3]; };

static __forceinline __m128i Op(__m128i a, __m128i b) { return _mm_add_epi32(a, b); }
// Adds one for each lane whose sign is set.
static __forceinline __m128i Count(__m128i n, __m128i v) { return _mm_sub_epi32(n, _mm_srai_epi32(v, 31)); }
static __forceinline __m128i Masked(__m128 vMask, const float* p) { return _mm_castps_si128(_mm_and_ps(vMask, _mm_load_ps(p))); }
// Takes a where the flag is set, b where it is clear.
static __forceinline Value_14103FC20 Select(const Flags_14103FC20& v, const Value_14103FC20& a, const Value_14103FC20& b)
{
    return Value_14103FC20(v.x ? a.x : b.x, v.y ? a.y : b.y, v.z ? a.z : b.z, v.w ? a.w : b.w);
}

static __forceinline int Ch(int f, int a, int b) { return f == 0 ? b : a; }
static __forceinline int ChM(int f, int a) { return f ? a : 0; }
struct Bools { bool x, y, z, w; };
static __forceinline Bools ToB(const Flags_14103FC20& v) { Bools b = { v.x != 0, v.y != 0, v.z != 0, v.w != 0 }; return b; }
static __forceinline Value_14103FC20 SelB(const Bools& v, int n) { return Value_14103FC20(v.x ? n : 0, v.y ? n : 0, v.z ? n : 0, v.w ? n : 0); }
static __forceinline Value_14103FC20 SelN(const Flags_14103FC20& v, int n) { return Value_14103FC20(v.x ? n : 0, v.y ? n : 0, v.z ? n : 0, v.w ? n : 0); }
static __forceinline Value_14103FC20 SelV(Flags_14103FC20 v, int n) { return Value_14103FC20(v.x ? n : 0, v.y ? n : 0, v.z ? n : 0, v.w ? n : 0); }
static __forceinline Value_14103FC20 SelM(const Flags_14103FC20& v, int n) { return Value_14103FC20(n & -(int)(v.x != 0), n & -(int)(v.y != 0), n & -(int)(v.z != 0), n & -(int)(v.w != 0)); }
static __forceinline Value_14103FC20 SelA(int x, int y, int z, int w, int n) { return Value_14103FC20(x ? n : 0, y ? n : 0, z ? n : 0, w ? n : 0); }
static __forceinline Value_14103FC20 SelE(const Flags_14103FC20& v, int n) { Value_14103FC20 r; r.x = v.x ? n : 0; r.y = v.y ? n : 0; r.z = v.z ? n : 0; r.w = v.w ? n : 0; return r; }
static __forceinline Value_14103FC20 SelL(const Flags_14103FC20& v, int n) { Value_14103FC20 r; for (int i = 0; i < 4; ++i) (&r.x)[i] = (&v.x)[i] ? n : 0; return r; }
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
                v.r[i] = Count(v.r[i], x.r[i]);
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
            v.r[2] = Count(v.r[2], Masked(vMask, p + 8));
            vMask = vAll;
        }
        if (p + 4 < pEnd)
        {
            v.r[1] = Count(v.r[1], Masked(vMask, p + 4));
            vMask = vAll;
        }
        v.r[0] = Count(v.r[0], Masked(vMask, p));
    }
}

static __forceinline int Mask(int x) { return x ? -1 : 0; }
static __forceinline Value_14103FC20 Uniform(const Flags_14103FC20& f_, unsigned int n)
{
    const int y = f_.y, z = f_.z, w = f_.w, x = f_.x;
    return Value_14103FC20(Mask(x) & n, Mask(y) & n, Mask(z) & n, Mask(w) & n);
}
// 0x000000014103FC20
Value_14103FC20 sub_000000014103FC20(const Stream_14103FC20* pStream)
{
    if (!pStream->nStride)
        return Uniform(*pStream->pData, pStream->nCount);
    Block v = { _mm_setzero_si128(), _mm_setzero_si128(), _mm_setzero_si128() };
    const unsigned long long nCount = pStream->nCount;
    const float* p = (const float*)pStream->Begin();
    const float* pEnd = (const float*)((const Flags_14103FC20*)p + nCount);
    Reduce(v, p, pEnd);
    __m128i r = Op(Op(v.r[0], v.r[1]), v.r[2]);
    return *(const Value_14103FC20*)&r;
}
