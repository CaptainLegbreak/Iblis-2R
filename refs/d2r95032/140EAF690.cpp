#include <xmmintrin.h>

struct Float4_140EAF200
{
    __m128 m;
    __forceinline Float4_140EAF200() {}
    __forceinline Float4_140EAF200(__m128 v) : m(v) {}
};
static __forceinline Float4_140EAF200 Op_140EAF200(Float4_140EAF200 a, Float4_140EAF200 b) { return Float4_140EAF200(_mm_sub_ps(a.m, b.m)); }
static __forceinline Float4_140EAF200 Load_140EAF200(const float* p, int n) { return Float4_140EAF200(_mm_load_ps(p + n)); }
static __forceinline void Store_140EAF200(float* p, int n, Float4_140EAF200 v) { _mm_storeu_ps(p + n, v.m); }
static __forceinline Float4_140EAF200 Op1_140EAF200(Float4_140EAF200 a, Float4_140EAF200 b) { return Float4_140EAF200(_mm_sub_ss(a.m, b.m)); }
static __forceinline Float4_140EAF200 Load1_140EAF200(const float* p, int n) { return Float4_140EAF200(_mm_set_ss(p[n])); }
static __forceinline void Store1_140EAF200(float* p, int n, Float4_140EAF200 v) { _mm_store_ss(p + n, v.m); }

// Fills a stream of three floats: difference of each entry (first) and the value, entry by entry.
// pSrc is 16-byte aligned, pEnd is the end of pDst; the last incomplete vector is written float by float.
// 0x0000000140EAF690
void sub_0000000140EAF690(const float* pSrc, const float* pValue, float* pDst, float* pEnd)
{
    const __m128 tAll = _mm_loadu_ps(pValue);
    const Float4_140EAF200 c0(_mm_shuffle_ps(tAll, tAll, _MM_SHUFFLE(0, 2, 1, 0)));
    const Float4_140EAF200 c1(_mm_shuffle_ps(tAll, tAll, _MM_SHUFFLE(1, 0, 2, 1)));
    const Float4_140EAF200 c2(_mm_shuffle_ps(tAll, tAll, _MM_SHUFFLE(2, 1, 0, 2)));
    float* const pLast = pEnd - 12;
    for (; pDst <= pLast; pSrc += 12, pDst += 12)
    {
        Float4_140EAF200 x[3];
        x[0] = Load_140EAF200(pSrc, 0);
        x[1] = Load_140EAF200(pSrc, 4);
        x[2] = Load_140EAF200(pSrc, 8);
        x[0] = Op_140EAF200(x[0], c0);
        x[1] = Op_140EAF200(x[1], c1);
        x[2] = Op_140EAF200(x[2], c2);
        Store_140EAF200(pDst, 0, x[0]);
        Store_140EAF200(pDst, 4, x[1]);
        Store_140EAF200(pDst, 8, x[2]);
    }
    switch ((int)(pEnd - pDst))
    {
    case 9:
    {
        Store_140EAF200(pDst, 0, Op_140EAF200(Load_140EAF200(pSrc, 0), c0));
        Store_140EAF200(pDst, 4, Op_140EAF200(Load_140EAF200(pSrc, 4), c1));
        Float4_140EAF200 s[1];
        s[0] = Load1_140EAF200(pSrc, 8);
        s[0] = Op1_140EAF200(s[0], Load1_140EAF200(pValue, 2));
        Store1_140EAF200(pDst, 8, s[0]);
        break;
    }
    case 6:
    {
        Store_140EAF200(pDst, 0, Op_140EAF200(Load_140EAF200(pSrc, 0), c0));
        Float4_140EAF200 s[2];
        s[0] = Load1_140EAF200(pSrc, 4);
        s[0] = Op1_140EAF200(s[0], Load1_140EAF200(pValue, 1));
        Store1_140EAF200(pDst, 4, s[0]);
        s[1] = Load1_140EAF200(pSrc, 5);
        s[1] = Op1_140EAF200(s[1], Load1_140EAF200(pValue, 2));
        Store1_140EAF200(pDst, 5, s[1]);
        break;
    }
    case 3:
    {
        Float4_140EAF200 s[3];
        s[0] = Load1_140EAF200(pSrc, 0);
        s[0] = Op1_140EAF200(s[0], Load1_140EAF200(pValue, 0));
        Store1_140EAF200(pDst, 0, s[0]);
        s[1] = Load1_140EAF200(pSrc, 1);
        s[1] = Op1_140EAF200(s[1], Load1_140EAF200(pValue, 1));
        Store1_140EAF200(pDst, 1, s[1]);
        s[2] = Load1_140EAF200(pSrc, 2);
        s[2] = Op1_140EAF200(s[2], Load1_140EAF200(pValue, 2));
        Store1_140EAF200(pDst, 2, s[2]);
        break;
    }
    }
}
