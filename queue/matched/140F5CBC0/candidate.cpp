// Component-wise maximum of two 4-vectors.

typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" __m128 _mm_set_ss(float f);
extern "C" __m128 _mm_max_ss(__m128 a, __m128 b);
extern "C" float _mm_cvtss_f32(__m128 a);

struct Vector4
{
    float fX;   // 0x00
    float fY;   // 0x04
    float fZ;   // 0x08
    float fW;   // 0x0C

};

inline float MaxFloat(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

// 0x0000000140F5CBC0
Vector4 sub_0000000140F5CBC0(const Vector4& a, const Vector4& b)
{
    Vector4 tResult;
    tResult.fX = MaxFloat(a.fX, b.fX);
    tResult.fY = MaxFloat(a.fY, b.fY);
    tResult.fZ = MaxFloat(a.fZ, b.fZ);
    tResult.fW = MaxFloat(a.fW, b.fW);
    return tResult;
}
