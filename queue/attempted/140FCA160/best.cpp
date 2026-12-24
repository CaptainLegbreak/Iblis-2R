void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0

// A row of three floats; its default constructor is the empty out-of-line one at 0x1402DCFB0.
struct Vector3_140FCA160
{
    float x, y, z;

    Vector3_140FCA160()
    {
        sub_00000001402DCFB0(this);
    }
};

struct Matrix3_140FCA160
{
    Vector3_140FCA160 aRows[3];

    float& At(int nRow, int nColumn) { return (&aRows[nRow].x)[nColumn]; }
    const float& At(int nRow, int nColumn) const { return (&aRows[nRow].x)[nColumn]; }

    Matrix3_140FCA160 operator*(const Matrix3_140FCA160& tOther) const;
};

// The matrix product this * tOther.
// 0x0000000140FCA160
Matrix3_140FCA160 Matrix3_140FCA160::operator*(const Matrix3_140FCA160& tOther) const
{
    Matrix3_140FCA160 tResult;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            tResult.At(i, j) = tOther.At(0, j) * At(i, 0) + tOther.At(1, j) * At(i, 1) + tOther.At(2, j) * At(i, 2);
    return tResult;
}
