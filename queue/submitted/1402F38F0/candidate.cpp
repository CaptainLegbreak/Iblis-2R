void sub_0000000140301530(char* pThis, long long nValue);   // 0x0000000140301530
struct Cell1402F38F0
{
    char data[8];
};
struct Grid1402F38F0
{
    char _unk0x00[0x20];
    Cell1402F38F0* pFirstCells;
    int* pFirstRows;
    char _unk0x30[0x40];
    Cell1402F38F0* pSecondCells;
    int* pSecondRows;
};
struct Owner1402F38F0
{
    char _unk0x00[0x18];
    Grid1402F38F0* pGrid;
};

// Clears cell (nX, nY) in both grids.
// 0x00000001402F38F0
void sub_00000001402F38F0(Owner1402F38F0* pOwner, int nX, int nY)
{
    Grid1402F38F0* pGrid = pOwner->pGrid;
    sub_0000000140301530(pGrid->pFirstCells[pGrid->pFirstRows[nY] + (long long)nX].data, 0);
    sub_0000000140301530(pGrid->pSecondCells[pGrid->pSecondRows[nY] + (long long)nX].data, 0);
}
