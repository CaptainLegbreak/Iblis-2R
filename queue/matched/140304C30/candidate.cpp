// Looks at the cell (nColumn, nRow) of the grid; for cell kinds 0x10 and 0x11 runs the shared handler with kind
// 0x19 or 0x18, marks the grid changed and returns 1. Other kinds give 0.
struct Cell_140304C30
{
    int nKind;              // 0x00
    int nValue;             // 0x04
};

struct Grid_140304C30
{
    unsigned int nFlags;            // 0x00
    char _unk0x04[0x1C];
    Cell_140304C30* pCells;         // 0x20
    int* pRowStarts;                // 0x28
};

struct Owner_140304C30
{
    char _unk0x00[0x18];
    Grid_140304C30* pGrid;          // 0x18
};

void sub_00000001402F3BA0(unsigned char nSlot, Owner_140304C30* pOwner, int nColumn, int nRow, int nKind, int nExtra, bool bFlag);   // 0x00000001402F3BA0

// 0x0000000140304C30
int sub_0000000140304C30(unsigned char nSlot, Owner_140304C30* pOwner, int nColumn, int nRow)
{
    Grid_140304C30* pGrid = pOwner->pGrid;
    switch (pGrid->pCells[pGrid->pRowStarts[nRow] + (long long)nColumn].nKind)
    {
    case 0x10:
        sub_00000001402F3BA0(nSlot, pOwner, nColumn, nRow, 0x19, -1, false);
        pGrid->nFlags |= 0x40;
        return 1;
    case 0x11:
        sub_00000001402F3BA0(nSlot, pOwner, nColumn, nRow, 0x18, -1, false);
        pGrid->nFlags |= 0x40;
        return 1;
    }
    return 0;
}
