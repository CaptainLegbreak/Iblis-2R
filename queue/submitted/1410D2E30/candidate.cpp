struct Vec3_1410D2E30
{
    float x;
    float y;
    float z;
    float& operator[](int i) { return (&x)[i]; }
    float operator[](int i) const { return (&x)[i]; }
};

struct Matrix_1410D2E30
{
    float m[4][4];

    Vec3_1410D2E30 TransformVector(const float* pV) const;
};

// Turns a direction by the matrix (its origin row is left out).
// 0x00000001410D2E30
Vec3_1410D2E30 Matrix_1410D2E30::TransformVector(const float* pV) const
{
    Vec3_1410D2E30 result = { 0.0f, 0.0f, 0.0f };
    for (int i = 0; i < 3; ++i)
    {
        Vec3_1410D2E30 t;
        for (int j = 0; j < 3; ++j)
            t[j] = *pV * m[i][j];
        for (int j = 0; j < 3; ++j)
            result[j] += t[j];
        ++pV;
    }
    return result;
}
