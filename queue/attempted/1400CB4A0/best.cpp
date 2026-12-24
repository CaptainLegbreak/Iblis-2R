#include "D2Assert.h"

struct Grid_1400CB4A0;
int sub_00000001400C5DD0(Grid_1400CB4A0* pGrid, unsigned char nIndex);   // 0x00000001400C5DD0

struct Grid_1400CB4A0
{
    char unk0x00[0x78];
    unsigned char* pCells;                  // 0x78

    void ClearCell(long long nCell)
    {
        if (this && pCells)
            pCells[nCell] = 0;
    }
};

// Clears every other cell of the layout that slot nIndex (below 16) uses: 40, 32 or 16 cells by its kind.
// 0x00000001400CB4A0
void sub_00000001400CB4A0(Grid_1400CB4A0* pGrid, unsigned char nIndex)
{
    if (nIndex >= 16)
        return;
    switch (sub_00000001400C5DD0(pGrid, nIndex))
    {
    case 0:
        for (long long nCell = 0; nCell < 40; nCell += 2)
            pGrid->ClearCell(nCell);
        break;
    case 1:
        for (long long nCell = 0; nCell < 32; nCell += 2)
            pGrid->ClearCell(nCell);
        break;
    case 2:
        for (long long nCell = 0; nCell < 16; nCell += 2)
            pGrid->ClearCell(nCell);
        break;
    default:
        D2_ASSERT(false);
    }
}
