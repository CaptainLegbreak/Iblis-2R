void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0

// A row of three floats; its default constructor is the empty out-of-line one at 0x1402DCFB0.
struct Vector4_140E7B300
{
    float x, y, z, w;

    Vector4_140E7B300()
    {
        sub_00000001402DCFB0(this);
    }
};

struct Matrix4_140E7B300
{
    Vector4_140E7B300 aRows[4];

    float& At(int nRow, int nColumn) { return (&aRows[nRow].x)[nColumn]; }
    const float& At(int nRow, int nColumn) const { return (&aRows[nRow].x)[nColumn]; }

    Matrix4_140E7B300 operator*(const Matrix4_140E7B300& tOther) const;
};

// The matrix product this * tOther.
// 0x0000000140E7B300
Matrix4_140E7B300 Matrix4_140E7B300::operator*(const Matrix4_140E7B300& tOther) const
{
    Matrix4_140E7B300 tResult;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            tResult.At(i, j) = tOther.At(0, j) * At(i, 0) + tOther.At(1, j) * At(i, 1) + tOther.At(2, j) * At(i, 2) + tOther.At(3, j) * At(i, 3);
    return tResult;
}
