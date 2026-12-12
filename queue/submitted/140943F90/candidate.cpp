// Component-wise maximum of two 3-vectors.

typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" __m128 _mm_set_ss(float f);
extern "C" __m128 _mm_max_ss(__m128 a, __m128 b);
extern "C" float _mm_cvtss_f32(__m128 a);

struct Vector3
{
    float fX;   // 0x00
    float fY;   // 0x04
    float fZ;   // 0x08

};

inline float MaxFloat(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

// 0x0000000140943F90
Vector3 sub_0000000140943F90(const Vector3& a, const Vector3& b)
{
    Vector3 tResult;
    tResult.fX = MaxFloat(a.fX, b.fX);
    tResult.fY = MaxFloat(a.fY, b.fY);
    tResult.fZ = MaxFloat(a.fZ, b.fZ);
    return tResult;
}
