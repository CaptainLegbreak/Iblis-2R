// Fast sine and cosine of an array of floats: the cosine is the parabola approximation of the value shifted by a
// quarter turn, written to the first output; the sine pass then fills the second output.

union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" __m128 _mm_load_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 a);
extern "C" __m128 _mm_load_ss(const float* p);
extern "C" void _mm_store_ss(float* p, __m128 a);
extern "C" void _mm_prefetch(const char* p, int i);
extern "C" __m128 _mm_sub_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_add_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_and_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_cmpnle_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_sub_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_add_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_cmpnle_ss(__m128 a, __m128 b);

extern const __m128 g_00000001416CEA60;   // 0x00000001416CEA60
extern __m128 g_0000000141D26B10;   // 0x0000000141D26B10
extern const __m128 g_00000001416CED80;   // 0x00000001416CED80
extern const __m128 g_00000001416CEDF0;   // 0x00000001416CEDF0

extern const __m128 g_00000001416CED70;   // 0x00000001416CED70

void sub_0000000140F16950(const float* pSrc, float* pDst, unsigned int nCount); // 0x0000000140F16950

// 0x0000000140F16C70
void sub_0000000140F16C70(const float* pSrc, float* pCos, float* pSin, unsigned int nCount)
{
    const __m128 vAbsMask = g_00000001416CEA60;
    const __m128 vB = g_0000000141D26B10;
    const __m128 vC = g_00000001416CED80;
    const __m128 vP = g_00000001416CEDF0;
    const __m128 vQuarter = g_00000001416CED70;

    const float* pIn = pSrc;
    float* pDst = pCos;
    float* pEnd = pDst + nCount;
    for (; pDst <= pEnd - 8; pDst += 8)
    {
        __m128 x0 = _mm_add_ps(vQuarter, _mm_load_ps(pIn));
        __m128 x1 = _mm_add_ps(vQuarter, _mm_load_ps(pIn + 4));
        _mm_prefetch((const char*)(pIn + 16), 1);
        pIn += 8;
        __m128 y0 = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(_mm_and_ps(x0, vAbsMask), vB), vC), x0);
        __m128 y1 = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(_mm_and_ps(x1, vAbsMask), vB), vC), x1);
        _mm_storeu_ps(pDst, _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_and_ps(y0, vAbsMask), y0), y0), vP), y0));
        _mm_storeu_ps(pDst + 4, _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_and_ps(y1, vAbsMask), y1), y1), vP), y1));
    }
    if (pDst <= pEnd - 4)
    {
        __m128 x = _mm_add_ps(vQuarter, _mm_load_ps(pIn));
        pIn += 4;
        __m128 y = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(_mm_and_ps(x, vAbsMask), vB), vC), x);
        _mm_storeu_ps(pDst, _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_and_ps(y, vAbsMask), y), y), vP), y));
        pDst += 4;
    }
    while (pDst < pEnd)
    {
        __m128 x = _mm_add_ps(_mm_load_ss(pIn), vQuarter);
        float* pOut = pDst;
        ++pIn;
        ++pDst;
        __m128 y = _mm_mul_ss(_mm_add_ss(_mm_mul_ss(_mm_and_ps(x, vAbsMask), vB), vC), x);
        _mm_store_ss(pOut, _mm_add_ss(_mm_mul_ss(_mm_sub_ss(_mm_mul_ss(_mm_and_ps(y, vAbsMask), y), y), vP), y));
    }
    sub_0000000140F16950(pSrc, pSin, nCount);
}
