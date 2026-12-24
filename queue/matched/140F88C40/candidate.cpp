struct Vector4_140F88C40
{
    float x, y, z, w;

    Vector4_140F88C40();   // 0x00000001402DCFB0
    // iblis: differs the registry has the folded empty constructor as void*(void*); here it is the vector's own constructor
};

struct Matrix4_140F88C40
{
    Vector4_140F88C40 aRows[4];

    Matrix4_140F88C40 operator*(float fScale) const;
};

// Returns the matrix with every element multiplied by the scale.
// 0x0000000140F88C40
Matrix4_140F88C40 Matrix4_140F88C40::operator*(float fScale) const
{
    Matrix4_140F88C40 tResult;
    for (int i = 0; i < 4; ++i)
    {
        tResult.aRows[i].x = fScale * aRows[i].x;
        tResult.aRows[i].y = fScale * aRows[i].y;
        tResult.aRows[i].z = fScale * aRows[i].z;
        tResult.aRows[i].w = fScale * aRows[i].w;
    }
    return tResult;
}
