#include <xmmintrin.h>

struct Float4_140EAF200
{
    __m128 m;
    __forceinline Float4_140EAF200() {}
    __forceinline Float4_140EAF200(__m128 v) : m(v) {}
    __forceinline Float4_140EAF200(const Float4_140EAF200& o) : m(o.m) {}
};
static __forceinline Float4_140EAF200 Op_140EAF200(Float4_140EAF200 a, Float4_140EAF200 b) { return Float4_140EAF200(_mm_mul_ps(a.m, b.m)); }
static __forceinline Float4_140EAF200 Load_140EAF200(const float* p, int n) { return Float4_140EAF200(_mm_load_ps(p + n)); }
static __forceinline void Store_140EAF200(float* p, int n, Float4_140EAF200 v) { _mm_storeu_ps(p + n, v.m); }

// Fills a stream of two floats: product of the value (first) and each entry, entry by entry.
// pSrc is 16-byte aligned, pEnd is the end of pDst; the last incomplete vector is written float by float.
// 0x0000000140EAF850
void sub_0000000140EAF850(const float* pSrc, const float* pValue, float* pDst, float* pEnd)
{
    const __m128 tPair = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pValue);
    const Float4_140EAF200 c(_mm_movelh_ps(tPair, tPair));
    float* const pLast = pEnd - 4;
    for (; pDst <= pLast; pDst += 4)
    {
        const Float4_140EAF200 x = *(const Float4_140EAF200*)pSrc;
        pSrc += 4;
        Store_140EAF200(pDst, 0, Op_140EAF200(c, x));
    }
    const Float4_140EAF200 r = Op_140EAF200(c, Load_140EAF200(pSrc, 0));
    switch ((int)(pEnd - pDst))
    {
    case 3:
        _mm_store_ss(&pDst[2], _mm_shuffle_ps(r.m, r.m, _MM_SHUFFLE(2, 2, 2, 2)));
    case 2:
        _mm_store_ss(&pDst[1], _mm_shuffle_ps(r.m, r.m, _MM_SHUFFLE(1, 1, 1, 1)));
    case 1:
        _mm_store_ss(&pDst[0], r.m);
    }
}
