struct Matrix_140D861B0
{
    float m[4][4];                      // 0x00
};
// The body is written here because the function below goes by the registers it leaves alone.
// Copies a 4 by 4 matrix, two rows at a time.
// 0x0000000140D861B0
static __declspec(noinline) void sub_0000000140D861B0(Matrix_140D861B0* pDest, const Matrix_140D861B0* pSource)
{
    for (int i = 0; i < 4; i += 2)
    {
        pDest->m[i][0] = pSource->m[i][0];
        pDest->m[i][1] = pSource->m[i][1];
        pDest->m[i][2] = pSource->m[i][2];
        pDest->m[i][3] = pSource->m[i][3];
        pDest->m[i + 1][0] = pSource->m[i + 1][0];
        pDest->m[i + 1][1] = pSource->m[i + 1][1];
        pDest->m[i + 1][2] = pSource->m[i + 1][2];
        pDest->m[i + 1][3] = pSource->m[i + 1][3];
    }
}
// Moves a transform by a vector that is given in the transform's own axes.
// 0x0000000140DB0930
void sub_0000000140DB0930(const float* v, const Matrix_140D861B0* pSource, Matrix_140D861B0* pDest)
{
    sub_0000000140D861B0(pDest, pSource);
    for (int k = 0; k < 3; ++k)
        pDest->m[3][k] = pSource->m[0][k] * v[0] + pSource->m[1][k] * v[1] + pSource->m[2][k] * v[2] + pSource->m[3][k];
}
