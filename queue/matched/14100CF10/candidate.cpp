struct Vector4_14100CF10
{
    float x, y, z, w;

    Vector4_14100CF10();   // 0x00000001403264A0
    // iblis: differs the registry has the folded empty constructor as void*(void*); here it is the vector's own constructor
};

struct Matrix4_14100CF10
{
    Vector4_14100CF10 aRows[4];

    Matrix4_14100CF10 operator*(float fScale) const;
};

// Returns the matrix with every element multiplied by the scale.
// 0x000000014100CF10
Matrix4_14100CF10 Matrix4_14100CF10::operator*(float fScale) const
{
    Matrix4_14100CF10 tResult;
    for (int i = 0; i < 4; ++i)
    {
        tResult.aRows[i].x = fScale * aRows[i].x;
        tResult.aRows[i].y = fScale * aRows[i].y;
        tResult.aRows[i].z = fScale * aRows[i].z;
        tResult.aRows[i].w = fScale * aRows[i].w;
    }
    return tResult;
}
