#include <xmmintrin.h>

void sub_0000000140EAF3C0(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EAF3C0

// Adds nCount pairs of four-float vectors, with a packed path when the strides allow it.
// 0x0000000140EABF20
void sub_0000000140EABF20(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pA, unsigned int nAStride,
                          const char* pB, unsigned int nBStride)
{
    char* pEnd = pDst + nDstStride * nCount;
    const bool bPackedA = nAStride == 16;
    const bool bPackedB = nBStride == 16;
    if (nDstStride == 16 && (bPackedA | bPackedB))
    {
        if (bPackedA & bPackedB)
        {
            for (; pDst <= pEnd - 16; pDst += 16, pA += 16, pB += 16)
                _mm_storeu_ps((float*)pDst, _mm_add_ps(_mm_loadu_ps((const float*)pA), _mm_loadu_ps((const float*)pB)));
            return;
        }
        if (nAStride == 16)
            return sub_0000000140EAF3C0(pA, pB, pDst, pEnd);
        return sub_0000000140EAF3C0(pB, pA, pDst, pEnd);
    }
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const float* a = (const float*)(pA + i * nAStride);
        const float* b = (const float*)(pB + i * nBStride);
        float* d = (float*)(pDst + i * nDstStride);
        d[0] = a[0] + b[0];
        d[1] = a[1] + b[1];
        d[2] = a[2] + b[2];
        d[3] = a[3] + b[3];
    }
}
