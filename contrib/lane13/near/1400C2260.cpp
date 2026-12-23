struct Unit;
struct Inventory;
struct Unit_14027D6D0;
struct Grid_1400E2B10;
__declspec(noalias) void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
__declspec(noalias) void sub_0000000140288930(Inventory* pInventory, Unit* pItem);   // 0x0000000140288930
__declspec(noalias) unsigned char sub_0000000140283DD0(Unit* pPlayer, Unit* pItem);   // 0x0000000140283DD0
__declspec(noalias) void sub_00000001400E2B10(Grid_1400E2B10* pGrid, unsigned char nIndex);   // 0x00000001400E2B10
__declspec(noalias) void sub_0000000140286AB0(Unit* player, Inventory* inventory, Unit** output, unsigned slot);   // 0x0000000140286AB0
__declspec(noalias) void sub_0000000140284D40(Unit*);   // 0x0000000140284D40
__declspec(noalias) Unit* sub_0000000140286B70(Inventory*);   // 0x0000000140286B70
__declspec(noalias) void sub_0000000140252850(unsigned char tableIndex, void* stats);   // 0x0000000140252850
__declspec(noalias) void sub_000000014006EE70(int nUnitId, int nUnitType);   // 0x000000014006EE70

struct ItemNode_1400C2260
{
    Inventory* pOwner;                      // 0x00
};

struct ItemData_1400C2260
{
    char pad00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char pad1C[0x54 - 0x1C];
    unsigned char nBodyLoc;                 // 0x54
    char pad55[0xA0 - 0x55];
    ItemNode_1400C2260 tNode;               // 0xA0
};

struct Unit_1400C2260
{
    int dwUnitType;                         // 0x00
    char pad04[4];
    int dwUnitId;                           // 0x08
    char pad0C[4];
    ItemData_1400C2260* pItemData;          // 0x10
    char pad18[0x88 - 0x18];
    void* stats;                            // 0x88
    char pad90[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};

inline ItemData_1400C2260* ItemData_1400C2260_Get(Unit_1400C2260* pUnit)
{
    return pUnit && pUnit->dwUnitType == 4 ? pUnit->pItemData : nullptr;
}

inline unsigned char BodyLoc_1400C2260(Unit_1400C2260* pItem)
{
    ItemData_1400C2260* pData = ItemData_1400C2260_Get(pItem);
    return pData ? pData->nBodyLoc : 0;
}

inline ItemNode_1400C2260* Node_1400C2260(Unit_1400C2260* pItem)
{
    ItemData_1400C2260* pData = ItemData_1400C2260_Get(pItem);
    return pData ? &pData->tNode : nullptr;
}

inline unsigned int HasFlag_1400C2260(Unit_1400C2260* pItem, unsigned int nFlag)
{
    ItemData_1400C2260* pData = ItemData_1400C2260_Get(pItem);
    if (pData != 0) { auto t12_57 = pData->dwItemFlags & nFlag;
return t12_57; } else { return 0; }
}

// Takes an item off the player's body: hand slots go through the paired-slot swap first; an item still owned by
// this inventory is then unequipped, its stats unlinked unless it is flagged, and the client is told.
// 0x00000001400C2260
void sub_00000001400C2260(Unit_1400C2260* pPlayer, Unit* pItem)
{
    Inventory* pInventory = (Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)pPlayer);
    const unsigned char nBodyLoc = BodyLoc_1400C2260((Unit_1400C2260*)pItem);
    if ((unsigned int)(nBodyLoc - 4) <= 1)
    {
        sub_0000000140288930(pInventory, pItem);
        sub_00000001400E2B10((Grid_1400E2B10*)pPlayer, sub_0000000140283DD0((Unit*)pPlayer, pItem));
        sub_0000000140286AB0((Unit*)pPlayer, pInventory, &pItem, nBodyLoc);
    }
    Unit_1400C2260* const pUnit = (Unit_1400C2260*)pItem;
    if (pInventory)
    {
        ItemData_1400C2260* pData = ItemData_1400C2260_Get(pUnit);
        ItemNode_1400C2260* pNode;
        if (pData && (pNode = &pData->tNode) != nullptr && pNode->pOwner == pInventory)
        {
            sub_0000000140284D40((Unit*)pUnit);
            if (pPlayer)
            {
                if (pPlayer->dwUnitType == 0)
                    sub_0000000140286B70((Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)pPlayer));
                if (!HasFlag_1400C2260(pUnit, 0x100) && pUnit->stats)
                    sub_0000000140252850(pUnit->tableIndex, pUnit->stats);
            }
        }
    }
    auto t26_25 = pUnit->dwUnitId;
sub_000000014006EE70(pUnit ? t26_25 : -1, pUnit ? pUnit->dwUnitType : 6);
}
