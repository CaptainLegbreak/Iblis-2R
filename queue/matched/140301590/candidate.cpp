// Applies one mask to every 64-bit cell of a bit grid, row by row.
struct Grid_0000000140301590
{
    char _unk0x00[0x8];
    int nColumns;                       // 0x08
    int nRows;                          // 0x0C
    char _unk0x10[0x8];
    unsigned __int64* pCells;           // 0x18
    int* pRowStarts;                    // 0x20
};

void sub_0000000140301540(unsigned __int64* pValue, unsigned __int64 nMask);   // 0x0000000140301540

// 0x0000000140301590
void sub_0000000140301590(Grid_0000000140301590* pGrid, unsigned __int64 nMask)
{
    for (int nRow = 0; nRow < pGrid->nRows; ++nRow)
    {
        unsigned __int64* pCell = &pGrid->pCells[pGrid->pRowStarts[nRow]];
        for (int nColumn = 0; nColumn < pGrid->nColumns; ++nColumn)
        {
            sub_0000000140301540(pCell, nMask);
            ++pCell;
        }
    }
}
