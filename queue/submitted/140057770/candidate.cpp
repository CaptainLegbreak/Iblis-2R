union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
    short m128i_i16[8];
    int m128i_i32[4];
    long long m128i_i64[2];
    unsigned char m128i_u8[16];
    unsigned short m128i_u16[8];
    unsigned int m128i_u32[4];
    unsigned long long m128i_u64[2];
};

extern const __m128i g_0000000141824AA0;   // 0x0000000141824AA0
extern __m128i g_0000000141EBBD00;   // 0x0000000141EBBD00

// 0x0000000140057770
// stands for the compiler's dynamic initializer (??__E) of g_0000000141EBBD00
void sub_0000000140057770()
{
    g_0000000141EBBD00 = g_0000000141824AA0;
}
