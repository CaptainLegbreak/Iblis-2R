#include <xmmintrin.h>

// A strided array of 3-float vectors (or packed 4-float ones when the stride is 16).
struct VectorArray_1410660D0
{
    float* pData;                           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// Scales every vector in the array by the given vector, component by component.
// 0x00000001410660D0
void sub_00000001410660D0(VectorArray_1410660D0* pArray, const __m128* pScale)
{
    char* p = (char*)pArray->pData;
    if (pArray->nStride == 16)
    {
        char* pEnd = p + (unsigned int)(pArray->nCount * 4) * 4;
        if (!((unsigned long long)p & 0xF) && p <= pEnd - 16)
        {
            __m128 vScale = _mm_loadu_ps((const float*)pScale);
            for (; p <= pEnd - 16; p += 0x40)
            {
                __m128 v2 = _mm_mul_ps(_mm_loadu_ps((float*)(p + 0x20)), vScale);
                _mm_storeu_ps((float*)p, _mm_mul_ps(vScale, *(__m128*)p));
                _mm_storeu_ps((float*)(p + 0x10), _mm_mul_ps(vScale, *(__m128*)(p + 0x10)));
                _mm_storeu_ps((float*)(p + 0x20), v2);
                _mm_storeu_ps((float*)(p + 0x30), _mm_mul_ps(vScale, *(__m128*)(p + 0x30)));
            }
        }
        for (; p < pEnd; p += 0x10)
            _mm_storeu_ps((float*)p, _mm_mul_ps(_mm_loadu_ps((const float*)pScale), *(__m128*)p));
        return;
    }
    char* pEnd = p + pArray->nCount * pArray->nStride;
    for (; p < pEnd; p += pArray->nStride)
    {
        __m128 v = _mm_mul_ps(_mm_loadu_ps((const float*)pScale), _mm_loadu_ps((float*)p));
        _mm_storel_pi((__m64*)p, v);
        _mm_store_ss((float*)(p + 8), _mm_movehl_ps(v, v));
    }
}
