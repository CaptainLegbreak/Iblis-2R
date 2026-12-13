extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct sub_0000000140E41560_Cell
{
    char aData[0x44];
};

struct sub_0000000140E41560_Grid
{
    char pad0x000[0x35C];
    int nRows;                                      // 0x35C
    char pad0x360[8];
    int nColumns;                                   // 0x368
    char pad0x36C[0x5C];
    sub_0000000140E41560_Cell* pCells;              // 0x3C8
    sub_0000000140E41560_Cell* pCellsEnd;           // 0x3D0
    char pad0x3D8[0x28];
    void** pSlots;                                  // 0x400
    void** pSlotsEnd;                               // 0x408
};

// 0x0000000140E41560
void sub_0000000140E41560(sub_0000000140E41560_Grid* pGrid)
{
    long long nColumns = pGrid->nColumns;
    pGrid->pCellsEnd = pGrid->pCells + (nColumns + 1);
    pGrid->pSlotsEnd = pGrid->pSlots + (nColumns + 1);
    memset(pGrid->pSlots, 0, (long long)((pGrid->nRows + 1) * (int)nColumns) * sizeof(void*));
}
