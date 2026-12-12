union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" void _mm_storeu_ps(float* pValues, __m128 vValue);

struct D2UnknownStrc
{
    float fVec[4];                          // 0x00
    int n10;                                // 0x10
    int n14;                                // 0x14
};

extern const __m128 g_0000000141659C70;   // 0x0000000141659C70

// 0x0000000140786830
void sub_0000000140786830(D2UnknownStrc* pThis)
{
    _mm_storeu_ps(pThis->fVec, g_0000000141659C70);
    pThis->n10 = 0;
    pThis->n14 = -1;
}
