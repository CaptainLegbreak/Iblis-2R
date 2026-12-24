union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" void _mm_storeu_ps(float* pValues, __m128 vValue);
struct S { float a[4]; float b[4]; int n20; int n24; };
extern const __m128 g_0000000141577EA0;   // 0x0000000141577EA0

// 0x000000014071E300
void sub_000000014071E300(S* s)
{
    __m128 v = g_0000000141577EA0;
    _mm_storeu_ps(s->a, v);
    _mm_storeu_ps(s->b, v);
    s->n20 = 0;
    s->n24 = -1;
}
