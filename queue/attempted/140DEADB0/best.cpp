// Fills sixteen rows of a strided buffer with the same 16-byte pattern.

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

extern "C" void _mm_storeu_si128(__m128i* pDest, __m128i v);

extern const __m128i g_0000000141825880;   // 0x0000000141825880

// 0x0000000140DEADB0
void sub_0000000140DEADB0(unsigned char* pRows, long long nStride)
{
    for (int nRow = 16; nRow != 0; --nRow)
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(pRows), g_0000000141825880);
        pRows += nStride;
    }
}
