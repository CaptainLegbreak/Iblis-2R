typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; } __m128i;
extern "C" __m128i _mm_cvtsi32_si128(int);
extern "C" __m128 _mm_castsi128_ps(__m128i);
extern "C" float _mm_cvtss_f32(__m128);
extern "C" float __cdecl atan2f(float, float);
extern "C" float __cdecl asinf(float);

struct StridedArray_141017250
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// A direction packed in three words: the outer two are floats, the middle one holds two 15-bit fractions.
struct Packed_141056AC0
{
    unsigned int nX;                        // 0x00
    unsigned int nFractions;                // 0x04
    unsigned int nZ;                        // 0x08
};

struct Float3_141056AC0
{
    float x, y, z;
};

static __forceinline float AsFloat(unsigned int n)
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(n)));
}

static __forceinline float Fraction(unsigned int n)
{
    return AsFloat(((n & 0x7FFF) | 0x3F8000) << 8) - 1.0f;
}

// Turns packed directions into longitude, latitude and a second fraction, each from 0 to 1.
// 0x0000000141056AC0
void sub_0000000141056AC0(const StridedArray_141017250* pOut, const StridedArray_141017250* pIn)
{
    char* pTo = pOut->pData;
    char* pEnd = pTo + (pOut->nStride ? pOut->nStride * pOut->nCount : (unsigned int)sizeof(Float3_141056AC0));
    const char* pFrom = pIn->pData;
    while (pTo < pEnd)
    {
        const Packed_141056AC0* pPacked = (const Packed_141056AC0*)pFrom;
        Float3_141056AC0* pResult = (Float3_141056AC0*)pTo;
        unsigned int nFractions = pPacked->nFractions;
        float fFirst = Fraction(nFractions);
        float fSecond = AsFloat(((nFractions >> 8) & 0x7FFF00) | 0x3F800000) - 1.0f;
        pResult->x = atan2f(AsFloat(pPacked->nX), AsFloat(pPacked->nZ)) * 0.318309873f * 0.5f + 0.5f;
        pResult->y = 0.5f - asinf(fFirst * 2.0f - 1.0f) * 0.318309873f;
        pResult->z = fSecond;
        pFrom += pIn->nStride;
        pTo += pOut->nStride;
    }
}
