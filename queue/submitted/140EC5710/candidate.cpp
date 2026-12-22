#include <emmintrin.h>

extern float g_0000000142068548;   // 0x0000000142068548
extern const __m128 g_00000001416CEA90;   // 0x00000001416CEA90

void sub_0000000140ED2700(float* pDst, const float* pSrc, unsigned int nCount);   // 0x0000000140ED2700

static __forceinline __m128 Set(float f)
{
    return _mm_load_ss(&f);
}

// The swizzle keeps x, y, z, w where they are: inferred from the operand order it gives in six functions of this family, no
// direct evidence.
static __forceinline __m128 IsInf(__m128 v)
{
    const __m128 vInf = Set(g_0000000142068548);
    return _mm_cmpeq_ss(_mm_and_ps(_mm_shuffle_ps(v, v, 0xE4), vInf), vInf);
}

static __forceinline __m128 IsZero(__m128 v, __m128 vZero)
{
    return _mm_cmpeq_ss(_mm_shuffle_ps(v, v, 0xE4), vZero);
}

// Cube root: a third of the exponent bits as the first guess, two Newton steps; 0 and infinity handled apart.
struct Cbrt
{
    __m128 vThird;
    __m128 vZero;
    __m128i vMul;
    __m128i vMagic;
    __m128 vOnes;

    __forceinline Cbrt()
        : vThird(Set(0.333333343f)), vZero(Set(0.0f)), vMul(_mm_set1_epi32(0xAAABAAAB)), vMagic(_mm_set1_epi32(0x2A508935)), vOnes(_mm_castsi128_ps(_mm_set1_epi32(-1)))
    {
    }

    __forceinline __m128 operator()(__m128 x) const
    {
        x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
        const __m128i vBits = _mm_castps_si128(_mm_shuffle_ps(x, x, 0));
        __m128 y = _mm_castsi128_ps(_mm_add_epi32(_mm_srli_epi32(_mm_mulhi_epu16(vMul, vBits), 1), vMagic));
        const __m128 mInf = IsInf(x);
        const __m128 mSpecial = _mm_or_ps(IsZero(x, vZero), mInf);
        unsigned int n = 2;
        do
        {
            const __m128 y2 = _mm_mul_ss(y, y);
            const __m128 r = _mm_rcp_ss(y2);
            const __m128 q = _mm_sub_ss(_mm_add_ss(r, r), _mm_mul_ss(_mm_mul_ss(y2, r), r));
            y = _mm_mul_ss(_mm_add_ss(_mm_mul_ss(q, x), _mm_add_ss(y, y)), vThird);
        } while (--n);
        return _mm_or_ps(_mm_and_ps(_mm_xor_ps(mSpecial, vOnes), y), _mm_and_ps(mInf, g_00000001416CEA90));
    }
};

static __forceinline void CbrtStrided(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, unsigned int nCount)
{
    const float* pEnd = (const float*)((const char*)pDst + nCount * nDstStride);
    for (; pDst < pEnd; pSrc = (const float*)((const char*)pSrc + nSrcStride), pDst = (float*)((char*)pDst + nDstStride))
    {
        float* pOut = pDst;
        const float* pIn = pSrc;
        for (unsigned long long nOffset = 0; nOffset < sizeof(float) * 3; nOffset += sizeof(float))
        {
            __m128 x = _mm_load_ss(pIn);
            x = Cbrt()(x);
            ++pIn;
            _mm_store_ss(pOut, x);
            ++pOut;
        }
    }
}

// The cube root of each component of a stream of 3-float vectors, each side with its own byte stride. Packed output
// goes to the packed form.
// 0x0000000140EC5710
void sub_0000000140EC5710(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, unsigned long long nCount)
{
    if (nDstStride == sizeof(float) * 3)
        sub_0000000140ED2700(pDst, pSrc, nCount * 3);
    else
        CbrtStrided(pDst, nDstStride, pSrc, nSrcStride, nCount);
}
