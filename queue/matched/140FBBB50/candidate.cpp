#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001415E9BA0[4];   // 0x00000001415E9BA0

struct Value_140FBBB50 { float x, y; Value_140FBBB50() {} Value_140FBBB50(float x_, float y_) : x(x_), y(y_) {} };

// A stream of values; a uniform one (no stride) keeps a single value.
struct Stream_140FBBB50
{
    const Value_140FBBB50* pData;       // 0x00
    unsigned int nCount;                 // 0x08
    unsigned int nStride;                // 0x0C

    __forceinline const Value_140FBBB50* Begin() const { return pData; }
    __forceinline const Value_140FBBB50* End() const { return Begin() + nCount; }
};

static __forceinline __m128 Op(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
static __forceinline Value_140FBBB50 Scale(const Value_140FBBB50& v, float f) { Value_140FBBB50 r; r.x = v.x * f; r.y = v.y * f; return r; }

// The running values over whole steps of twelve lanes, then the tail under a mask; the end is stepped back for the
// loop and restored after it.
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
        const __m128 vAll = g_00000001415E9BA0[0];
        const __m128 vTail = _mm_loadu_ps((const float*)g_00000001415E9BA0 + (((unsigned int)(unsigned long long)pEnd - (unsigned int)(unsigned long long)p) & 15));
        __m128 vMask = vTail;
        if (p + 8 < pEnd)
        { __m128 t = _mm_and_ps(vTail, _mm_load_ps(p + 8)); vMask = vAll; v[2] = Op(v[2], t); } 
        if (p + 4 < pEnd)
        { v[1] = Op(v[1], _mm_and_ps(vMask, _mm_load_ps(p + 4))); vMask = vAll; }
        v[0] = Op(v[0], _mm_and_ps(vMask, _mm_load_ps(p)));
    }
}

// 0x0000000140FBBB50
Value_140FBBB50 sub_0000000140FBBB50(const Stream_140FBBB50* pStream)
{
    if (!pStream->nStride)
    {
        const Value_140FBBB50& v = *pStream->pData;
        const float f = (float)pStream->nCount;
        return Scale(v, f);
    }
    __m128 v[3];
    for (int i = 0; i < 3; ++i)
        v[i] = _mm_setzero_ps();
    const float* pEnd = (const float*)pStream->End();
    const float* p = (const float*)pStream->Begin();
    Reduce(v, p, pEnd);
    __m128 r = Op(Op(v[0], v[1]), v[2]);
    r = Op(_mm_shuffle_ps(r, r, 0x4E), r);
    return *(const Value_140FBBB50*)&r;
}
