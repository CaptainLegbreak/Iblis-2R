struct Record_140214DE0
{
    char pad000[0x11E];
    unsigned char nWidth;                   // 0x11E
    unsigned char nHeight;                  // 0x11F
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
struct Unit
{
    int dwUnitType;                         // 0x000
    int nClassId;                           // 0x004
    char pad008[0x1B5];
    unsigned char nVersion;                 // 0x1BD
};
struct Cell_140243820
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
struct Place_140243820
{
    char pad00[8];
    Cell_140243820 tCell;                   // 0x08
};
struct Grid_140243820
{
    unsigned char nWidth;                   // 0x00
    unsigned char nHeight;                  // 0x01
    char pad02[0x18 - 2];
};
struct Column_140243820
{
    unsigned char bTaken[16];               // 0x00
};

// The body of a function this one calls: the release was linked with it known, so its registers are known too.
// How well an item of nWidth by nHeight cells lies at a cell of a grid: the taken cells and walls around it, or -1 when it does not fit.
// 0x0000000140243510
static __declspec(noinline) int sub_0000000140243510(Cell_140243820 tCell, unsigned int nWidth, unsigned int nHeight, const Grid_140243820* pGrid, const Column_140243820* pColumns)
{
    if (!nWidth || !nHeight)
        return -1;
    if (tCell.nX >= pGrid->nWidth || tCell.nY >= pGrid->nHeight)
        return -1;
    if (static_cast<unsigned int>(pGrid->nWidth - tCell.nX) < nWidth || static_cast<unsigned int>(pGrid->nHeight - tCell.nY) < nHeight)
        return -1;
    for (unsigned int x = 0; x < nWidth; ++x)
    {
        for (unsigned int y = 0; y < nHeight; ++y)
        {
            if (pColumns[tCell.nX + x].bTaken[tCell.nY + y])
                return -1;
        }
    }
    int nScore = 0;
    if (tCell.nX)
    {
        for (unsigned int y = 0; y < nHeight; ++y)
            nScore += pColumns[tCell.nX - 1].bTaken[tCell.nY + y];
    }
    else
    {
        nScore += nHeight;
    }
    if (pGrid->nWidth - tCell.nX != nWidth)
    {
        for (unsigned int y = 0; y < nHeight; ++y)
            nScore += pColumns[tCell.nX + nWidth].bTaken[tCell.nY + y];
    }
    else
    {
        nScore += nHeight;
    }
    if (tCell.nY)
    {
        for (unsigned int x = 0; x < nWidth; ++x)
            nScore += pColumns[tCell.nX + x].bTaken[tCell.nY - 1];
    }
    else
    {
        nScore += nWidth;
    }
    if (pGrid->nHeight - tCell.nY != nHeight)
    {
        for (unsigned int x = 0; x < nWidth; ++x)
            nScore += pColumns[tCell.nX + x].bTaken[tCell.nY + nHeight];
    }
    else
    {
        nScore += nWidth;
    }
    return nScore;
}

inline Record_140214DE0* GetItemRecord(const Unit* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return nullptr;
    return sub_0000000140214DE0(pItem->nVersion, pItem->nClassId);
}
inline void GetItemSize(const Unit* pItem, unsigned char* pWidth, unsigned char* pHeight)
{
    if (!pItem || pItem->dwUnitType != 4)
        return;
    Record_140214DE0* pRecord = GetItemRecord(pItem);
    if (!pRecord)
        return;
    *pWidth = pRecord->nWidth;
    *pHeight = pRecord->nHeight;
}

// Finds the cell of a grid where an item fits best beside the others: from the end for a flat one, from the start for a higher one.
// 0x0000000140243820
bool sub_0000000140243820(const Unit* pItem, Place_140243820* pPlace, const Grid_140243820 tGrid, const Column_140243820* pItems)
{
    unsigned char nWidth = 0;
    unsigned char nHeight = 0;
    GetItemSize(pItem, &nWidth, &nHeight);
    const int nMost = nWidth * 2 + (nHeight << 1);
    int nBest = -1;
    if (nHeight == 1)
    {
        for (unsigned int nX = tGrid.nWidth; nX > 0; --nX)
        {
            for (unsigned int nY = tGrid.nHeight; nY > 0; --nY)
            {
                Cell_140243820 tCell;
                tCell.nX = static_cast<short>(nX - 1);
                tCell.nY = static_cast<short>(nY - 1);
                const int nScore = sub_0000000140243510(tCell, nWidth, nHeight, &tGrid, pItems);
                if (nScore > nBest)
                {
                    nBest = nScore;
                    Cell_140243820 tFound;
                    tFound.nX = static_cast<short>(nX - 1);
                    tFound.nY = static_cast<short>(nY - 1);
                    pPlace->tCell = tFound;
                    if (nScore == nMost)
                        return true;
                }
            }
        }
    }
    else
    {
        for (unsigned int nY = 0; nY < tGrid.nHeight; ++nY)
        {
            for (unsigned int nX = 0; nX < tGrid.nWidth; ++nX)
            {
                Cell_140243820 tCell;
                tCell.nX = static_cast<short>(nX);
                tCell.nY = static_cast<short>(nY);
                const int nScore = sub_0000000140243510(tCell, nWidth, nHeight, &tGrid, pItems);
                if (nScore > nBest)
                {
                    nBest = nScore;
                    Cell_140243820 tFound;
                    tFound.nX = static_cast<short>(nX);
                    tFound.nY = static_cast<short>(nY);
                    pPlace->tCell = tFound;
                    if (nScore == nMost)
                        return true;
                }
            }
        }
    }
    return nBest != -1;
}
