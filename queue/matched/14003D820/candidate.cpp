typedef union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
    unsigned __int64 m128_u64[2];
    char m128_i8[16];
    short m128_i16[8];
    int m128_i32[4];
    __int64 m128_i64[2];
    unsigned char m128_u8[16];
    unsigned short m128_u16[8];
    unsigned int m128_u32[4];
} __m128;

extern const __m128 g_0000000141738080;   // 0x0000000141738080
extern __m128 g_0000000141D3A4E0;         // 0x0000000141D3A4E0

// A dynamic initializer (the compiler's ??__E symbol): one global initialized from another.
// 0x000000014003D820
void sub_000000014003D820()
{
    g_0000000141D3A4E0 = g_0000000141738080;
}
