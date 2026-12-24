// A dynamic initializer: stands for the compiler's ??__E symbol of a float global initialised with the SSE square
// root of 6 divided by 24 (plain sqrtss, no errno path, so an SSE intrinsic rather than sqrtf).
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
    unsigned __int64 m128_u64[2];
    __int8 m128_i8[16];
    __int16 m128_i16[8];
    __int32 m128_i32[4];
    __int64 m128_i64[2];
    unsigned __int8 m128_u8[16];
    unsigned __int16 m128_u16[8];
    unsigned __int32 m128_u32[4];
};

extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_sqrt_ss(__m128 vValue);
extern "C" float _mm_cvtss_f32(__m128 vValue);

extern float g_0000000141D277C8;   // 0x0000000141D277C8

// 0x0000000140035C10
void sub_0000000140035C10()
{
    g_0000000141D277C8 = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(6.0f))) / 24.0f;
}
