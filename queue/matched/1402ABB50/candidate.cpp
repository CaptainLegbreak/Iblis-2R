// Resets one cell in each of two grids: the first to 0, the second to 0x100.

void sub_00000001402B8940(char* pThis, long long nValue);   // 0x00000001402B8940

struct Cell_1402ABB50
{
    char aData[0x8];
};

struct Grids_1402ABB50
{
    char aUnk00[0x20];
    Cell_1402ABB50* pFirstCells;            // 0x20
    int* pFirstRows;                        // 0x28
    char aUnk30[0x70 - 0x30];
    Cell_1402ABB50* pSecondCells;           // 0x70
    int* pSecondRows;                       // 0x78
};

struct Owner_1402ABB50
{
    char aUnk00[0x18];
    Grids_1402ABB50* pGrids;                // 0x18
};

// 0x00000001402ABB50
void sub_00000001402ABB50(Owner_1402ABB50* pThis, int nColumn, int nRow)
{
    Grids_1402ABB50* pGrids = pThis->pGrids;
    sub_00000001402B8940((pGrids->pFirstCells + pGrids->pFirstRows[nRow] + nColumn)->aData, 0);
    sub_00000001402B8940((pGrids->pSecondCells + pGrids->pSecondRows[nRow] + nColumn)->aData, 0x100);
}
