// Stands for the compiler's dynamic initializer of four SSE vector globals: all bits zero, then integer ones, twice.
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

extern __m128 g_0000000141EBB7D0;   // 0x0000000141EBB7D0
extern __m128 g_0000000141EBB7E0;   // 0x0000000141EBB7E0
extern __m128 g_0000000141EBB7F0;   // 0x0000000141EBB7F0
extern __m128 g_0000000141EBB800;   // 0x0000000141EBB800

// 0x0000000140056C60
void sub_0000000140056C60()
{
    const VectorU32 tOne = { { 1, 1, 1, 1 } };

    g_0000000141EBB7D0 = _mm_setzero_ps();
    g_0000000141EBB7E0 = tOne.v;
    g_0000000141EBB7F0 = _mm_setzero_ps();
    g_0000000141EBB800 = tOne.v;
}
