// Fast arctangent of an array of quotients y/x into the full circle: four at a time, then one by one.

#include <emmintrin.h>

extern const __m128 g_00000001415E6BF0;   // 0x00000001415E6BF0
extern const __m128 g_00000001417384C0;   // 0x00000001417384C0
extern const __m128 g_0000000141738620;   // 0x0000000141738620
extern const __m128 g_0000000141738D00;   // 0x0000000141738D00
extern const __m128 g_0000000141738050;   // 0x0000000141738050

// 0x0000000140E93030
void sub_0000000140E93030(const float* pY, const float* pX, float* pDst, unsigned int nCount)
{
    float* pEnd = pDst + nCount;
    if (pDst <= pEnd - 4)
    {
        const __m128 vAbsMask = g_00000001415E6BF0;
        const __m128 vZero = _mm_setzero_ps();
        const __m128 vSignMask = _mm_castsi128_ps(_mm_set1_epi32(0x80000000));
        const __m128 vOne = g_00000001417384C0;
        const __m128 vHalfPi = g_0000000141738620;
        const __m128 vC1 = g_0000000141738D00;
        const __m128 vC2 = g_0000000141738050;
        do
        {
            const __m128 x = _mm_loadu_ps(pX);
            const __m128 q = _mm_div_ps(_mm_loadu_ps(pY), x);
            pX += 4;
            const __m128 xNonZero = _mm_cmpneq_ps(vZero, x);
            const __m128 inRange = _mm_cmple_ps(_mm_and_ps(q, vAbsMask), vOne);
            const __m128 t = _mm_or_ps(_mm_andnot_ps(inRange, _mm_rcp_ps(_mm_sub_ps(vZero, q))), _mm_and_ps(q, inRange));
            const __m128 offset = _mm_andnot_ps(inRange, _mm_or_ps(_mm_and_ps(_mm_cmple_ps(q, vOne), vSignMask), vHalfPi));
            const __m128 s = _mm_or_ps(_mm_and_ps(vSignMask, *(const __m128*)pY), vHalfPi);
            pY += 4;
            const __m128 t2 = _mm_mul_ps(t, t);
            const __m128 xNonPos = _mm_cmple_ps(x, vZero);
            const __m128 a = _mm_add_ps(_mm_mul_ps(_mm_add_ps(_mm_mul_ps(_mm_add_ps(_mm_mul_ps(t2, vC2), vC1), t2), vOne), t), offset);
            _mm_storeu_ps(pDst, _mm_add_ps(_mm_and_ps(a, xNonZero), _mm_and_ps(_mm_add_ps(_mm_and_ps(s, xNonZero), s), xNonPos)));
            pDst += 4;
        } while (pDst <= pEnd - 4);
    }
    if (pDst < pEnd)
    {
        const __m128 vOne = _mm_set_ss(1.0f);
        const __m128 vSignMask = _mm_castsi128_ps(_mm_cvtsi32_si128(0x80000000));
        const __m128 vHalfPi = _mm_set_ss(1.5707963705062866f);
        const __m128 vC1 = _mm_set_ss(-0.30189478397369385f);
        const __m128 vC2 = _mm_set_ss(0.08729294687509537f);
        const __m128 vZero = _mm_setzero_ps();
        const __m128 vZero2 = _mm_set_ss(0.0f);
        const __m128 vAllOnes = _mm_castsi128_ps(_mm_set1_epi32(-1));
        do
        {
            const __m128 x = _mm_load_ss(pX);
            __m128 y = _mm_load_ss(pY);
            ++pX;
            ++pY;
            const __m128 q = _mm_div_ss(y, x);
            const __m128 s = _mm_or_ps(_mm_and_ps(y, vSignMask), vHalfPi);
            const __m128 inRange = _mm_cmple_ss(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(q), 1), 1)), vOne);
            const __m128 xNonZero = _mm_cmpneq_ss(x, vZero);
            const __m128 xNonPos = _mm_cmple_ss(x, vZero);
            const __m128 t = _mm_or_ps(_mm_andnot_ps(inRange, _mm_rcp_ss(_mm_sub_ss(vZero2, q))), _mm_and_ps(q, inRange));
            const __m128 offset = _mm_and_ps(_mm_or_ps(_mm_and_ps(_mm_cmple_ss(q, vOne), vSignMask), vHalfPi), _mm_xor_ps(inRange, vAllOnes));
            const __m128 t2 = _mm_mul_ss(t, t);
            const __m128 a = _mm_add_ss(offset, _mm_mul_ss(_mm_add_ss(_mm_mul_ss(_mm_add_ss(_mm_mul_ss(vC2, t2), vC1), t2), vOne), t));
            _mm_store_ss(pDst, _mm_add_ss(_mm_and_ps(a, xNonZero), _mm_and_ps(_mm_add_ss(s, _mm_and_ps(s, xNonZero)), xNonPos)));
            ++pDst;
        } while (pDst < pEnd);
    }
}
