union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_load_ss(const float* pValue);
extern "C" __m128 _mm_shuffle_ps(__m128 tA, __m128 tB, unsigned int nImm);

struct Vec4_14102A540 { __m128 v; };
extern float g_0000000142068548;   // 0x0000000142068548

// 0x000000014102A540
Vec4_14102A540 sub_000000014102A540()
{
    Vec4_14102A540 result;
    result.v = _mm_load_ss(&g_0000000142068548);
    result.v = _mm_shuffle_ps(result.v, result.v, 0);
    return result;
}
