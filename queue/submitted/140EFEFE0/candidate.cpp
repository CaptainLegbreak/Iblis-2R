struct Vector3_140EFEFE0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08

    Vector3_140EFEFE0();   // 0x00000001403264A0
};

struct Matrix3_140EFEFE0
{
    Vector3_140EFEFE0 aRows[3];             // 0x00

    Matrix3_140EFEFE0 Transposed() const;
};

// Returns the transpose of the 3x3 matrix: row i of the result holds column i of this matrix.
// 0x0000000140EFEFE0
Matrix3_140EFEFE0 Matrix3_140EFEFE0::Transposed() const
{
    Matrix3_140EFEFE0 tResult;
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            (&tResult.aRows[i].x)[j] = (&aRows[j].x)[i];
        }
    }
    return tResult;
}
