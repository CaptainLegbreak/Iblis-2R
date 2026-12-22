// 0x0000000140F09E70  returns the quaternion scaled to unit length, using the SSE reciprocal square root estimate
// refined by one Newton step (a zero or infinite length leaves the estimate unrefined).

#include <emmintrin.h>

static inline float Mul_140F09E70(float fLeft, float fRight)
{
    return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(fLeft), _mm_set_ss(fRight)));
}

static inline float ReciprocalSqrt_140F09E70(float fValue)
{
    __m128 vValue = _mm_set_ss(fValue);
    __m128 vEstimate = _mm_rsqrt_ss(vValue);
    __m128 vInfMask = _mm_cmpneq_ss(vValue, _mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000)));
    __m128 vZeroMask = _mm_cmpneq_ss(vValue, _mm_setzero_ps());
    __m128 vSquare = _mm_mul_ss(_mm_mul_ss(vValue, vEstimate), vEstimate);
    __m128 vHalf = _mm_mul_ss(vEstimate, _mm_set_ss(0.5f));
    __m128 vMasked = _mm_and_ps(_mm_and_ps(vInfMask, vZeroMask), vSquare);
    return _mm_cvtss_f32(_mm_mul_ss(vHalf, _mm_sub_ss(_mm_set_ss(3.0f), vMasked)));
}

struct Quat_140F09E70
{
    float x, y, z, w;

    Quat_140F09E70& sub_0000000140F09E70(Quat_140F09E70& tResult) const;
};

// 0x0000000140F09E70
Quat_140F09E70& Quat_140F09E70::sub_0000000140F09E70(Quat_140F09E70& tResult) const
{

    float fY = y;
    float fZ = z;
    float fW = w;
    float fScale = ReciprocalSqrt_140F09E70((x) * (x) + fY * fY + fZ * fZ + fW * fW);
    return [&]() -> Quat_140F09E70&
    {
        tResult.x = (x) * fScale;
        tResult.y = fY * fScale;
        tResult.z = fZ * fScale;
        tResult.w = fW * fScale;
        return tResult;
    }();
}
