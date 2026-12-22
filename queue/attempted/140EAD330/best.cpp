#include <xmmintrin.h>

void sub_0000000140EB0180(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EB0180
void sub_0000000140EB01B0(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EB01B0

static __forceinline void Body(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pA, unsigned int nAStride, const char* pB, unsigned int nBStride)
{
    char* pEnd = pDst + nDstStride * nCount;
    const bool bPackedA = nAStride == 16;
    const bool bPackedB = nBStride == 16;
    if (nDstStride == 16 && (bPackedA | bPackedB))
    {
        if (bPackedA & bPackedB)
        {
            for (; pDst <= pEnd - 16; pDst += 16, pA += 16, pB += 16)
                *(__m128*)pDst = _mm_cmplt_ps(*(const __m128*)pA, *(const __m128*)pB);
        }
        else if (nAStride != 16)
            sub_0000000140EB0180(pB, pA, pDst, pEnd);
        else
            sub_0000000140EB01B0(pA, pB, pDst, pEnd);
        return;
    }
    for (unsigned int i = 0; i < nCount; ++i)
        for (int j = 0; j < 4; ++j)
            _mm_store_ss((float*)(pDst + i * nDstStride) + j, _mm_cmplt_ss(_mm_load_ss((const float*)(pA + i * nAStride) + j), _mm_load_ss((const float*)(pB + i * nBStride) + j)));
}

// 0x0000000140EAD330
void sub_0000000140EAD330(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pA, unsigned int nAStride,
                          const char* pB, unsigned int nBStride, ...)
{
    Body(pDst, nDstStride, nCount, pA, nAStride, pB, nBStride);
}
