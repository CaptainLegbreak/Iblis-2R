#include <intrin.h>

__declspec(align(16)) static const unsigned int s_anAbsMask[4] = { 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF };

// 0x0000000140F16520
void sub_0000000140F16520(const float* pY, const float* pX, float* pOut, unsigned int nCount)
{
    float* pEnd = pOut + nCount;

    if (pOut <= pEnd - 4)
    {
        const __m128 vAbsMask = _mm_load_ps((const float*)s_anAbsMask);
        const __m128 vZero = _mm_setzero_ps();
        const __m128i vSignMask = _mm_set1_epi32(0x80000000);
        const __m128 vOne = _mm_set1_ps(1.0f);
        const __m128 vHalfPi = _mm_set1_ps(1.5707964f);
        const __m128 vC1 = _mm_set1_ps(-0.32570156f);
        const __m128 vC2 = _mm_set1_ps(0.15342996f);

        do
        {
            __m128 vX = _mm_loadu_ps(pX);
            __m128 vY = _mm_loadu_ps(pY);
            __m128 vQuotient = _mm_div_ps(vY, vX);
            pX += 4;
            __m128 vNonZero = _mm_cmpneq_ps(vZero, vX);
            __m128 vNegQuotient = _mm_sub_ps(vZero, vQuotient);
            __m128 vSmall = _mm_cmple_ps(_mm_and_ps(vQuotient, vAbsMask), vOne);
            __m128 vNegative = _mm_cmple_ps(vX, vZero);

            __m128 vRecip = _mm_rcp_ps(vNegQuotient);
            __m128 vValid = _mm_and_ps(_mm_cmpneq_ps(vRecip, vZero), _mm_cmpneq_ps(vNegQuotient, vZero));
            __m128 vError = _mm_mul_ps(_mm_mul_ps(vNegQuotient, vRecip), vRecip);
            vRecip = _mm_sub_ps(_mm_add_ps(vRecip, vRecip), _mm_and_ps(vValid, vError));

            __m128 vOffset = _mm_or_ps(_mm_and_ps(_mm_cmple_ps(vQuotient, vOne), _mm_castsi128_ps(vSignMask)), vHalfPi);
            vOffset = _mm_andnot_ps(vSmall, vOffset);
            __m128 vZ = _mm_or_ps(_mm_andnot_ps(vSmall, vRecip), _mm_and_ps(vQuotient, vSmall));

            __m128 vZ2 = _mm_mul_ps(vZ, vZ);
            __m128 vPoly = _mm_add_ps(_mm_mul_ps(vZ2, _mm_set1_ps(-0.042330209f)), vC2);
            vPoly = _mm_add_ps(_mm_mul_ps(vPoly, vZ2), vC1);
            vPoly = _mm_add_ps(_mm_mul_ps(vPoly, vZ2), vOne);
            vPoly = _mm_add_ps(_mm_mul_ps(vPoly, vZ), vOffset);

            __m128 vQuarter = _mm_or_ps(_mm_and_ps(_mm_castsi128_ps(vSignMask), vY), vHalfPi);
            pY += 4;
            __m128 vHalf = _mm_and_ps(_mm_add_ps(_mm_and_ps(vQuarter, vNonZero), vQuarter), vNegative);
            _mm_storeu_ps(pOut, _mm_add_ps(_mm_and_ps(vPoly, vNonZero), vHalf));
            pOut += 4;
        } while (pOut <= pEnd - 4);
    }

    if (pOut < pEnd)
    {
        const __m128 vOne = _mm_set_ss(1.0f);
        const __m128 vSignMask = _mm_castsi128_ps(_mm_cvtsi32_si128(0x80000000));
        const __m128 vHalfPi = _mm_set_ss(1.5707964f);
        const __m128 vZero = _mm_set_ss(0.0f);
        const __m128 vC1 = _mm_set_ss(-0.32570156f);
        const __m128 vC2 = _mm_set_ss(0.15342996f);
        const __m128 vZero2 = _mm_setzero_ps();

        do
        {
            __m128 vX = _mm_load_ss(pX);
            __m128 vY = _mm_load_ss(pY);
            pX++;
            pY++;
            __m128 vNonZero = _mm_cmpneq_ss(vX, vZero);
            __m128 vQuotient = _mm_div_ss(vY, vX);
            __m128 vNegQuotient = _mm_sub_ss(vZero2, vQuotient);
            __m128 vSmall = _mm_cmple_ss(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(vQuotient), 1), 1)), vOne);
            __m128 vNegative = _mm_cmple_ss(vX, vZero);

            __m128 vRecip = _mm_rcp_ss(vNegQuotient);
            __m128 vValid = _mm_and_ps(_mm_cmpneq_ss(vRecip, vZero2), _mm_cmpneq_ss(vNegQuotient, vZero2));
            __m128 vError = _mm_mul_ss(_mm_mul_ss(vNegQuotient, vRecip), vRecip);
            vRecip = _mm_sub_ss(_mm_add_ss(vRecip, vRecip), _mm_and_ps(vValid, vError));

            __m128 vOffset = _mm_or_ps(_mm_and_ps(_mm_cmple_ss(vQuotient, vOne), vSignMask), vHalfPi);
            vOffset = _mm_and_ps(vOffset, _mm_xor_ps(vSmall, _mm_castsi128_ps(_mm_set1_epi32(-1))));
            __m128 vZ = _mm_or_ps(_mm_andnot_ps(vSmall, vRecip), _mm_and_ps(vSmall, vQuotient));
            __m128 vZ2 = _mm_mul_ss(vZ, vZ);
            __m128 vPoly = _mm_add_ss(_mm_mul_ss(_mm_set_ss(-0.042330209f), vZ2), vC2);
            vPoly = _mm_add_ss(_mm_mul_ss(vPoly, vZ2), vC1);
            vPoly = _mm_add_ss(_mm_mul_ss(vPoly, vZ2), vOne);
            vOffset = _mm_add_ss(vOffset, _mm_mul_ss(vPoly, vZ));

            __m128 vQuarter = _mm_or_ps(_mm_and_ps(vSignMask, vY), vHalfPi);
            __m128 vHalf = _mm_and_ps(_mm_add_ss(vQuarter, _mm_and_ps(vQuarter, vNonZero)), vNegative);
            _mm_store_ss(pOut, _mm_add_ss(_mm_and_ps(vOffset, vNonZero), vHalf));
            pOut++;
        } while (pOut < pEnd);
    }
}
