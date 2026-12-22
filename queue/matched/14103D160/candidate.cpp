#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416D1CF0[4];   // 0x00000001416D1CF0

struct Value_14103D160 { int n; Value_14103D160() {} };


// A stream of values; a uniform one keeps a single value.
struct Stream_14103D160
{
    const int* pData;                       // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

static __forceinline __m128 Reduce(const float* p, const float* pEnd)
{
    __m128 v[3]; for (int i = 0; i < 3; ++i) v[i] = _mm_setzero_ps();
    if ((unsigned long long)(pEnd - p) >= 12)
    {
        pEnd -= 12;
        for (; p <= pEnd; p += 12)
        {
            v[0] = _mm_or_ps(v[0], _mm_load_ps(p)); v[1] = _mm_or_ps(v[1], _mm_load_ps(p + 4)); v[2] = _mm_or_ps(v[2], _mm_load_ps(p + 8));
        }
        pEnd += 12;
    }
    if (p != pEnd)
    {
        __m128 vAll = g_00000001416D1CF0[0];
        __m128 m = _mm_loadu_ps((const float*)g_00000001416D1CF0 + (((unsigned int)(unsigned long long)pEnd - (unsigned int)(unsigned long long)p) & 15));
        __m128 k = m;
        if (p + 8 < pEnd)
        {
            struct { __m128 v; } t = { _mm_and_ps(m, _mm_load_ps(p + 8)) };
            k = vAll;
            v[2] = _mm_or_ps(v[2], t.v);
        }
        if (p + 4 < pEnd)
        {
            v[1] = _mm_or_ps(v[1], _mm_and_ps(k, _mm_load_ps(p + 4)));
            k = vAll;
        }
        v[0] = _mm_or_ps(v[0], _mm_and_ps(k, _mm_load_ps(p)));
    }
    struct { __m128 v; } r = { v[0] }; for (int i = 1; i < 3; ++i) r.v = _mm_or_ps(r.v, v[i]);
    r.v = _mm_or_ps(_mm_shuffle_ps(r.v, r.v, 0x4E), r.v);
    return _mm_or_ps(_mm_shuffle_ps(r.v, r.v, 0xB1), r.v);
}

static __forceinline Value_14103D160 Load(const Value_14103D160* p) { return *p; }
static __forceinline Value_14103D160 Low(__m128 r) { return *(Value_14103D160*)&r; }
static __forceinline void Store(Value_14103D160& o, const Value_14103D160& i) { o = i; }
static __forceinline Value_14103D160 All(const Value_14103D160* p, const Value_14103D160* e) { struct { __m128 v; } r = { Reduce((const float*)p, (const float*)e) }; return Low(r.v); }

// 0x000000014103D160
Value_14103D160 sub_000000014103D160(const Stream_14103D160* pStream)
{
    struct { const Value_14103D160* v; } p = { (const Value_14103D160*)pStream->pData };
    if (!pStream->nStride)
        return Load(p.v);
    return All(p.v, p.v + pStream->nCount);

}
