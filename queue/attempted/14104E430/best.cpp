void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0

// A row of three floats; its default constructor is the empty out-of-line one at 0x1403264A0.
struct Vector3_14104E430
{
    float x, y, z;

    Vector3_14104E430()
    {
        sub_00000001403264A0(this);
    }
};

struct Matrix3_14104E430
{
    Vector3_14104E430 aRows[3];

    float& At(int nRow, int nColumn) { return (&aRows[nRow].x)[nColumn]; }
    const float& At(int nRow, int nColumn) const { return (&aRows[nRow].x)[nColumn]; }

    Matrix3_14104E430 operator*(const Matrix3_14104E430& tOther) const;
};

// The matrix product this * tOther.
// 0x000000014104E430
Matrix3_14104E430 Matrix3_14104E430::operator*(const Matrix3_14104E430& tOther) const
{
    Matrix3_14104E430 tResult;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            tResult.At(i, j) = tOther.At(0, j) * At(i, 0) + tOther.At(1, j) * At(i, 1) + tOther.At(2, j) * At(i, 2);
    return tResult;
}
