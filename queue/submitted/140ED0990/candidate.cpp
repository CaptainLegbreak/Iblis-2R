// Signs of a stream of 4-float vectors: 1 with the sign of each value.
// Packed 16-byte output strides go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED4480(unsigned int* pOut, const unsigned int* pIn, unsigned int nCount);   // 0x0000000140ED4480

inline __m128 Op_140ED0990(__m128 x)
{
    return _mm_castsi128_ps(_mm_cvtsi32_si128((_mm_cvtsi128_si32(_mm_castps_si128(x)) & 0x80000000) | 0x3F800000));
}

// 0x0000000140ED0990
void sub_0000000140ED0990(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 16)
    {
        sub_0000000140ED4480((unsigned int*)pOut, (const unsigned int*)pIn, nCount * 4);
        return;
    }
    char* const pEnd = (char*)pOut + nOutStride * nCount;
    if ((char*)pOut >= pEnd)
        return;
    do
    {
        _mm_store_ss(&pOut[0], Op_140ED0990(_mm_load_ss(&pIn[0])));
        _mm_store_ss(&pOut[1], Op_140ED0990(_mm_load_ss(&pIn[1])));
        _mm_store_ss(&pOut[2], Op_140ED0990(_mm_load_ss(&pIn[2])));
        _mm_store_ss(&pOut[3], Op_140ED0990(_mm_load_ss(&pIn[3])));
        pIn = (const float*)((const char*)pIn + nInStride);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
