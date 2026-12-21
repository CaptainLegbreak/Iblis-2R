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
// Positive float infinity, kept in this unit so the compiler knows the call leaves rcx alone, as LTCG did.
// 0x00000001407E3050
__declspec(noinline) float sub_00000001407E3050()
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000)));
}
}

struct D2Object1410D2EB0Strc
{
    char pad0x00[0x18];
    float f18;                          // 0x18
};

// Sets the float at +0x18 to positive infinity and returns the object.
// 0x00000001410D2EB0
D2Object1410D2EB0Strc* sub_00000001410D2EB0(D2Object1410D2EB0Strc* pObject)
{
    pObject->f18 = sub_00000001407E3050();
    return pObject;
}
