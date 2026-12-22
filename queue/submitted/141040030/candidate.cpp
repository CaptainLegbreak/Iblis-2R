#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_141040030 { float x, y, z, w; Value_141040030() {} Value_141040030(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {} __forceinline Value_141040030 Times(float f) const { Value_141040030 r; r.x = x * f; r.y = y * f; r.z = z * f; r.w = w * f; return r; } float& operator[](int i) { return (&x)[i]; } float operator[](int i) const { return (&x)[i]; } };

// A stream of values; a uniform one (no stride) keeps a single value.
struct Stream_141040030
{
    const Value_141040030* pData;       // 0x00
    unsigned int nCount;                 // 0x08
    unsigned int nStride;                // 0x0C

    __forceinline const Value_141040030* Begin() const { return pData; }
    __forceinline const Value_141040030* End() const { return Begin() + nCount; }
};

static __forceinline __m128 Op(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
static __forceinline Value_141040030 Scale(const Value_141040030& v, float f) { Value_141040030 r; r.x = v.x * f; r.y = v.y * f; r.z = v.z * f; r.w = v.w * f; return r; }

static __forceinline Value_141040030 Scale2(const Value_141040030* p, unsigned int n) { const Value_141040030& v = *p; const float f = (float)n; Value_141040030 r; r.x = v.x * f; r.y = v.y * f; r.z = v.z * f; r.w = v.w * f; return r; }
struct Stream_141040030; 
static __forceinline Value_141040030 operator*(const Value_141040030& v, float f) { Value_141040030 r; r.x = v.x * f; r.y = v.y * f; r.z = v.z * f; r.w = v.w * f; return r; }
static __forceinline void Scale4(Value_141040030& r, const Value_141040030& v, unsigned int n) { const float f = (float)n; r.x = v.x * f; r.y = v.y * f; r.z = v.z * f; r.w = v.w * f; }
static __forceinline void Scale5(float* o, const float* i, float f) { for (int k = 0; k < 4; ++k) o[k] = i[k] * f; }
static __forceinline void Scale6(float* o, const float* i, unsigned int n) { for (int k = 0; k < 4; ++k) o[k] = i[k] * (float)n; }
static __forceinline Value_141040030 Scale3(const Stream_141040030& s) { const Value_141040030& v = *s.pData; const float f = (float)s.nCount; Value_141040030 r; r.x = v.x * f; r.y = v.y * f; r.z = v.z * f; r.w = v.w * f; return r; }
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
        const __m128 vAll = g_00000001416D1CF0[0];
        const __m128 vTail = _mm_loadu_ps((const float*)g_00000001416D1CF0 + (((unsigned int)(unsigned long long)pEnd - (unsigned int)(unsigned long long)p) & 15));
        __m128 vMask = vTail;
        if (p + 8 < pEnd)
        { __m128 t = _mm_and_ps(vTail, _mm_load_ps(p + 8)); vMask = vAll; v[2] = Op(v[2], t); } 
        if (p + 4 < pEnd)
        { v[1] = Op(v[1], _mm_and_ps(vMask, _mm_load_ps(p + 4))); vMask = vAll; }
        v[0] = Op(v[0], _mm_and_ps(vMask, _mm_load_ps(p)));
    }
}

// 0x0000000141040030
Value_141040030 sub_0000000141040030(const Stream_141040030* pStream)
{
    if (!pStream->nStride)
    { const Value_141040030& v = *pStream->pData; const float f = (float)pStream->nCount; return Scale(v, f); }
    __m128 v[3];
    for (int i = 0; i < 3; ++i)
        v[i] = _mm_setzero_ps();
    const float* pEnd = (const float*)pStream->End();
    const float* p = (const float*)pStream->Begin();
    Reduce(v, p, pEnd);
    __m128 r = Op(Op(v[0], v[1]), v[2]);
    return *(const Value_141040030*)&r;
}
