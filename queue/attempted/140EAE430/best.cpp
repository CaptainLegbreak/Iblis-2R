#include <xmmintrin.h>

void sub_0000000140EAF200(const float* pArray, const float* pOther, float* pDest, float* pEnd);   // 0x0000000140EAF200

// Adds two float streams into a third. Strides are in bytes; with a packed destination and two packed sources
// it adds four at a time and stores the last one to three singly, with one packed source it hands off to
// sub_140EAF200, and otherwise it walks all three strides one float at a time.
// 0x0000000140EAE430
void sub_0000000140EAE430(float* pDest, unsigned int nDestStride, unsigned int nCount, const float* pA, unsigned int nAStride, const float* pB, unsigned int nBStride)
{
    float* pEnd = reinterpret_cast<float*>(reinterpret_cast<char*>(pDest) + nDestStride * nCount);
    bool bAPacked = nAStride == 4;
    bool bBPacked = nBStride == 4;
    if (nDestStride == 4 && (bAPacked | bBPacked))
    {
        if (bAPacked & bBPacked)
        {
            float* pLast = pEnd - 4;
            while (pDest <= pLast)
            {
                _mm_storeu_ps(pDest, _mm_add_ps(_mm_loadu_ps(pB), _mm_loadu_ps(pA)));
                pDest += 4;
                pA += 4;
                pB += 4;
            }
            __m128 vSum = _mm_add_ps(_mm_loadu_ps(pB), _mm_loadu_ps(pA));
            switch (static_cast<int>(pEnd - pDest))
            {
            case 3:
                _mm_store_ss(pDest + 2, _mm_shuffle_ps(vSum, vSum, 0xAA));
            case 2:
                _mm_store_ss(pDest + 1, _mm_shuffle_ps(vSum, vSum, 0x55));
            case 1:
                _mm_store_ss(pDest, vSum);
            }
            return;
        }
        if (bAPacked)
            sub_0000000140EAF200(pA, pB, pDest, pEnd);
        else
            sub_0000000140EAF200(pB, pA, pDest, pEnd);
        return;
    }
    for (unsigned int i = 0; i < nCount; ++i)
    {
        __m128 vB = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<const char*>(pB) + i * nBStride));
        __m128 vA = _mm_load_ss(reinterpret_cast<const float*>(reinterpret_cast<const char*>(pA) + i * nAStride));
        _mm_store_ss(reinterpret_cast<float*>(reinterpret_cast<char*>(pDest) + nDestStride * i), _mm_add_ss(vA, vB));
    }
}
