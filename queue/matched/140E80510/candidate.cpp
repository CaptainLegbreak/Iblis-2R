typedef union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
    short m128i_i16[8];
    int m128i_i32[4];
    long long m128i_i64[2];
    unsigned char m128i_u8[16];
    unsigned short m128i_u16[8];
    unsigned int m128i_u32[4];
    unsigned long long m128i_u64[2];
} __m128i;

extern "C"
{
    __m128i _mm_setzero_si128(void);
    __m128i _mm_sad_epu8(__m128i a, __m128i b);
    __m128i _mm_adds_epu16(__m128i a, __m128i b);
    __m128i _mm_srli_si128(__m128i a, int nBytes);
    int _mm_extract_epi16(__m128i a, int nIndex);
}

// 0x0000000140E80510
unsigned int sub_0000000140E80510(const __m128i* pData, int nSize)
{
    __m128i vZero = _mm_setzero_si128();
    __m128i vSum = _mm_sad_epu8(vZero, pData[0]);
    for (int i = 16; i < nSize; i += 16)
    {
        pData++;
        vSum = _mm_adds_epu16(vSum, _mm_sad_epu8(vZero, *pData));
    }
    vSum = _mm_adds_epu16(_mm_srli_si128(vSum, 8), vSum);
    return _mm_extract_epi16(vSum, 0);
}
