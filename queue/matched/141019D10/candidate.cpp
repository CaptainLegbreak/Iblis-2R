typedef union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
} __m128i;

extern "C" __m128i _mm_loadu_si128(const __m128i* pSource);
extern "C" void _mm_storeu_si128(__m128i* pDest, __m128i tValue);
extern "C" __m128i _mm_slli_si128(__m128i tValue, int nBytes);
extern "C" __m128i _mm_srli_si128(__m128i tValue, int nBytes);
extern "C" __m128i _mm_or_si128(__m128i tA, __m128i tB);

struct D2Bytes16Strc
{
    unsigned char nBytes[16];               // 0x00

    D2Bytes16Strc RotateRight2() const;
};

// The 16 bytes rotated as one 128-bit value.
// 0x0000000141019D10
D2Bytes16Strc D2Bytes16Strc::RotateRight2() const
{
    __m128i tValue = _mm_loadu_si128((const __m128i*)nBytes);
    D2Bytes16Strc tResult;
    _mm_storeu_si128((__m128i*)tResult.nBytes, _mm_or_si128(_mm_slli_si128(tValue, 14), _mm_srli_si128(tValue, 2)));
    return tResult;
}
