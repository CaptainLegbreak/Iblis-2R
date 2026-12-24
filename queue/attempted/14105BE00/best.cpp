// 0x000000014105BE00: a triangle prepared for barycentric tests: its unit normal, first corner, the two edges from
// it, and the edge dot products with the denominator d00*d11 - d01*d01.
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

inline float RSqrt_14105BE00(float fValue)
{
    __m128 v = _mm_set_ss(fValue);
    __m128 y = _mm_rsqrt_ss(v);
    __m128 tVyy = _mm_mul_ss(_mm_mul_ss(v, y), y);
    __m128 tHalfY = _mm_mul_ss(y, _mm_set_ss(0.5f));
    __m128 tMask = _mm_and_ps(_mm_cmpneq_ss(v, _mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000))), _mm_cmpneq_ss(v, _mm_setzero_ps()));
    __m128 r = _mm_sub_ss(_mm_set_ss(3.0f), _mm_and_ps(tMask, tVyy));
    return _mm_cvtss_f32(_mm_mul_ss(tHalfY, r));
}

struct Vec3_14105BE00
{
    float v[3];
    Vec3_14105BE00() {}
    Vec3_14105BE00(float x, float y, float z) { v[0] = x; v[1] = y; v[2] = z; }
};

inline Vec3_14105BE00 operator-(const Vec3_14105BE00& a, const Vec3_14105BE00& b)
{
    return Vec3_14105BE00(a.v[0] - b.v[0], a.v[1] - b.v[1], a.v[2] - b.v[2]);
}

inline float Dot(const Vec3_14105BE00& a, const Vec3_14105BE00& b)
{
    float s = 0.0f;
    for (int i = 0; i < 3; ++i)
        s += a.v[i] * b.v[i];
    return s;
}

struct Triangle_14105BE00
{
    Vec3_14105BE00 tNormal;     // 0x00
    Vec3_14105BE00 tOrigin;     // 0x0C
    Vec3_14105BE00 tEdge0;      // 0x18
    Vec3_14105BE00 tEdge1;      // 0x24
    float fDot00;               // 0x30
    float fDot01;               // 0x34
    float fDot11;               // 0x38
    float fDenominator;         // 0x3C
    Triangle_14105BE00(const Vec3_14105BE00& p0, const Vec3_14105BE00& p1, const Vec3_14105BE00& p2);
};

// 0x000000014105BE00
Triangle_14105BE00::Triangle_14105BE00(const Vec3_14105BE00& p0, const Vec3_14105BE00& p1, const Vec3_14105BE00& p2)
{
    tOrigin = p0;
    tEdge0 = p1 - p0;
    tEdge1 = p2 - p0;
    tNormal.v[0] = tEdge0.v[1] * tEdge1.v[2] - tEdge0.v[2] * tEdge1.v[1];
    tNormal.v[1] = tEdge0.v[2] * tEdge1.v[0] - tEdge0.v[0] * tEdge1.v[2];
    tNormal.v[2] = tEdge0.v[0] * tEdge1.v[1] - tEdge0.v[1] * tEdge1.v[0];
    float fLengthSq = Dot(tNormal, tNormal);
    if (fLengthSq > 1e-20f)
    {
        float fScale = RSqrt_14105BE00(fLengthSq);
        for (int i = 0; i < 3; ++i)
            tNormal.v[i] *= fScale;
    }
    fDot00 = Dot(tEdge0, tEdge0);
    fDot01 = Dot(tEdge0, tEdge1);
    fDot11 = Dot(tEdge1, tEdge1);
    fDenominator = fDot00 * fDot11 - fDot01 * fDot01;
}
