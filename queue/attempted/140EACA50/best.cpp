#include <xmmintrin.h>

void sub_0000000140EAF9D0(const float* pB, const float* pA, float* pDst, float* pEnd);   // 0x0000000140EAF9D0
void sub_0000000140EAFA40(const float* pA, const float* pB, float* pDst, float* pEnd);   // 0x0000000140EAFA40

// Divides two strided float arrays element by element (strides in bytes). Packed four at a time when everything is
// contiguous; a contiguous destination with one contiguous source goes to its own routine; otherwise one at a time.
// 0x0000000140EACA50
void sub_0000000140EACA50(unsigned char* pDst, unsigned int nDstStride, unsigned int nCount, const unsigned char* pA,
                          unsigned int nAStride, const unsigned char* pB, unsigned int nBStride)
{
    unsigned char* pEnd = pDst + nDstStride * nCount;
    bool bAPacked = nAStride == 4;
    bool bBPacked = nBStride == 4;
    if (nDstStride == 4 && (bAPacked || bBPacked))
    {
        if (bAPacked && bBPacked)
        {
            float* pOut = reinterpret_cast<float*>(pDst);
            const float* pLeft = reinterpret_cast<const float*>(pA);
            const float* pRight = reinterpret_cast<const float*>(pB);
            for (; pOut <= reinterpret_cast<float*>(pEnd) - 4; pOut += 4, pLeft += 4, pRight += 4)
                _mm_storeu_ps(pOut, _mm_div_ps(_mm_loadu_ps(pLeft), _mm_loadu_ps(pRight)));
            __m128 vLast = _mm_div_ps(_mm_loadu_ps(pLeft), _mm_loadu_ps(pRight));
            switch (reinterpret_cast<float*>(pEnd) - pOut)
            {
            case 3:
                _mm_store_ss(pOut + 2, _mm_shuffle_ps(vLast, vLast, 0xAA));
            case 2:
                _mm_store_ss(pOut + 1, _mm_shuffle_ps(vLast, vLast, 0x55));
            case 1:
                _mm_store_ss(pOut, vLast);
            }
            return;
        }
        if (bAPacked)
            sub_0000000140EAFA40(reinterpret_cast<const float*>(pA), reinterpret_cast<const float*>(pB), reinterpret_cast<float*>(pDst), reinterpret_cast<float*>(pEnd));
        else
            sub_0000000140EAF9D0(reinterpret_cast<const float*>(pB), reinterpret_cast<const float*>(pA), reinterpret_cast<float*>(pDst), reinterpret_cast<float*>(pEnd));
        return;
    }
    for (unsigned int i = 0; i < nCount; ++i)
        *reinterpret_cast<float*>(pDst + nDstStride * i) =
            *reinterpret_cast<const float*>(pA + nAStride * i) / *reinterpret_cast<const float*>(pB + nBStride * i);
}
