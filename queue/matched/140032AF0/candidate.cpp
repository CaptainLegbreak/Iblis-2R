// The compiler's dynamic initializer (??__E) of a file-scope float, written as a plain function:
// g = sqrt(200.0f), through the SSE intrinsic: a plain sqrtf(200.0f) is not folded and compiles to 61 bytes, not 24.
union __declspec(intrin_type) __declspec(align(16)) __m128
{
	float m128_f32[4];
};

extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_sqrt_ss(__m128 tValue);
extern "C" float _mm_cvtss_f32(__m128 tValue);

extern float g_0000000141D25910;   // 0x0000000141D25910

// 0x0000000140032AF0
void sub_0000000140032AF0()
{
	g_0000000141D25910 = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(200.0f)));
}
