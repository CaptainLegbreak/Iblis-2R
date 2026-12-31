// iblis: std:c++17
struct D2CollisionGrid { int nX; int nY; int nWidth; int nHeight; char unknown[0x10]; unsigned short* pCells; };
struct D2BoundingBoxStrc { int nLeft; int nBottom; int nRight; int nTop; };
// 0x00000001402633A0
unsigned short sub_00000001402633A0(D2CollisionGrid* pGrid, D2BoundingBoxStrc* pBounds, unsigned int nMask)
{
    int nTop = pBounds->nBottom - pGrid->nY;
    int nBottom = pBounds->nTop - pGrid->nY;
    unsigned int nRight = pBounds->nRight - pGrid->nX;
    int nLeft = pBounds->nLeft - pGrid->nX;
    unsigned short* pCell = pGrid->pCells + static_cast<__int64>(nTop * pGrid->nWidth) + nLeft;
    int nSkip = pGrid->nWidth - (nRight - nLeft + 1);
    unsigned short nResult = 0;
    if (nTop <= nBottom)
    {
        unsigned long long nRows = static_cast<unsigned int>(nBottom - nTop + 1);
        do
        {
            if (nLeft <= static_cast<int>(nRight))
            {
                unsigned long long nColumns = static_cast<unsigned int>(nRight - nLeft + 1);
                do { nResult |= *pCell++ & nMask; } while (--nColumns);
            }
            pCell += nSkip;
        } while (--nRows);
    }
    return nResult;
}
