void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0

struct Row_140E571B0
{
    float f[4];
};

struct Matrix_140E571B0
{
    Row_140E571B0 rows[4];
};

// Builds the transpose of the matrix into the result.
// 0x0000000140E571B0
Matrix_140E571B0* sub_0000000140E571B0(const Matrix_140E571B0* pThis, Matrix_140E571B0* pResult)
{
    for (int i = 0; i < 4; ++i)
        sub_00000001402DCFB0(&pResult->rows[i]);
    for (int i = 0; i < 4; ++i)
    {
        pResult->rows[i].f[0] = pThis->rows[0].f[i];
        pResult->rows[i].f[1] = pThis->rows[1].f[i];
        pResult->rows[i].f[2] = pThis->rows[2].f[i];
        pResult->rows[i].f[3] = pThis->rows[3].f[i];
    }
    return pResult;
}
