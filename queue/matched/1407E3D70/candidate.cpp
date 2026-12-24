extern "C" double fabs(double);
#pragma intrinsic(fabs)

struct Vector3_1407E3D70
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct Vector2_1407E3D70
{
    float x;
    float y;
};

inline float Abs_1407E3D70(float f)
{
    return (float)fabs(f);
}

inline float Sign_1407E3D70(float f)
{
    return f >= 0.0f ? 1.0f : -1.0f;
}

// Encodes a direction into two octahedral coordinates: projects it onto the octahedron and folds the lower half
// over the diagonals.
// 0x00000001407E3D70
Vector2_1407E3D70 sub_00000001407E3D70(const Vector3_1407E3D70* pDirection)
{
    float fScale = 1.0f / (Abs_1407E3D70(pDirection->x) + Abs_1407E3D70(pDirection->y) + Abs_1407E3D70(pDirection->z));
    float z = pDirection->z * fScale;
    float x = pDirection->x * fScale;
    float y = pDirection->y * fScale;
    float fU = z >= 0.0f ? x : (1.0f - Abs_1407E3D70(y)) * Sign_1407E3D70(x);
    float fV = z >= 0.0f ? y : (1.0f - Abs_1407E3D70(x)) * Sign_1407E3D70(y);
    Vector2_1407E3D70 tResult = { fU, fV };
    return tResult;
}
