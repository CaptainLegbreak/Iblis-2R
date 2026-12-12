// Returns the smallest normalised float, built from its bit pattern with SSE intrinsics (movd xmm0,eax).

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

// 0x00000001407EC4C0
float sub_00000001407EC4C0()
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0x00800000)));
}
