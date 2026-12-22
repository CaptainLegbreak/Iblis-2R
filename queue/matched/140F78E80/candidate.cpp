struct alignas(16) Row_140F78E80
{
    float x, y, z, w;
};
struct Half_140F78E80
{
    Row_140F78E80 aRows[2];
};
struct Matrix_140F78E80
{
    Half_140F78E80 aHalves[2];
};
struct KindInfo
{
    int nFlag;
    unsigned char pad4[28];
};
extern const KindInfo g_000000014165B15C[];   // 0x000000014165B15C

void sub_0000000140F78F80(const Matrix_140F78E80* pBase, const Matrix_140F78E80* pFirst, const Matrix_140F78E80* pSecond, Matrix_140F78E80* pOut);   // 0x0000000140F78F80
void sub_0000000140F79270(const Matrix_140F78E80* pBase, const Matrix_140F78E80* pFirst, const Matrix_140F78E80* pSecond, Matrix_140F78E80* pOut);   // 0x0000000140F79270
void sub_0000000140F79610(const Matrix_140F78E80* pBase, const Matrix_140F78E80* pFirst, const Matrix_140F78E80* pSecond, Matrix_140F78E80* pOut);   // 0x0000000140F79610

// Combines a base block of rows with a second one, each half of it repeated to fill four rows, in the way the format
// asks for; other formats give the base unchanged.
// non-original: the second block is copied whole from the middle of the source and its rows past the end are then
// overwritten; that gives the order of the original's stores.
// 0x0000000140F78E80
Matrix_140F78E80* sub_0000000140F78E80(Matrix_140F78E80* pOut, const Matrix_140F78E80* pBase, const Matrix_140F78E80* pFrom, int nFormat)
{
    Matrix_140F78E80 tFirst = *pFrom;
    tFirst.aHalves[1] = pFrom->aHalves[0];
    Matrix_140F78E80 tSecond = *(const Matrix_140F78E80*)&pFrom->aHalves[1];
    tSecond.aHalves[1] = pFrom->aHalves[1];
    *pOut = *pBase;
    const int nKind = g_000000014165B15C[nFormat].nFlag;
    if (nKind == 31 || nFormat == 36)
        sub_0000000140F78F80(pBase, &tFirst, &tSecond, pOut);
    else if (nKind == 25)
        sub_0000000140F79270(pBase, &tFirst, &tSecond, pOut);
    else if (nKind == 1)
        sub_0000000140F79610(pBase, &tFirst, &tSecond, pOut);
    return pOut;
}
