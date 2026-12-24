// Third-party: libvpx vpx_sum_squares_2d_i16_sse2 (not a target; attempted only to record the identification).
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; } __m128i;
extern "C" __m128i _mm_loadl_epi64(const __m128i* p);
extern "C" __m128i _mm_madd_epi16(__m128i a, __m128i b);
extern "C" __m128i _mm_add_epi32(__m128i a, __m128i b);
extern "C" __m128i _mm_srli_epi64(__m128i a, int n);
extern "C" int _mm_cvtsi128_si32(__m128i a);

unsigned long long sub_0000000140E165A0(const short* pSrc, int nStride, int nSize);   // 0x0000000140E165A0

// 0x0000000140E16790
unsigned long long sub_0000000140E16790(const short* pSrc, int nStride, int nSize)
{
    if (nSize == 4)
    {
        const __m128i v0 = _mm_loadl_epi64((const __m128i*)(pSrc + 0 * nStride));
        const __m128i v1 = _mm_loadl_epi64((const __m128i*)(pSrc + 1 * nStride));
        const __m128i v2 = _mm_loadl_epi64((const __m128i*)(pSrc + 2 * nStride));
        const __m128i v3 = _mm_loadl_epi64((const __m128i*)(pSrc + 3 * nStride));
        const __m128i s0 = _mm_madd_epi16(v0, v0);
        const __m128i s1 = _mm_madd_epi16(v1, v1);
        const __m128i s2 = _mm_madd_epi16(v2, v2);
        const __m128i s3 = _mm_madd_epi16(v3, v3);
        const __m128i s01 = _mm_add_epi32(s0, s1);
        const __m128i s23 = _mm_add_epi32(s2, s3);
        const __m128i s = _mm_add_epi32(s01, s23);
        return (unsigned long long)_mm_cvtsi128_si32(_mm_add_epi32(s, _mm_srli_epi64(s, 32)));
    }
    return sub_0000000140E165A0(pSrc, nStride, nSize);
}
