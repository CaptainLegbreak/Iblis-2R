#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001415E9BA0[4];   // 0x00000001415E9BA0

struct Value_140FB8E90 { int n; Value_140FB8E90() {} };


// A stream of values; a uniform one keeps a single value.
struct Stream_140FB8E90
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
        __m128 vAll = g_00000001415E9BA0[0];
        __m128 m = _mm_loadu_ps((const float*)g_00000001415E9BA0 + (((unsigned int)(unsigned long long)pEnd - (unsigned int)(unsigned long long)p) & 15));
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

static __forceinline Value_140FB8E90 Load(const Value_140FB8E90* p) { return *p; }
static __forceinline Value_140FB8E90 Low(__m128 r) { return *(Value_140FB8E90*)&r; }
static __forceinline void Store(Value_140FB8E90& o, const Value_140FB8E90& i) { o = i; }
static __forceinline Value_140FB8E90 All(const Value_140FB8E90* p, const Value_140FB8E90* e) { struct { __m128 v; } r = { Reduce((const float*)p, (const float*)e) }; return Low(r.v); }

// 0x0000000140FB8E90
Value_140FB8E90 sub_0000000140FB8E90(const Stream_140FB8E90* pStream)
{
    struct { const Value_140FB8E90* v; } p = { (const Value_140FB8E90*)pStream->pData };
    if (!pStream->nStride)
        return Load(p.v);
    return All(p.v, p.v + pStream->nCount);

}
