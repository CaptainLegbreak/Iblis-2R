struct Vector3_1410D2E30
{
    float x, y, z;
};

struct Matrix_1410D2E30
{
    float m[4][4];

    Vector3_1410D2E30 TransformVector(const float* pVector) const;
};

// Rotates a direction by the upper 3x3 of the matrix (row vector times matrix, translation ignored).
// 0x00000001410D2E30
Vector3_1410D2E30 Matrix_1410D2E30::TransformVector(const float* pVector) const
{
    Vector3_1410D2E30 vResult;
    vResult.x = 0;
    vResult.y = 0;
    vResult.z = 0;
    for (int i = 0; i < 3; i++)
    {
        vResult.x += pVector[i] * m[i][0];
        vResult.y += m[i][1] * pVector[i];
        vResult.z += m[i][2] * pVector[i];
    }
    return vResult;
}
