#include <emmintrin.h>

struct Vector_140E92EE0
{
    __m128i v;
};

extern const __m128 g_00000001417394E0;   // 0x00000001417394E0

static __forceinline __m128 Abs(__m128 v) { return _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1)); }

// Estimated atan2(y, x) in the first lane: an odd polynomial on r = y/x, or on -1/r where |r| > 1, then the
// quadrant offsets for x <= 0 and the x == 0 case.
// 0x0000000140E92EE0
__declspec(noinline) static Vector_140E92EE0 sub_0000000140E92EE0(const Vector_140E92EE0& tY, const Vector_140E92EE0& tX)
{
    const __m128 vSign = _mm_castsi128_ps(_mm_cvtsi32_si128((int)0x80000000));
    const __m128 vX = _mm_castsi128_ps(tX.v);
    const __m128 vY = _mm_castsi128_ps(tY.v);
    const __m128 vZero = _mm_set_ss(0.0f);
    const __m128 vOne = _mm_set_ss(1.0f);
    const __m128 vXNonPositive = _mm_cmple_ss(vX, vZero);
    const __m128 vRatio = _mm_div_ss(vY, vX);
    const __m128 vThird = _mm_set_ss(0.087292947f);
    const __m128 vAbs = Abs(vRatio);
    const __m128 vSmall = _mm_cmple_ss(vAbs, vOne);
    const __m128 vXNonZero = _mm_cmpneq_ss(vX, vZero);
    const __m128 vHalfPi = _mm_set_ss(1.5707964f);
    const __m128 vYSign = _mm_and_ps(vY, vSign);
    const __m128 vNegative = _mm_sub_ss(_mm_setzero_ps(), vRatio);
    const __m128 vRecip = _mm_rcp_ss(vNegative);
    const __m128 vBig1 = _mm_andnot_ps(vSmall, vRecip);
    const __m128 vSmall1 = _mm_and_ps(vRatio, vSmall);
    const __m128 vT = _mm_or_ps(vBig1, vSmall1);
    const __m128 vBelow = _mm_cmple_ss(vRatio, vOne);
    const __m128 vMinus = _mm_and_ps(vBelow, vSign);
    const __m128 vSide = _mm_or_ps(vMinus, vHalfPi);
    const __m128 vBig = _mm_xor_ps(vSmall, g_00000001417394E0);
    const __m128 vOffset = _mm_and_ps(vSide, vBig);
    const __m128 vT2 = _mm_mul_ss(vT, vT);
    const __m128 vP1 = _mm_mul_ss(vThird, vT2);
    const __m128 vP2 = _mm_add_ss(vP1, _mm_set_ss(-0.30189478f));
    const __m128 vP3 = _mm_mul_ss(vP2, vT2);
    const __m128 vP4 = _mm_add_ss(vP3, vOne);
    const __m128 vPoly = _mm_mul_ss(vP4, vT);
    const __m128 vWhole = _mm_add_ss(vOffset, vPoly);
    const __m128 vAngle = _mm_and_ps(vXNonZero, vWhole);
    const __m128 vYHalfPi = _mm_or_ps(vYSign, vHalfPi);
    const __m128 vSum = _mm_add_ss(vYHalfPi, _mm_and_ps(vYHalfPi, vXNonZero));
    const __m128 vQuadrant = _mm_and_ps(vXNonPositive, vSum);
    const __m128 vResult = _mm_add_ss(vAngle, vQuadrant);

    Vector_140E92EE0 tResult;
    tResult.v = _mm_castps_si128(vResult);
    return tResult;
}
struct sub_0000000140F4BAE0_Key
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
struct sub_0000000140F4BAE0_Value
{
    const char* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Packed_140FCBC60
{
    unsigned int nX;                        // 0x00
    unsigned int nY;                        // 0x04
    unsigned int nZ;                        // 0x08
};
struct Float3_140FCBC60
{
    float x, y, z;
};
static __forceinline float AsFloat(unsigned int n)
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(n)));
}
// The angle of a direction, from the vector library.
static __forceinline float ArcTangent(float fY, float fX)
{
    return _mm_cvtss_f32(_mm_castsi128_ps(sub_0000000140E92EE0(Vector_140E92EE0{ _mm_castps_si128(_mm_set_ss(fY)) }, Vector_140E92EE0{ _mm_castps_si128(_mm_set_ss(fX)) }).v));
}

// Turns packed directions into a fraction, longitude and a second fraction, each from 0 to 1.
// 0x0000000140FCBC60
void sub_0000000140FCBC60(const sub_0000000140F4BAE0_Key* pOut, const sub_0000000140F4BAE0_Value* pIn)
{
    char* pTo = pOut->pData;
    char* pEnd = pTo + (pOut->nStride ? pOut->nStride * pOut->nCount : (unsigned int)sizeof(Float3_140FCBC60));
    const char* pFrom = pIn->pData;
    while (pTo < pEnd)
    {
        const Packed_140FCBC60* pPacked = (const Packed_140FCBC60*)pFrom;
        Float3_140FCBC60* pResult = (Float3_140FCBC60*)pTo;
        unsigned int nFractions = pPacked->nY;
        float fFirst = AsFloat(((nFractions & 0x7FFF) | 0x3F8000) << 8);
        float fSecond = AsFloat(((nFractions >> 8) & 0x7FFF00) | 0x3F800000);
        fFirst -= 1.0f; fSecond -= 1.0f;
        const float fAngle = ArcTangent(AsFloat(pPacked->nX), AsFloat(pPacked->nZ)) * 0.318309873f * 0.5f + 0.5f;
        pResult->x = fFirst;
        pResult->y = fAngle;
        pResult->z = fSecond;
        pFrom += pIn->nStride;
        pTo += pOut->nStride;
    }
}
