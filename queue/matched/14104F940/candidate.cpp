// 0x000000014104F940  the base-2 radical inverse of an index (its bits reversed) as a float in [0, 1), returned in
// the first lane of a 16-byte vector: the reversed bits become the mantissa of a float in [1, 2), minus 1.

union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
    unsigned long long m128_u64[2];
    char m128_i8[16];
    short m128_i16[8];
    int m128_i32[4];
    long long m128_i64[2];
    unsigned char m128_u8[16];
    unsigned short m128_u16[8];
    unsigned int m128_u32[4];
};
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
extern "C" __m128i _mm_cvtsi32_si128(int a);
extern "C" __m128 _mm_castsi128_ps(__m128i a);
extern "C" __m128 _mm_sub_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_set_ss(float a);
extern "C" float _mm_cvtss_f32(__m128 a);
extern "C" unsigned int __cdecl _rotl(unsigned int nValue, int nShift);
#pragma intrinsic(_rotl)
#pragma intrinsic(_mm_cvtsi32_si128, _mm_castsi128_ps, _mm_sub_ss, _mm_set_ss, _mm_cvtss_f32)

struct Vector_14104F940
{
    __m128 v;
};

// 0x000000014104F940
Vector_14104F940 sub_000000014104F940(unsigned int nIndex)
{
    // the 32-bit reversal with only the bits the mantissa keeps (the masks as the original has them; the full masks
    // compile to an xor-merge form instead), its final half swap and >> 9 folded into one rotate
    unsigned int nBits = ((nIndex >> 1) & 0x155555) | ((nIndex & 0x555555) << 1);
    nBits = ((nBits >> 2) & 0x233333) | ((nBits & 0x333333) << 2);
    nBits = ((nBits >> 4) & 0xE0F0F) | ((nBits & 0xF0F0F) << 4);
    nBits = ((nBits >> 8) & 0xFF) | ((nBits & 0xFFFE00FF) << 8);
    nBits = _rotl(nBits, 7);
    Vector_14104F940 tResult;
    tResult.v = _mm_set_ss(_mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(nBits | 0x3F800000))) - 1.0f);
    return tResult;
}
