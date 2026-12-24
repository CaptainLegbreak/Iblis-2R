// Arcsine of 256 floats (asin = pi/2 - acos, acos from the |x| polynomial times sqrt(1 - |x|), mirrored for
// negative x): four at a time, then a scalar tail.
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; } __m128i;

extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 a);
extern "C" __m128 _mm_set_ss(float f);
extern "C" float _mm_cvtss_f32(__m128 a);
extern "C" __m128 _mm_sub_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_add_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_and_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_andnot_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_or_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_min_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_sqrt_ps(__m128 a);
extern "C" __m128 _mm_min_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_sqrt_ss(__m128 a);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int nImm);
extern "C" __m128i _mm_castps_si128(__m128 a);
extern "C" __m128 _mm_castsi128_ps(__m128i a);
extern "C" __m128i _mm_srai_epi32(__m128i a, int nCount);

float sub_00000001400AFBD0(float fValue);   // 0x00000001400AFBD0

extern const __m128 g_00000001415E67E0;   // 0x00000001415E67E0
extern const __m128 g_00000001415E6BF0;   // 0x00000001415E6BF0
extern const __m128 g_0000000141738620;   // 0x0000000141738620
extern const __m128 g_00000001417384C0;   // 0x00000001417384C0
extern const __m128 g_0000000141737FA0;   // 0x0000000141737FA0
extern const __m128 g_0000000141738CD0;   // 0x0000000141738CD0
extern const __m128 g_00000001417386C0;   // 0x00000001417386C0

// 0x0000000140E91FA0
void sub_0000000140E91FA0(const float* pSrc, float* pDst)
{
    float* pEnd = pDst + 256;
    if (pDst <= pEnd - 4)
    {
        const __m128 vCoefficients = g_00000001415E67E0;
        const __m128 vAbsMask = g_00000001415E6BF0;
        const __m128 vHalfPi = g_0000000141738620;
        const __m128 vOne = g_00000001417384C0;
        const __m128 vC6 = g_0000000141737FA0;
        const __m128 vC7 = g_0000000141738CD0;
        const __m128 vPi = g_00000001417386C0;
        const __m128 vC0 = _mm_shuffle_ps(vCoefficients, vCoefficients, 0x00);
        const __m128 vC1 = _mm_shuffle_ps(vCoefficients, vCoefficients, 0x55);
        const __m128 vC2 = _mm_shuffle_ps(vCoefficients, vCoefficients, 0xAA);
        const __m128 vC3 = _mm_shuffle_ps(vCoefficients, vCoefficients, 0xFF);
        do
        {
            __m128 x = _mm_loadu_ps(pSrc);
            pSrc += 4;
            __m128 a = _mm_min_ps(_mm_and_ps(x, vAbsMask), vOne);
            __m128 vNegative = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(x), 31));
            __m128 vRoot = _mm_sqrt_ps(_mm_sub_ps(vOne, a));
            __m128 p = _mm_add_ps(_mm_mul_ps(a, vC7), vC6);
            p = _mm_add_ps(_mm_mul_ps(p, a), vC3);
            p = _mm_add_ps(_mm_mul_ps(p, a), vC2);
            p = _mm_add_ps(_mm_mul_ps(p, a), vC1);
            p = _mm_add_ps(_mm_mul_ps(p, a), vC0);
            p = _mm_mul_ps(p, vRoot);
            __m128 r = _mm_or_ps(_mm_and_ps(_mm_sub_ps(vPi, p), vNegative), _mm_andnot_ps(vNegative, p));
            _mm_storeu_ps(pDst, _mm_sub_ps(vHalfPi, r));
            pDst += 4;
        } while (pDst <= pEnd - 4);
    }
    while (pDst < pEnd)
    {
        float x = *pSrc++;
        float a = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(sub_00000001400AFBD0(x)), _mm_set_ss(1.0f)));
        float s = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(1.0f - a)));
        float r = (((((0.019467467f - a * 0.0043601324f) * a - 0.045130268f) * a + 0.087973088f) * a - 0.21453293f) * a + 1.5707964f) * s;
        if (!(x >= 0.0f))
            r = 3.1415927f - r;
        *pDst++ = 1.5707964f - r;
    }
}
