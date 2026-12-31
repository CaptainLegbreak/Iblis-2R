// iblis: fp:fast
#include <emmintrin.h>

// The first, or any other, of a register's four numbers.
#define FIRST_140F505E0(v) ((unsigned int)_mm_cvtsi128_si32(v))
#define LANE_140F505E0(v, n) ((unsigned int)_mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(v), _mm_castsi128_ps(v), n))))

// Reads the pixel under each of a list of places from 0 to 1 along a row of pixels.
// 0x0000000140F505E0
void sub_0000000140F505E0(const float* pX, unsigned int nStride, unsigned int* pOut, unsigned int* pEnd, const unsigned int* pPixels, unsigned int nWidth)
{
    unsigned int* const pLast = pEnd;
    const float fWidth = (float)nWidth * 0.99999f;
    if (nStride == 4 && ((unsigned char)((unsigned char)(unsigned long long)pX | (unsigned char)(unsigned long long)pOut) & 0xf) == 0)
    {
        pEnd -= 8;
        if (pOut <= pEnd)
        {
            const __m128 vWidth = _mm_set1_ps(fWidth);
            const __m128 vZero = _mm_setzero_ps();
            const __m128 vOne = _mm_set1_ps(1.0f);
            do
            {
                __m128 a = _mm_load_ps(pX);
                __m128 b = _mm_load_ps(pX + 4);
                a = _mm_max_ps(a, vZero);
                b = _mm_max_ps(b, vZero);
                a = _mm_min_ps(a, vOne);
                b = _mm_min_ps(b, vOne);
                const __m128i i = _mm_cvttps_epi32(_mm_mul_ps(a, vWidth));
                const __m128i j = _mm_cvttps_epi32(_mm_mul_ps(b, vWidth));
                pOut[0] = pPixels[FIRST_140F505E0(i)];
                pOut[1] = pPixels[LANE_140F505E0(i, 0x55)];
                pOut[2] = pPixels[LANE_140F505E0(i, 0xaa)];
                pOut[3] = pPixels[LANE_140F505E0(i, 0xff)];
                pOut[4] = pPixels[FIRST_140F505E0(j)];
                pOut[5] = pPixels[LANE_140F505E0(j, 0x55)];
                pOut[6] = pPixels[LANE_140F505E0(j, 0xaa)];
                pOut[7] = pPixels[LANE_140F505E0(j, 0xff)];
                pX += 8;
                pOut += 8;
            } while (pOut <= pEnd);
        }
    }
    for (; pOut < pLast; ++pOut)
    {
        const __m128 f = _mm_mul_ss(_mm_min_ss(_mm_max_ss(_mm_load_ss(pX), _mm_setzero_ps()), _mm_set_ss(1.0f)), _mm_set_ss(fWidth));
        *pOut = pPixels[FIRST_140F505E0(_mm_cvttps_epi32(f))];
        pX = (const float*)((const char*)pX + nStride);
    }
}
