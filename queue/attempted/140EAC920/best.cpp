#include <xmmintrin.h>

void sub_0000000140EAF9A0(const void* pArray, const void* pOne, unsigned char* pDest, unsigned char* pEnd);   // 0x0000000140EAF9A0

// Multiplies two streams of four-float vectors into a third, each with its own byte stride. When the destination and
// at least one source are packed (stride 16), a packed loop is used; a source with any other stride is then taken as a
// single vector applied to every element.
// 0x0000000140EAC920
void sub_0000000140EAC920(unsigned char* pDest, unsigned int nDestStride, unsigned int nCount, const unsigned char* pA, unsigned int nAStride, const unsigned char* pB, unsigned int nBStride)
{
    unsigned char* pEnd = pDest + nDestStride * nCount;
    bool bPackedA = nAStride == 16;
    bool bPackedB = nBStride == 16;
    if (nDestStride == 16 && (bPackedA || bPackedB))
    {
        if (bPackedA && bPackedB)
        {
            for (; pDest <= pEnd - 16; pDest += 16, pA += 16, pB += 16)
                *(__m128*)pDest = _mm_mul_ps(*(const __m128*)pA, *(const __m128*)pB);
            return;
        }
        if (nAStride == 16)
            sub_0000000140EAF9A0(pA, pB, pDest, pEnd);
        else
            sub_0000000140EAF9A0(pB, pA, pDest, pEnd);
        return;
    }
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const float* x = (const float*)(pA + i * nAStride);
        const float* y = (const float*)(pB + i * nBStride);
        float* d = (float*)(pDest + i * nDestStride);
        d[0] = x[0] * y[0];
        d[1] = x[1] * y[1];
        d[2] = x[2] * y[2];
        d[3] = x[3] * y[3];
    }
}
