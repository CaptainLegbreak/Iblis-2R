struct Vec3_140F06E00
{
    float x;
    float y;
    float z;
    float& operator[](int i) { return (&x)[i]; }
    float operator[](int i) const { return (&x)[i]; }
};

struct Matrix_140F06E00
{
    float m[4][4];

    Vec3_140F06E00 Row(int i) const { return *reinterpret_cast<const Vec3_140F06E00*>(m[i]); }
    Vec3_140F06E00 TransformPoint(const float* pV) const;
};

// 0x0000000140F06E00
Vec3_140F06E00 Matrix_140F06E00::TransformPoint(const float* pV) const
{
    const Vec3_140F06E00 vOrigin = Row(3);
    Vec3_140F06E00 result = vOrigin;
    for (int i = 0; i < 3; ++i)
    {
        Vec3_140F06E00 t;
        for (int j = 0; j < 3; ++j)
            t[j] = *pV * m[i][j];
        for (int j = 0; j < 3; ++j)
            result[j] += t[j];
        ++pV;
    }
    return result;
}
