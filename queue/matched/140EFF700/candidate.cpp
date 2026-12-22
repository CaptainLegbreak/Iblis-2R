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

struct Matrix4_140EFF700
{
    float aRows[4][4];                      // 0x00

    Matrix3_140EFF700 GetRotation() const;
};

// Returns the upper left 3x3 part of the 4x4 matrix.
// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140EFF700(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// 0x0000000140EFF700
Matrix3_140EFF700 Matrix4_140EFF700::GetRotation() const
{
    DroppedBuffer_140EFF700(3);
    Matrix3_140EFF700 tResult;
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
            (&tResult.aRows[i].x)[j] = aRows[i][j];
    }
    return tResult;
}
