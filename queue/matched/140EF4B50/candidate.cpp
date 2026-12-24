struct alignas(16) Row_140EF4B50
{
    float x, y, z, w;
};
struct Half_140EF4B50
{
    Row_140EF4B50 aRows[2];
};
struct Matrix_140EF4B50
{
    Half_140EF4B50 aHalves[2];
};
struct KindInfo
{
    int nFlag;
    unsigned char pad4[28];
};
extern const KindInfo g_00000001415793BC[];   // 0x00000001415793BC

void sub_0000000140EF4C50(const Matrix_140EF4B50* pBase, const Matrix_140EF4B50* pFirst, const Matrix_140EF4B50* pSecond, Matrix_140EF4B50* pOut);   // 0x0000000140EF4C50
void sub_0000000140EF4F40(const Matrix_140EF4B50* pBase, const Matrix_140EF4B50* pFirst, const Matrix_140EF4B50* pSecond, Matrix_140EF4B50* pOut);   // 0x0000000140EF4F40
void sub_0000000140EF52E0(const Matrix_140EF4B50* pBase, const Matrix_140EF4B50* pFirst, const Matrix_140EF4B50* pSecond, Matrix_140EF4B50* pOut);   // 0x0000000140EF52E0

// Combines a base block of rows with a second one, each half of it repeated to fill four rows, in the way the format
// asks for; other formats give the base unchanged.
// non-original: the second block is copied whole from the middle of the source and its rows past the end are then
// overwritten; that gives the order of the original's stores.
// 0x0000000140EF4B50
Matrix_140EF4B50* sub_0000000140EF4B50(Matrix_140EF4B50* pOut, const Matrix_140EF4B50* pBase, const Matrix_140EF4B50* pFrom, int nFormat)
{
    Matrix_140EF4B50 tFirst = *pFrom;
    tFirst.aHalves[1] = pFrom->aHalves[0];
    Matrix_140EF4B50 tSecond = *(const Matrix_140EF4B50*)&pFrom->aHalves[1];
    tSecond.aHalves[1] = pFrom->aHalves[1];
    *pOut = *pBase;
    const int nKind = g_00000001415793BC[nFormat].nFlag;
    if (nKind == 31 || nFormat == 36)
        sub_0000000140EF4C50(pBase, &tFirst, &tSecond, pOut);
    else if (nKind == 25)
        sub_0000000140EF4F40(pBase, &tFirst, &tSecond, pOut);
    else if (nKind == 1)
        sub_0000000140EF52E0(pBase, &tFirst, &tSecond, pOut);
    return pOut;
}
