#include <emmintrin.h>

// The sign of each of four ints: 1 for zero and above, -1 below.
inline __m128 SignOf_140ED5DD0(__m128 vValue)
{
    return _mm_or_ps(_mm_castsi128_ps(_mm_set1_epi32(1)), _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(vValue), 31)));
}

inline __m128 Load_140ED5DD0(const int* pIn)
{
    return _mm_loadu_ps(reinterpret_cast<const float*>(pIn));
}

inline __m128 Sign4_140ED5DD0(const int* pIn)
{
    return SignOf_140ED5DD0(Load_140ED5DD0(pIn));
}

// Writes the sign of each int (1 for zero and above, -1 below) to the output; sixteen at a time when both arrays are
// 16-byte aligned, then four at a time, then one at a time.
// 0x0000000140ED5DD0
void sub_0000000140ED5DD0(int* pOut, const int* pIn, unsigned int nCount)
{
    int* const pEnd = pOut + nCount;
    if (((static_cast<unsigned char>(reinterpret_cast<unsigned long long>(pOut)) |
          static_cast<unsigned char>(reinterpret_cast<unsigned long long>(pIn))) & 0xF) == 0)
    {
        for (; pOut <= pEnd - 16; pOut += 16, pIn += 16)
        {
            const __m128 v0 = Load_140ED5DD0(pIn);
            const __m128 v1 = Load_140ED5DD0(pIn + 4);
            const __m128 v2 = Load_140ED5DD0(pIn + 8);
            const __m128 v3 = Load_140ED5DD0(pIn + 12);
            _mm_storeu_ps(reinterpret_cast<float*>(pOut), SignOf_140ED5DD0(v0));
            _mm_storeu_ps(reinterpret_cast<float*>(pOut + 4), SignOf_140ED5DD0(v1));
            _mm_storeu_ps(reinterpret_cast<float*>(pOut + 8), SignOf_140ED5DD0(v2));
            _mm_storeu_ps(reinterpret_cast<float*>(pOut + 12), SignOf_140ED5DD0(v3));
        }
    }
    for (; pOut <= pEnd - 4; pOut += 4, pIn += 4)
        _mm_storeu_ps(reinterpret_cast<float*>(pOut), Sign4_140ED5DD0(pIn));
    for (; pOut < pEnd; ++pOut, ++pIn)
        *pOut = (*pIn >> 31) | 1;
}
