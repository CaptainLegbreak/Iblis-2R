#include <xmmintrin.h>

struct Vector3
{
    float fX;   // 0x00
    float fY;   // 0x04
    float fZ;   // 0x08
};

inline float MinFloat(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
inline float MaxFloat(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

struct Corner_141066890 : Vector3
{
    Corner_141066890();   // 0x00000001403264A0
    // iblis: differs an empty constructor, folded with every function that returns its argument
};

inline Vector3 Min(const Vector3& a, const Vector3& b)
{
    Vector3 tResult;
    tResult.fX = MinFloat(a.fX, b.fX);
    tResult.fY = MinFloat(a.fY, b.fY);
    tResult.fZ = MinFloat(a.fZ, b.fZ);
    return tResult;
}
inline Vector3 Max(const Vector3& a, const Vector3& b)
{
    Vector3 tResult;
    tResult.fX = MaxFloat(a.fX, b.fX);
    tResult.fY = MaxFloat(a.fY, b.fY);
    tResult.fZ = MaxFloat(a.fZ, b.fZ);
    return tResult;
}
inline Vector3 operator*(const Vector3& a, const Vector3& b)
{
    Vector3 tResult;
    tResult.fX = a.fX * b.fX;
    tResult.fY = a.fY * b.fY;
    tResult.fZ = a.fZ * b.fZ;
    return tResult;
}

struct Box_141066890
{
    Vector3 tMin;                          // 0x00
    Vector3 tMax;                          // 0x0C

    Box_141066890& Scale(const Vector3& tScale);
};


// Scales both corners and puts them back in order (a negative scale swaps them).
// 0x0000000141066890
Box_141066890& Box_141066890::Scale(const Vector3& tScale)
{
    Corner_141066890 a[2];
    static_cast<Vector3&>(a[0]) = tMin * tScale;
    static_cast<Vector3&>(a[1]) = tMax * tScale;
    const Vector3 tMaximum = Max(a[0], a[1]);
    const Vector3 tMinimum = Min(a[0], a[1]);
    tMin = tMinimum;
    tMax = tMaximum;
    return *this;
}
