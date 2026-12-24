struct Vec3_140E82AD0
{
    float x;
    float y;
    float z;
    float& operator[](int i) { return (&x)[i]; }
    float operator[](int i) const { return (&x)[i]; }
};

struct Matrix_140E82AD0
{
    float m[4][4];

    Vec3_140E82AD0 Row(int i) const { return *reinterpret_cast<const Vec3_140E82AD0*>(m[i]); }
    Vec3_140E82AD0 TransformPoint(const float* pV) const;
};

// 0x0000000140E82AD0
Vec3_140E82AD0 Matrix_140E82AD0::TransformPoint(const float* pV) const
{
    const Vec3_140E82AD0 vOrigin = Row(3);
    Vec3_140E82AD0 result = vOrigin;
    for (int i = 0; i < 3; ++i)
    {
        Vec3_140E82AD0 t;
        for (int j = 0; j < 3; ++j)
            t[j] = *pV * m[i][j];
        for (int j = 0; j < 3; ++j)
            result[j] += t[j];
        ++pV;
    }
    return result;
}
