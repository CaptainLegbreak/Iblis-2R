// iblis: std:c++17
struct D2CollisionGrid
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;
    char unknown[0x10];
    unsigned short* pCells;
};
struct D2BoundingBoxStrc
{
    int nLeft;
    int nTop;
    int nRight;
    int nBottom;
};
// 0x00000001402633A0
unsigned short sub_00000001402633A0(D2CollisionGrid* pGrid, D2BoundingBoxStrc* pBounds, int nMask)
{
    const int nTop = pBounds->nTop - pGrid->nY;
    const int& nBottom = pBounds->nBottom - pGrid->nY;
    const int& nRight = pBounds->nRight - pGrid->nX;
    const int& nLeft = pBounds->nLeft - pGrid->nX;
    unsigned short* pCell = pGrid->pCells + static_cast<__int64>(pGrid->nWidth * nTop) + nLeft;
    unsigned short nResult = 0;
    const int& nSkip = pGrid->nWidth - (nRight - nLeft + 1);
    if (nTop <= nBottom)
    {
        const long long nStep = nSkip * static_cast<long long>(sizeof(unsigned short));

        unsigned long long nRows = static_cast<unsigned int>(nBottom - nTop) + 1;
        do
        {
            if (nLeft <= nRight)
            {
                unsigned long long nColumns = static_cast<unsigned int>(nRight - nLeft) + 1;
                do
                {
                    nResult |= *pCell++ & nMask;
                } while (--nColumns);
            }
            pCell = (unsigned short*)((char*)pCell + nStep);
        } while (--nRows);
    }
    return nResult;
}
