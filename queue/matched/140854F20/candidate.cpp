extern "C" double fabs(double);
#pragma intrinsic(fabs)

struct Vector3_140854F20
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct Vector2_140854F20
{
    float x;
    float y;
};

inline float Abs_140854F20(float f)
{
    return (float)fabs(f);
}

inline float Sign_140854F20(float f)
{
    return f >= 0.0f ? 1.0f : -1.0f;
}

// Encodes a direction into two octahedral coordinates: projects it onto the octahedron and folds the lower half
// over the diagonals.
// 0x0000000140854F20
Vector2_140854F20 sub_0000000140854F20(const Vector3_140854F20* pDirection)
{
    float fScale = 1.0f / (Abs_140854F20(pDirection->x) + Abs_140854F20(pDirection->y) + Abs_140854F20(pDirection->z));
    float z = pDirection->z * fScale;
    float x = pDirection->x * fScale;
    float y = pDirection->y * fScale;
    float fU = z >= 0.0f ? x : (1.0f - Abs_140854F20(y)) * Sign_140854F20(x);
    float fV = z >= 0.0f ? y : (1.0f - Abs_140854F20(x)) * Sign_140854F20(y);
    Vector2_140854F20 tResult = { fU, fV };
    return tResult;
}
