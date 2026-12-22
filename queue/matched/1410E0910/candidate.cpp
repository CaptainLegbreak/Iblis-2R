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


extern "C" __m128 _mm_sqrt_ss(__m128 tValue);

// Reciprocal square root estimate refined by one Newton-Raphson step; zero and infinity skip the refinement term.
inline float RSqrt_140ED5EC0(float fValue)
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
__declspec(noinline)
// 0x0000000140ED5EC0
static void sub_0000000140ED5EC0(float* pVector)
{
    float fLengthSq = 0.0f;
    for (int i = 0; i < 3; ++i)
        fLengthSq += pVector[i] * pVector[i];
    float fScale = RSqrt_140ED5EC0(fLengthSq);
    for (int i = 0; i < 3; ++i)
        pVector[i] *= fScale;
}


struct Vec3_1410E0910
{
    float v[3];                 // 0x00

    Vec3_1410E0910 operator-(const Vec3_1410E0910& tOther) const
    {
        Vec3_1410E0910 tResult;
        for (int i = 0; i < 3; ++i)
            tResult.v[i] = v[i] - tOther.v[i];
        return tResult;
    }

    Vec3_1410E0910 operator+(const Vec3_1410E0910& tOther) const
    {
        Vec3_1410E0910 tResult;
        for (int i = 0; i < 3; ++i)
            tResult.v[i] = v[i] + tOther.v[i];
        return tResult;
    }

    Vec3_1410E0910 operator*(float fScale) const
    {
        Vec3_1410E0910 tResult;
        for (int i = 0; i < 3; ++i)
            tResult.v[i] = v[i] * fScale;
        return tResult;
    }

    float Dot(const Vec3_1410E0910& tOther) const
    {
        float fSum = 0.0f;
        for (int i = 0; i < 3; ++i)
            fSum += v[i] * tOther.v[i];
        return fSum;
    }
};

struct Ray_1410E0910
{
    Vec3_1410E0910 tOrigin;     // 0x00
    Vec3_1410E0910 tDirection;  // 0x0C
};

struct Hit_1410E0910
{
    Vec3_1410E0910 tPoint;      // 0x00
    Vec3_1410E0910 tNormal;     // 0x0C
    float fDistance;            // 0x18
};

// Intersects the ray with the sphere; on a hit fills the nearer point, its normal and distance.
// 0x00000001410E0910
bool sub_00000001410E0910(const Ray_1410E0910* pRay, const Vec3_1410E0910* pCenter, float fRadius, Hit_1410E0910* pHit)
{
    Vec3_1410E0910 tToCenter = *pCenter - pRay->tOrigin;
    float fProjection = tToCenter.Dot(pRay->tDirection);
    float fDiscriminant = fProjection * fProjection - tToCenter.Dot(tToCenter) + fRadius * fRadius;
    if (fDiscriminant < 0.0f)
        return false;
    float fDistance = fProjection - _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fDiscriminant)));
    pHit->fDistance = fDistance;
    pHit->tPoint = pRay->tOrigin + pRay->tDirection * fDistance;
    Vec3_1410E0910 tNormal;
    tNormal = pHit->tPoint - *pCenter;
    sub_0000000140ED5EC0(tNormal.v);
    pHit->tNormal = tNormal;
    return true;
}
