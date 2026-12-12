// Stands for the compiler's dynamic initializer of four SSE vector globals: -infinity in every lane, then three zeros.
// The constant is a union of integer and vector lanes (DirectXMath's XMVECTORU32 shape).
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" __m128 _mm_setzero_ps(void);

union VectorU32
{
    int n[4];
    __m128 v;
};

extern __m128 g_0000000141EBBA50;   // 0x0000000141EBBA50
extern __m128 g_0000000141EBBA60;   // 0x0000000141EBBA60
extern __m128 g_0000000141EBBA70;   // 0x0000000141EBBA70
extern __m128 g_0000000141EBBA80;   // 0x0000000141EBBA80

// 0x0000000140056D90
void sub_0000000140056D90()
{
    const VectorU32 tNegInfinity = { { (int)0xFF800000, (int)0xFF800000, (int)0xFF800000, (int)0xFF800000 } };

    g_0000000141EBBA50 = tNegInfinity.v;
    g_0000000141EBBA60 = _mm_setzero_ps();
    g_0000000141EBBA70 = _mm_setzero_ps();
    g_0000000141EBBA80 = _mm_setzero_ps();
}
