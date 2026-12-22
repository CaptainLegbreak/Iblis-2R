#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_14103FD40 { float x; Value_14103FD40() {} explicit Value_14103FD40(float x_) : x(x_) {} };

// A stream of values; a uniform one (no stride) keeps a single value.
struct Stream_14103FD40
{
    const Value_14103FD40* pData;       // 0x00
    unsigned int nCount;                 // 0x08
    unsigned int nStride;                // 0x0C

    __forceinline const Value_14103FD40* Begin() const { return pData; }
    __forceinline const Value_14103FD40* End() const { return Begin() + nCount; }
};

// Twelve lanes.
struct Block { __m128 r[3]; };

static __forceinline __m128 Op(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
static __forceinline Value_14103FD40 Scale(const Value_14103FD40& v, float f) { Value_14103FD40 r; r.x = v.x * f; return r; }
static __forceinline float Times(float a, float b) { return a * b; }

// The running values over whole steps of twelve lanes, then the tail under a mask; the end is stepped back for the
// loop and restored after it.
static __forceinline void Reduce(Block& v, const float* p, const float* pEnd)
{
    if ((unsigned long long)(pEnd - p) >= 12)
    {
        pEnd -= 12;
        for (; p <= pEnd; p += 12)
        {
            v.r[0] = Op(v.r[0], _mm_load_ps(p)); v.r[1] = Op(v.r[1], _mm_load_ps(p + 4)); v.r[2] = Op(v.r[2], _mm_load_ps(p + 8));
        }
        pEnd += 12;
    }
    if (p != pEnd)
    {
        const __m128 vAll = g_00000001416D1CF0[0];
        const __m128 vTail = _mm_loadu_ps((const float*)g_00000001416D1CF0 + (((unsigned int)(unsigned long long)pEnd - (unsigned int)(unsigned long long)p) & 15));
        __m128 vMask = vTail;
        if (p + 8 < pEnd)
        { __m128& a = v.r[2]; __m128 t = _mm_and_ps(vTail, _mm_load_ps(p + 8)); vMask = vAll; a = Op(a, t); }
        if (p + 4 < pEnd)
        { v.r[1] = Op(v.r[1], _mm_and_ps(vMask, _mm_load_ps(p + 4))); vMask = vAll; }
        v.r[0] = Op(v.r[0], _mm_and_ps(vMask, _mm_load_ps(p)));
    }
}

// 0x000000014103FD40
Value_14103FD40 sub_000000014103FD40(const Stream_14103FD40* pStream)
{
    if (!pStream->nStride)
        return Value_14103FD40(Times(pStream->pData->x, (float)pStream->nCount));
     Block v;
    for (int i = 0; i < 3; ++i)
        v.r[i] = _mm_setzero_ps();
    const float* pEnd = (const float*)pStream->End();
    const float* p = (const float*)pStream->Begin();
    Reduce(v, p, pEnd);
    __m128 r = Op(Op(v.r[0], v.r[1]), v.r[2]);
    r = Op(_mm_shuffle_ps(r, r, 0x4E), r);
    r = Op(_mm_shuffle_ps(r, r, 0xB1), r);
    return *(const Value_14103FD40*)&r;
}
