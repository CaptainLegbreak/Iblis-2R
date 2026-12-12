union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_shuffle_ps(__m128 tA, __m128 tB, unsigned int nImm);
extern "C" void _mm_storeu_ps(float* pDest, __m128 tValue);

struct Vec4_14102A560
{
    float f[4];
    Vec4_14102A560(float fValue)
    {
        __m128 tValue = _mm_set_ss(fValue);
        _mm_storeu_ps(f, _mm_shuffle_ps(tValue, tValue, 0));
    }
};
extern float g_00000001426219F0;   // 0x00000001426219F0

// 0x000000014102A560
Vec4_14102A560 sub_000000014102A560()
{
    return Vec4_14102A560(g_00000001426219F0);
}
