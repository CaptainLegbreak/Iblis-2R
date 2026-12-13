struct Vector3_140EFF700
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08

    Vector3_140EFF700();   // 0x00000001403264A0
};

struct Matrix3_140EFF700
{
    Vector3_140EFF700 aRows[3];             // 0x00
};

struct Vector4_140EFF700
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
    float w;                                // 0x0C
};

struct Matrix34_140EFF700
{
    Vector4_140EFF700 aRows[3];             // 0x00

    Matrix3_140EFF700 GetRotation() const;
};

// Returns the 3x3 part of the matrix: the x, y and z of each of its three rows.
// 0x0000000140EFF700
Matrix3_140EFF700 Matrix34_140EFF700::GetRotation() const
{
    Matrix3_140EFF700 tResult;
    for (int i = 0; i < 3; ++i)
    {
        tResult.aRows[i].x = aRows[i].x;
        tResult.aRows[i].y = aRows[i].y;
        tResult.aRows[i].z = aRows[i].z;
    }
    return tResult;
}
