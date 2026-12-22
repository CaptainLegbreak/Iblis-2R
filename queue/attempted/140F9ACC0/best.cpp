#include <intrin.h>

struct Vec4_140F9ACC0
{
    float v[4];                             // 0x00

    float& operator[](int i) { return v[i]; }
    const float& operator[](int i) const { return v[i]; }
};

inline float Square(float f) { return f * f; }
inline float Dot(const Vec4_140F9ACC0& a, const Vec4_140F9ACC0& b)
{
    float fSum = 0.0f;
    for (unsigned int i = 0; i < 4; ++i)
        fSum = fSum + a[i] * b[i];
    return fSum;
}
inline float LengthSq(const Vec4_140F9ACC0& a)
{
    float fSum = 0.0f;
    for (int i = 0; i < 4; ++i)
        fSum += a[i] * a[i];
    return fSum;
}
inline Vec4_140F9ACC0 operator*(const Vec4_140F9ACC0& a, const float& f)
{
    Vec4_140F9ACC0 tResult;
    for (int i = 0; i < 4; ++i)
        tResult[i] = a[i] * f;
    return tResult;
}
inline unsigned int Bits(float f) { return _mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f))); }
inline bool IsInfinite(const float& f) { return Bits(f) == 0x7F800000 || Bits(f) == 0xFF800000; }
inline bool IsNan(const float& f) { return (Bits(f) & 0x7FFFFFFF) > 0x7F800000; }

inline bool IsFinite(float f) { return !IsInfinite(f) && !IsNan(f); }

// Reciprocal square root estimate refined by one Newton-Raphson step; zero and infinity skip the refinement term.
template<int I> inline int Lane(__m128i n) { return _mm_cvtsi128_si32(_mm_srli_si128(n, I * 4)); }
template<> inline int Lane<0>(__m128i n) { return _mm_cvtsi128_si32(n); }
inline float RSqrt_140F9ACC0(float fValue)
{
    __m128 v = _mm_set_ss(fValue);
    __m128 y = _mm_rsqrt_ss(v);
    __m128 tVyy = _mm_mul_ss(_mm_mul_ss(v, y), y);
    __m128 tHalfY = _mm_mul_ss(y, _mm_set_ss(0.5f));
    __m128 tMask = _mm_and_ps(_mm_cmpneq_ss(v, _mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000))), _mm_cmpneq_ss(v, _mm_setzero_ps()));
    __m128 r = _mm_sub_ss(_mm_set_ss(3.0f), _mm_and_ps(tMask, tVyy));
    return _mm_cvtss_f32(_mm_mul_ss(tHalfY, r));
}

// Normalizes the vector. One too short for that points along each axis it has a part in; a zero one gets 0.25 for every axis.
// 0x0000000140F9ACC0
Vec4_140F9ACC0 sub_0000000140F9ACC0(const Vec4_140F9ACC0& tValue)
{
    float fLengthSq = Dot(tValue, tValue);
    if (fLengthSq >= 9.9999998e-15f && IsFinite(fLengthSq))
    {
        return tValue * RSqrt_140F9ACC0(fLengthSq);
    }
    const __m128i nMask = _mm_andnot_si128(_mm_castps_si128(_mm_cmpeq_ps(_mm_set1_ps(0.0f), _mm_loadu_ps(tValue.v))), _mm_set1_epi32(-1));
    unsigned int nAny = nMask.m128i_i32[0];
    for (unsigned int i = 1; i < 4; ++i)
        nAny |= nMask.m128i_i32[i];
    const bool bAny = nAny != 0;
    if (bAny)
    {
        Vec4_140F9ACC0 tSigns;
        _mm_storeu_ps(tSigns.v, _mm_cvtepi32_ps(_mm_sub_epi32(_mm_setzero_si128(), nMask)));
        return sub_0000000140F9ACC0(tSigns);
    }
    return Vec4_140F9ACC0{ 0.25f, 0.25f, 0.25f, 0.25f };
}
