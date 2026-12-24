// Checks a cell against the expected layer: true when the lookup reports no layer (-5), false when it reports
// another layer, otherwise true unless the cell's flag bit 10 is set.
struct Cell_1402BB130
{
    unsigned long long nLow : 10;
    unsigned long long bBlocked : 1;
    unsigned long long nRest : 53;
};

struct Grid_1402BB130
{
    char unk0x00[0x70];
    Cell_1402BB130* pCells;       // 0x70
    int* pRowStarts;              // 0x78
};

struct D2LevelContext
{
    char unk0x00[0x18];
    Grid_1402BB130* pGrid;        // 0x18
};

int sub_00000001402BB090(D2LevelContext* pContext, int nType, int nValue);   // 0x00000001402BB090

// 0x00000001402BB130
bool sub_00000001402BB130(D2LevelContext* pThis, int nColumn, int nRow, int nExpected, int nUnused, unsigned long long nPacked)
{
    const int nLayer = sub_00000001402BB090(pThis, (nPacked >> 20) & 0x3F, (unsigned char)(nPacked >> 8));
    if (nLayer != -5)
    {
        if (nLayer != nExpected)
            return false;
        const Grid_1402BB130* pGrid = pThis->pGrid;
        const bool bOpen = !(pGrid->pCells + pGrid->pRowStarts[nRow])[nColumn].bBlocked;
        if (!bOpen)
            return false;
    }
    return true;
}
