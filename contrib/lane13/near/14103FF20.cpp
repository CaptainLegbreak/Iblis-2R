#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_14103FF20 { float x, y, z; Value_14103FF20() {} Value_14103FF20(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {} };

// A stream of values; a uniform one (no stride) keeps a single value.
struct Stream_14103FF20
{
    const Value_14103FF20* pData;       // 0x00
    unsigned int nCount;                 // 0x08
    unsigned int nStride;                // 0x0C

    __forceinline const Value_14103FF20* Begin() const { return pData; }
    __forceinline const Value_14103FF20* End() const { return Begin() + nCount; }
};

// Twelve lanes.
struct Block { __m128 r[3]; };

static __forceinline __m128 Op(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
static __forceinline Value_14103FF20 Scale(const Value_14103FF20& v, float f) { Value_14103FF20 r; r.x = v.x * f; r.y = v.y * f; r.z = v.z * f; return r; }

static __forceinline Value_14103FF20 Scale2(const Value_14103FF20* p, unsigned int n) { const Value_14103FF20& v = *p; const float f = (float)n; return Scale(v, f); }
static __forceinline Value_14103FF20 ScaleS(const Stream_14103FF20& s) { const Value_14103FF20& v = *s.pData; const float f = (float)s.nCount; return Scale(v, f); }
static __forceinline Block Zeros() { Block v; for (int i = 0; i < 3; ++i) v.r[i] = _mm_setzero_ps(); return v; }
static __forceinline __m128 Join(const Block& v) { const __m128 x = _mm_shuffle_ps(_mm_shuffle_ps(v.r[0], v.r[1], 0x4E), v.r[1], 0x99); const __m128 z = _mm_shuffle_ps(v.r[2], v.r[2], 0x39); const __m128 y = _mm_shuffle_ps(v.r[1], v.r[2], 0x4E); return Op(Op(v.r[0], x), Op(y, z)); }
static __forceinline __m128 JoinV(Block v) { const __m128 x = _mm_shuffle_ps(_mm_shuffle_ps(v.r[0], v.r[1], 0x4E), v.r[1], 0x99); const __m128 z = _mm_shuffle_ps(v.r[2], v.r[2], 0x39); const __m128 y = _mm_shuffle_ps(v.r[1], v.r[2], 0x4E); return Op(Op(v.r[0], x), Op(y, z)); }
static __forceinline __m128 JoinR(const __m128& a, const __m128& b, const __m128& c) { const __m128 x = _mm_shuffle_ps(_mm_shuffle_ps(a, b, 0x4E), b, 0x99); const __m128 z = _mm_shuffle_ps(c, c, 0x39); const __m128 y = _mm_shuffle_ps(b, c, 0x4E); return Op(Op(a, x), Op(y, z)); }
static __forceinline __m128 JoinQ(__m128 a, __m128 b, __m128 c) { const __m128 x = _mm_shuffle_ps(_mm_shuffle_ps(a, b, 0x4E), b, 0x99); const __m128 z = _mm_shuffle_ps(c, c, 0x39); const __m128 y = _mm_shuffle_ps(b, c, 0x4E); return Op(Op(a, x), Op(y, z)); }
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
        if (p + 4 < pEnd) {  v.r[1] = Op(v.r[1], _mm_and_ps(vMask, _mm_load_ps(p + 4))); vMask = vAll; 
v.r[0] = Op(v.r[0], _mm_and_ps(vMask, _mm_load_ps(p))); } else { 
v.r[0] = Op(v.r[0], _mm_and_ps(vMask, _mm_load_ps(p))); }
    }
}

// 0x000000014103FF20
Value_14103FF20 sub_000000014103FF20(const Stream_14103FF20* pStream)
{
    if (!pStream->nStride)
    {
        const Value_14103FF20& v = *pStream->pData;
        const float f = (float)pStream->nCount;
        return Scale(v, f);
    }
    Block v; memset(&v, 0, sizeof(v));
    const float* pEnd = (const float*)pStream->End();
    const float* p = (const float*)pStream->Begin();
    Reduce(v, p, pEnd);
    const __m128 a = _mm_shuffle_ps(_mm_shuffle_ps(v.r[0], v.r[1], 0x4E), v.r[1], 0x99);
    const __m128 c = _mm_shuffle_ps(v.r[2], v.r[2], 0x39);
    const __m128 b = _mm_shuffle_ps(v.r[1], v.r[2], 0x4E);
    __m128 r = Op(Op(v.r[0], a), Op(b, c));
    return *(const Value_14103FF20*)&r;
}
