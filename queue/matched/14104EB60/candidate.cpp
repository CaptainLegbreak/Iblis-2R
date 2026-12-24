struct Vec3_14104EB60
{
    float x;
    float y;
    float z;
    float& operator[](int i) { return (&x)[i]; }
    float operator[](int i) const { return (&x)[i]; }
};

struct Matrix_14104EB60
{
    float m[4][4];

    Vec3_14104EB60 TransformVector(const float* pV) const;
};

// Turns a direction by the matrix (its origin row is left out).
// 0x000000014104EB60
Vec3_14104EB60 Matrix_14104EB60::TransformVector(const float* pV) const
{
    Vec3_14104EB60 result = { 0.0f, 0.0f, 0.0f };
    for (int i = 0; i < 3; ++i)
    {
        Vec3_14104EB60 t;
        for (int j = 0; j < 3; ++j)
            t[j] = *pV * m[i][j];
        for (int j = 0; j < 3; ++j)
            result[j] += t[j];
        ++pV;
    }
    return result;
}
