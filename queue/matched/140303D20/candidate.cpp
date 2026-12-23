// Checks a cell against the expected layer: true when the lookup reports no layer (-5), false when it reports
// another layer, otherwise true unless the cell's flag bit 10 is set.
struct Cell_140303D20
{
    unsigned long long nLow : 10;
    unsigned long long bBlocked : 1;
    unsigned long long nRest : 53;
};

struct Grid_140303D20
{
    char unk0x00[0x70];
    Cell_140303D20* pCells;       // 0x70
    int* pRowStarts;              // 0x78
};

struct D2LevelContext
{
    char unk0x00[0x18];
    Grid_140303D20* pGrid;        // 0x18
};

int sub_0000000140303C80(D2LevelContext* pContext, int nType, int nValue);   // 0x0000000140303C80

// 0x0000000140303D20
bool sub_0000000140303D20(D2LevelContext* pThis, int nColumn, int nRow, int nExpected, int nUnused, unsigned long long nPacked)
{
    const int nLayer = sub_0000000140303C80(pThis, (nPacked >> 20) & 0x3F, (unsigned char)(nPacked >> 8));
    if (nLayer != -5)
    {
        if (nLayer != nExpected)
            return false;
        const Grid_140303D20* pGrid = pThis->pGrid;
        const bool bOpen = !(pGrid->pCells + pGrid->pRowStarts[nRow])[nColumn].bBlocked;
        if (!bOpen)
            return false;
    }
    return true;
}
