union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    int m128i_i32[4];
};

extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_setzero_ps();
extern "C" __m128 _mm_rsqrt_ss(__m128 tValue);
extern "C" __m128 _mm_sub_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_and_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_cmpneq_ss(__m128 a, __m128 b);
extern "C" float _mm_cvtss_f32(__m128 tValue);
extern "C" __m128i _mm_cvtsi32_si128(int nValue);
extern "C" __m128 _mm_castsi128_ps(__m128i tValue);


// Reciprocal square root estimate refined by one Newton-Raphson step; zero and infinity skip the refinement term.
inline float RSqrt_140E51BF0(float fValue)
{
    __m128 v = _mm_set_ss(fValue);
    __m128 y = _mm_rsqrt_ss(v);
    __m128 tVyy = _mm_mul_ss(_mm_mul_ss(v, y), y);
    __m128 tHalfY = _mm_mul_ss(y, _mm_set_ss(0.5f));
    __m128 tMask = _mm_and_ps(_mm_cmpneq_ss(v, _mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000))), _mm_cmpneq_ss(v, _mm_setzero_ps()));
    __m128 r = _mm_sub_ss(_mm_set_ss(3.0f), _mm_and_ps(tMask, tVyy));
    return _mm_cvtss_f32(_mm_mul_ss(tHalfY, r));
}

// Normalizes the vector in place.
// 0x0000000140E51BF0
void sub_0000000140E51BF0(float* pVector)
{
    float fLengthSq = 0.0f;
    for (int i = 0; i < 3; ++i)
        fLengthSq += pVector[i] * pVector[i];
    float fScale = RSqrt_140E51BF0(fLengthSq);
    for (int i = 0; i < 3; ++i)
        pVector[i] *= fScale;
}
