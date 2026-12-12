struct CellPair_1402A8B00
{
    unsigned short nX;
    unsigned short nY;
};

struct Grid_1402A8B00
{
    char pad0[0x2];
    unsigned short nX;      // 0x02
    char pad4[0x6 - 0x4];
    unsigned short nY;      // 0x06
    char pad8[0x30 - 0x8];
    int nState;             // 0x30
    char pad34[0xC8 - 0x34];
    int nId;                // 0xC8
};

struct Event_1402A8B00
{
    char pad0[0x4];
    int nId;                // 0x04
    char pad8[0x38 - 0x8];
    Grid_1402A8B00* pGrid;  // 0x38
};

void sub_00000001402D5790(Grid_1402A8B00* pGrid, CellPair_1402A8B00 tCell);   // 0x00000001402D5790

// 0x00000001402A8B00
int sub_00000001402A8B00(Event_1402A8B00* pEvent)
{
    Grid_1402A8B00* pGrid = pEvent->pGrid;
    pGrid->nState = 0;
    int* pId = &pGrid->nId;
    *pId = pEvent->nId;
    CellPair_1402A8B00 tCell;
    tCell.nX = pGrid->nX;
    tCell.nY = pGrid->nY;
    sub_00000001402D5790(pGrid, tCell);
    return 1;
}
