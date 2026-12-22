#include <xmmintrin.h>

void sub_0000000140EAFDC0(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EAFDC0
void sub_0000000140EAFE30(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EAFE30

// Writes a < b masks for nCount float pairs. With packed (4-byte) strides everywhere it compares four at a time;
// with one side packed and the other broadcast it hands off to a helper; otherwise it goes element by element.
// 0x0000000140EACF50
void sub_0000000140EACF50(char* pDst, int nDstStride, unsigned int nCount, const char* pA, int nAStride,
                          const char* pB, int nBStride)
{
    char* pEnd = pDst + (unsigned int)(nDstStride * nCount);
    bool bPackedA = nAStride == 4;
    bool bPackedB = nBStride == 4;
    if (nDstStride == 4 && (bPackedA || bPackedB))
    {
        if (bPackedA && bPackedB)
        {
            for (; pDst <= pEnd - 16; pDst += 16, pA += 16, pB += 16)
                _mm_storeu_ps((float*)pDst, _mm_cmplt_ps(_mm_loadu_ps((const float*)pA), _mm_loadu_ps((const float*)pB)));
            __m128 tLast = _mm_cmplt_ps(_mm_loadu_ps((const float*)pA), _mm_loadu_ps((const float*)pB));
            switch ((int)((pEnd - pDst) >> 2))
            {
            case 3:
                _mm_store_ss((float*)pDst + 2, _mm_shuffle_ps(tLast, tLast, 0xAA));
            case 2:
                _mm_store_ss((float*)pDst + 1, _mm_shuffle_ps(tLast, tLast, 0x55));
            case 1:
                _mm_store_ss((float*)pDst, tLast);
            }
        }
        else if (bPackedA)
        {
            sub_0000000140EAFE30(pA, pB, pDst, pEnd);
            return;
        }
        else
        {
            sub_0000000140EAFDC0(pB, pA, pDst, pEnd);
            return;
        }
    }
    else
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            __m128 tB = _mm_load_ss((const float*)(pB + i * nBStride));
            __m128 tA = _mm_load_ss((const float*)(pA + i * nAStride));
            _mm_store_ss((float*)(pDst + i * nDstStride), _mm_cmplt_ss(tA, tB));
        }
    }
}
