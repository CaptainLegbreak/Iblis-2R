// Looks at the cell (nColumn, nRow) of the grid; for cell kinds 0x10 and 0x11 runs the shared handler with kind
// 0x19 or 0x18, marks the grid changed and returns 1. Other kinds give 0.
struct Cell_1402BC040
{
    int nKind;              // 0x00
    int nValue;             // 0x04
};

struct Grid_1402BC040
{
    unsigned int nFlags;            // 0x00
    char _unk0x04[0x1C];
    Cell_1402BC040* pCells;         // 0x20
    int* pRowStarts;                // 0x28
};

struct Owner_1402BC040
{
    char _unk0x00[0x18];
    Grid_1402BC040* pGrid;          // 0x18
};

void sub_00000001402ABD90(unsigned char nSlot, Owner_1402BC040* pOwner, int nColumn, int nRow, int nKind, int nExtra, bool bFlag);   // 0x00000001402ABD90

// 0x00000001402BC040
int sub_00000001402BC040(unsigned char nSlot, Owner_1402BC040* pOwner, int nColumn, int nRow)
{
    Grid_1402BC040* pGrid = pOwner->pGrid;
    switch (pGrid->pCells[pGrid->pRowStarts[nRow] + (long long)nColumn].nKind)
    {
    case 0x10:
        sub_00000001402ABD90(nSlot, pOwner, nColumn, nRow, 0x19, -1, false);
        pGrid->nFlags |= 0x40;
        return 1;
    case 0x11:
        sub_00000001402ABD90(nSlot, pOwner, nColumn, nRow, 0x18, -1, false);
        pGrid->nFlags |= 0x40;
        return 1;
    }
    return 0;
}
