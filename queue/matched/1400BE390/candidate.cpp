struct Unit_14027D6D0;
struct Inventory;
struct Grid_1400E2B10;
struct Data_1400BE390
{
    char pad00[0x54];
    unsigned char nMode;            // 0x54
};
struct Info_1400BE390
{
    char pad00[0x1C];
    int n1C;                        // 0x1C
    char pad20[0xC0];
    void* pE0;                      // 0xE0
};
struct Link_1400BE390
{
    char pad00[0x78];
    Info_1400BE390* pInfo;          // 0x78
};
struct Unit
{
    int type;                       // 0x00
    int id;                         // 0x04
    char pad08[8];
    Data_1400BE390* pData;          // 0x10
    char pad18[0x70];
    Link_1400BE390* stats;            // 0x88
};

void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
inline int InMode(unsigned char n) { return n >= 11 && n <= 12; }
void sub_0000000140288930(Inventory* pInventory, Unit* pItem);   // 0x0000000140288930
void sub_00000001400E2B10(Grid_1400E2B10* pGrid, unsigned char nIndex);   // 0x00000001400E2B10
void sub_00000001400BD600(Unit* pItem, Unit* pUnit, int n3, int n4);   // 0x00000001400BD600
void sub_00000001402887C0(Inventory* pInventory, Unit* pItem);   // 0x00000001402887C0

// 0x00000001400BE390
void sub_00000001400BE390(Unit* pUnit, Unit* pItem, int nAction, unsigned char nBodyLoc)
{
    if (!pUnit || !pItem)
        return;
    Inventory* pInventory = (Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)pUnit);
    if (!pInventory)
        return;
    if (pItem->type == 4 && pItem->pData && InMode(pItem->pData->nMode))
        return;
    sub_0000000140288930(pInventory, pItem);
    sub_00000001400E2B10((Grid_1400E2B10*)pUnit, nBodyLoc);
    if (nAction == 1 && !(pItem->stats && pItem->stats->pInfo && pItem->stats->pInfo->n1C < 0 && pItem->stats->pInfo->pE0))
        sub_00000001400BD600(pItem, pUnit, 0, 1);
    sub_00000001402887C0(pInventory, pItem);
}
