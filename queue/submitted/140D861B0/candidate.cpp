struct Matrix_140D861B0
{
    float m[4][4];                      // 0x00
};
// Copies a 4 by 4 matrix, two rows at a time.
// 0x0000000140D861B0
void sub_0000000140D861B0(Matrix_140D861B0* pDest, const Matrix_140D861B0* pSource)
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
