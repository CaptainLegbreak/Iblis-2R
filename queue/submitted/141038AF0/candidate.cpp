// Adds one value to every float in a range: eight at a time with SSE, then the rest one by one.
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" __m128 _mm_set_ps1(float fValue);
extern "C" __m128 _mm_load_ps(const float* pValues);
extern "C" __m128 _mm_loadu_ps(const float* pValues);
extern "C" __m128 _mm_add_ps(__m128 tLeft, __m128 tRight);
extern "C" float _mm_cvtss_f32(__m128 tValue);
extern "C" void _mm_storeu_ps(float* pValues, __m128 tValue);

// 0x0000000141038AF0
void sub_0000000141038AF0(float* pBegin, float* pEnd, float fValue)
{
    __m128 tValue = _mm_set_ps1(fValue);
    float* pStop = pEnd;
    pEnd -= 8;
    for (; pBegin <= pEnd; pBegin += 8)
    {
        __m128 tLow = _mm_add_ps(tValue, _mm_load_ps(pBegin));
        __m128 tHigh = _mm_add_ps(_mm_loadu_ps(pBegin + 4), tValue);
        _mm_storeu_ps(pBegin, tLow);
        _mm_storeu_ps(pBegin + 4, tHigh);
    }
    for (; pBegin < pStop; pBegin++)
        pBegin[0] += fValue;
}
