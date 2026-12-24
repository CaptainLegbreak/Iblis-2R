#include <xmmintrin.h>

struct Float4_140EB0EF0
{
    __m128 m;
    __forceinline Float4_140EB0EF0() {}
    __forceinline Float4_140EB0EF0(__m128 v) : m(v) {}
};
static __forceinline Float4_140EB0EF0 Load_140EB0EF0(const float* p) { return Float4_140EB0EF0(_mm_load_ps(p)); }
static __forceinline void Store_140EB0EF0(float* p, Float4_140EB0EF0 v) { _mm_storeu_ps(p, v.m); }

// 0x0000000140EB0EF0
void sub_0000000140EB0EF0(const Float4_140EB0EF0* pSrc, Float4_140EB0EF0* pDst, Float4_140EB0EF0* pEnd, const unsigned int* pIndices)
{
    Float4_140EB0EF0* const pLast = pEnd - 4;
    for (; pDst <= pLast; pIndices += 4)
    {
        Float4_140EB0EF0 x[4];
        x[0] = Load_140EB0EF0((const float*)(pSrc + (int)pIndices[0]));
        x[1] = Load_140EB0EF0((const float*)(pSrc + (int)pIndices[1]));
        x[2] = Load_140EB0EF0((const float*)(pSrc + (int)pIndices[2]));
        x[3] = Load_140EB0EF0((const float*)(pSrc + (int)pIndices[3]));
        Store_140EB0EF0((float*)(pDst++), x[0]);
        Store_140EB0EF0((float*)(pDst++), x[1]);
        Store_140EB0EF0((float*)(pDst++), x[2]);
        Store_140EB0EF0((float*)(pDst++), x[3]);
    }
    for (; pDst < pEnd; ++pDst, ++pIndices)
        _mm_storeu_ps((float*)pDst, _mm_load_ps((const float*)(pSrc + *pIndices)));
}
