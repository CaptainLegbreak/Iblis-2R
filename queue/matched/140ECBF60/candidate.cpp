union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
    unsigned long long m128_u64[2];
};

union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
    long long m128i_i64[2];
};

extern "C" __m128i _mm_cvtsi32_si128(int);
extern "C" __m128 _mm_castsi128_ps(__m128i);
extern "C" float _mm_cvtss_f32(__m128);

namespace
{
// The verified float constant getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did.
// 0x0000000140771F30
__declspec(noinline) float sub_0000000140771F30()
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000)));
}
}

struct alignas(16) D2Vector4Strc
{
    float f[4];
};

// Fills all four lanes with positive infinity.
// 0x0000000140ECBF60
D2Vector4Strc* sub_0000000140ECBF60(D2Vector4Strc* pResult)
{
    const float fValue = sub_0000000140771F30();
    pResult->f[0] = fValue; pResult->f[1] = fValue; pResult->f[2] = fValue; pResult->f[3] = fValue;
    return pResult;
}
