// 0x00000001403FAA50  D2Common\src\Drlg\DrlgGrid.cpp
// Based on Iblis-Codex DRLGGRID_AlterGridFlag (1.14d 0x0067C4F0, inline there): applies the flag operation
// eOperation to the cell at (nX, nY). D2R's cells and flags are 64-bit, and the cell index is added as pointer offsets.

struct D2DrlgGridStrc
{
    char _unk0x00[0x18];
    long long* pCellsFlags;                          // +0x18
    int* pCellsRowOffsets;                           // +0x20
};

typedef void (*DrlgGridFlagOperation)(long long* pCell, long long nFlag);

extern DrlgGridFlagOperation g_000000014238A580[];   // 0x000000014238A580

// 0x00000001403FAA50
void DRLGGRID_AlterGridFlag(D2DrlgGridStrc* pGrid, int nX, int nY, long long nFlag, int eOperation)
{
    g_000000014238A580[eOperation](pGrid->pCellsFlags + pGrid->pCellsRowOffsets[nY] + nX, nFlag);
}
