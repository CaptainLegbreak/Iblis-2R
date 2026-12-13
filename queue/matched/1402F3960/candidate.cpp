// Resets one cell in each of two grids: the first to 0, the second to 0x100.

void sub_0000000140301530(char* pThis, long long nValue);   // 0x0000000140301530

struct Cell_1402F3960
{
    char aData[0x8];
};

struct Grids_1402F3960
{
    char aUnk00[0x20];
    Cell_1402F3960* pFirstCells;            // 0x20
    int* pFirstRows;                        // 0x28
    char aUnk30[0x70 - 0x30];
    Cell_1402F3960* pSecondCells;           // 0x70
    int* pSecondRows;                       // 0x78
};

struct Owner_1402F3960
{
    char aUnk00[0x18];
    Grids_1402F3960* pGrids;                // 0x18
};

// 0x00000001402F3960
void sub_00000001402F3960(Owner_1402F3960* pThis, int nColumn, int nRow)
{
    Grids_1402F3960* pGrids = pThis->pGrids;
    sub_0000000140301530((pGrids->pFirstCells + pGrids->pFirstRows[nRow] + nColumn)->aData, 0);
    sub_0000000140301530((pGrids->pSecondCells + pGrids->pSecondRows[nRow] + nColumn)->aData, 0x100);
}
