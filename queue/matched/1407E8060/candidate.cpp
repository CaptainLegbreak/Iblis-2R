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
extern "C" __m128i _mm_castps_si128(__m128);
extern "C" int _mm_cvtsi128_si32(__m128i);
extern "C" __m128 _mm_set_ss(float);

static bool sub_00000001407E8060_Is(float fValue, int nBits)
{
    return _mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(fValue))) == nBits;
}

// 0x00000001407E8060
bool sub_00000001407E8060(float fValue)
{
    if (sub_00000001407E8060_Is(fValue, 0x7F800000))
        return true;
    if (sub_00000001407E8060_Is(fValue, (int)0xFF800000))
        return true;
    return false;
}
