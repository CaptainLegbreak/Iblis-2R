// Cube roots of a stream of floats (|x|): a bit-trick first guess refined by one Newton step, zero stays zero and
// infinity stays infinity; a packed 4-byte output stride goes to the contiguous version.
#include <emmintrin.h>
extern float g_0000000142068548;   // 0x0000000142068548
extern const __m128 g_00000001416CEA90;   // 0x00000001416CEA90
void sub_0000000140ED2B70(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED2B70

// 0x0000000140EBAEC0
void sub_0000000140EBAEC0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    const unsigned int n = nCount;
    if (nOutStride == 4)
    {
        sub_0000000140ED2B70(pOut, pIn, n);
        return;
    }
    char* pEnd = (char*)pOut + n * nOutStride;
    if ((char*)pOut >= pEnd)
        return;
    const __m128 tThird = _mm_set_ss(0.333333343f);
    const __m128 tZero = _mm_setzero_ps();
    const __m128i tScale = _mm_set1_epi32((int)0xAAABAAAB);
    const __m128i tBias = _mm_set1_epi32(0x2A508935);
    const __m128 tAllOnes = _mm_castsi128_ps(_mm_set1_epi32(-1));
    do
    {
        __m128 x = _mm_load_ss(pIn);
        __m128i g = tScale;
        x = _mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(x), 1));
        pIn = (const float*)((const char*)pIn + nInStride);
        x = _mm_castsi128_ps(_mm_srli_epi32(_mm_castps_si128(x), 1));
        __m128 tShuffled = x;
        __m128 tIsInf = x;
        tShuffled = _mm_shuffle_ps(tShuffled, x, 0);
        g = _mm_mulhi_epu16(g, _mm_castps_si128(tShuffled));
        const __m128 tInf = _mm_load_ss(&g_0000000142068548);
        tIsInf = _mm_and_ps(tIsInf, tInf);
        tIsInf = _mm_cmpeq_ss(tIsInf, tInf);
        __m128 tGuess = _mm_castsi128_ps(_mm_add_epi32(_mm_srli_epi32(g, 1), tBias));
        __m128 t = _mm_mul_ss(tGuess, tGuess);
        tGuess = _mm_add_ss(tGuess, tGuess);
        t = _mm_mul_ss(_mm_rcp_ss(t), x);
        __m128 tSpecial = _mm_or_ps(_mm_cmpeq_ss(x, tZero), tIsInf);
        tIsInf = _mm_and_ps(tIsInf, g_00000001416CEA90);
        t = _mm_add_ss(t, tGuess);
        tSpecial = _mm_xor_ps(tSpecial, tAllOnes);
        t = _mm_mul_ss(t, tThird);
        t = _mm_or_ps(_mm_and_ps(t, tSpecial), tIsInf);
        _mm_store_ss(pOut, t);
        pOut = (float*)((char*)pOut + nOutStride);
    } while ((char*)pOut < pEnd);
}
