struct Unit_140236970;
struct Inventory;
struct Grid_1400CB4A0;
struct Data_1400A71A0
{
    char pad00[0x54];
    unsigned char nMode;            // 0x54
};
struct Info_1400A71A0
{
    char pad00[0x1C];
    int n1C;                        // 0x1C
    char pad20[0x80];
    void* pE0;                      // 0xE0
};
struct Link_1400A71A0
{
    char pad00[0x78];
    Info_1400A71A0* pInfo;          // 0x78
};
struct Unit
{
    int type;                       // 0x00
    int id;                         // 0x04
    char pad08[8];
    Data_1400A71A0* pData;          // 0x10
    char pad18[0x70];
    Link_1400A71A0* stats;            // 0x88
};

void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
inline int InMode(unsigned char n) { return n >= 11 && n <= 12; }
void sub_0000000140241A00(Inventory* pInventory, Unit* pItem);   // 0x0000000140241A00
void sub_00000001400CB4A0(Grid_1400CB4A0* pGrid, unsigned char nIndex);   // 0x00000001400CB4A0
void sub_00000001400A6680(Unit* pItem, Unit* pUnit, int n3, int n4);   // 0x00000001400A6680
void sub_0000000140241890(Inventory* pInventory, Unit* pItem);   // 0x0000000140241890

// 0x00000001400A71A0
void sub_00000001400A71A0(Unit* pUnit, Unit* pItem, int nAction, unsigned char nBodyLoc)
{
    if (!pUnit || !pItem)
        return;
    Inventory* pInventory = (Inventory*)sub_0000000140236970((Unit_140236970*)pUnit);
    if (!pInventory)
        return;
    if (pItem->type == 4 && pItem->pData && InMode(pItem->pData->nMode))
        return;
    sub_0000000140241A00(pInventory, pItem);
    sub_00000001400CB4A0((Grid_1400CB4A0*)pUnit, nBodyLoc);
    if (nAction == 1 && !(pItem->stats && pItem->stats->pInfo && pItem->stats->pInfo->n1C < 0 && pItem->stats->pInfo->pE0))
        sub_00000001400A6680(pItem, pUnit, 0, 1);
    sub_0000000140241890(pInventory, pItem);
}
