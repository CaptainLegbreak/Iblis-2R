struct Unk1402F39D0Cell
{
    unsigned __int64 nUnused0 : 10;
    unsigned __int64 bBlocked : 1;          // bit 10
    unsigned __int64 nUnused11 : 53;
};

struct Unk1402F39D0Grid
{
    char unk0x00[0x70];
    Unk1402F39D0Cell* pCells;               // 0x70
    int* pRowStart;                         // 0x78
};

struct Unk1402F39D0
{
    char unk0x00[0x18];
    Unk1402F39D0Grid* pGrid;                // 0x18
};

// 0x00000001402F39D0
bool sub_00000001402F39D0(Unk1402F39D0* pThis, int nX, int nY)
{
    Unk1402F39D0Grid* pGrid = pThis->pGrid;
    return !pGrid->pCells[pGrid->pRowStart[nY] + (__int64)nX].bBlocked;
}
