struct sub_0000000140967A70_Position
{
    int nX;                                         // 0x00
    int nY;                                         // 0x04
};

struct Table_140967080
{
    char pad0x000[0x148];
    int nX;                                         // 0x148
    int nY;                                         // 0x14C
};

void sub_0000000140967140(Table_140967080* pTable, int nKey, int nIndex);   // 0x0000000140967140

// 0x0000000140967A70
int sub_0000000140967A70(sub_0000000140967A70_Position* pPosition, Table_140967080* pUnit)
{
    int nX = pPosition->nX << 2;
    int nY = pPosition->nY << 2;
    sub_0000000140967140(pUnit, nX >> 8, nY >> 8);
    pUnit->nY = nY;
    pUnit->nX = nX;
    return 0;
}
