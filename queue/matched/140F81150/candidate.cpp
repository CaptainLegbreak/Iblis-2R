union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" __m128 _mm_max_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_max_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_load_ps(const float* p);
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" __m128 _mm_load_ss(const float* p);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int nImm);
union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
};
extern "C" __m128i _mm_castps_si128(__m128 a);
extern "C" __m128 _mm_castsi128_ps(__m128i a);
extern "C" float _mm_cvtss_f32(__m128 tValue);

struct FloatSpan_140F81150
{
    float* pData;                   // 0x00
    int nStride;                    // 0x08
    int nCount;                     // 0x0C
};

// Returns the largest float in the span (four floats at a time, then one at a time).
// 0x0000000140F81150
float sub_0000000140F81150(FloatSpan_140F81150* pSpan)
{
    const float* p = pSpan->pData;
    unsigned int nBytes = pSpan->nCount ? pSpan->nCount * pSpan->nStride : 4;
    __m128 vMax = _mm_load_ss(p);
    vMax = _mm_shuffle_ps(vMax, vMax, 0);
    // The original copies the first accumulator in the integer domain (movdqa); the casts reproduce that copy.
    __m128 vMax2 = _mm_castsi128_ps(_mm_castps_si128(vMax));
    const char* pEnd = (const char*)p + nBytes;
    const char* pLast = pEnd - 0x20;
    for (; (const char*)p <= pLast; p += 8)
    {
        vMax = _mm_max_ps(vMax, _mm_load_ps(p));
        vMax2 = _mm_max_ps(vMax2, _mm_load_ps(p + 4));
    }
    pLast += 0x10;
    vMax = _mm_max_ps(vMax, vMax2);
    if ((const char*)p <= pLast)
    {
        vMax = _mm_max_ps(vMax, _mm_loadu_ps(p));
        p += 4;
    }
    vMax = _mm_max_ps(vMax, _mm_shuffle_ps(vMax, vMax, 0xB1));
    vMax = _mm_max_ps(vMax, _mm_shuffle_ps(vMax, vMax, 0x4E));
    for (; (const char*)p < pEnd; p++)
        vMax = _mm_max_ss(vMax, _mm_load_ss(p));
    return _mm_cvtss_f32(vMax);
}
