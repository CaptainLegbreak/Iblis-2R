#include <xmmintrin.h>

struct Vec3_140E880D0
{
    float v[3];

    Vec3_140E880D0() {}
    Vec3_140E880D0(float x, float y, float z)
    {
        v[0] = x;
        v[1] = y;
        v[2] = z;
    }
};

static __forceinline float Sqrt(float f)
{
    float r;
    _mm_store_ss(&r, _mm_sqrt_ss(_mm_set_ss(f)));
    return r;
}

static __forceinline float Length(const float* p)
{
    float f = 0.0f;
    for (int i = 0; i < 3; ++i)
        f += p[i] * p[i];
    return Sqrt(f);
}

struct Matrix_140E880D0
{
    float aRows[3][4];                    // 0x00

    Vec3_140E880D0 GetScale() const;
};

// The lengths of the matrix's three rows.
// 0x0000000140E880D0
Vec3_140E880D0 Matrix_140E880D0::GetScale() const
{
    return Vec3_140E880D0(Length(&aRows[0][0]), Length(&aRows[1][0]), Length(&aRows[2][0]));
}
