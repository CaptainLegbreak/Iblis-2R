void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0

struct Row_140EDB480
{
    float f[4];
};

struct Matrix_140EDB480
{
    Row_140EDB480 rows[4];
};

// Builds the transpose of the matrix into the result.
// 0x0000000140EDB480
Matrix_140EDB480* sub_0000000140EDB480(const Matrix_140EDB480* pThis, Matrix_140EDB480* pResult)
{
    for (int i = 0; i < 4; ++i)
        sub_00000001403264A0(&pResult->rows[i]);
    for (int i = 0; i < 4; ++i)
    {
        pResult->rows[i].f[0] = pThis->rows[0].f[i];
        pResult->rows[i].f[1] = pThis->rows[1].f[i];
        pResult->rows[i].f[2] = pThis->rows[2].f[i];
        pResult->rows[i].f[3] = pThis->rows[3].f[i];
    }
    return pResult;
}
