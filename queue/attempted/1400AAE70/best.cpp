struct Inventory;
struct D2UnitStrc;
struct Grid_1400CB4A0;
struct ItemLinks_1400AAE70
{
    Inventory* pInventory;                  // 0x00
};
struct ItemData_1400AAE70
{
    char pad00[0x18];
    unsigned int dwFlags;                   // 0x18
    char pad1C[0x54 - 0x1C];
    unsigned char nBodyLoc;                 // 0x54
    char pad55[0xA0 - 0x55];
    ItemLinks_1400AAE70 tLinks;              // 0xA0
};
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    ItemData_1400AAE70* pItemData;           // 0x010
    char pad018[0x88 - 0x18];
    void* pStatList;                        // 0x088
    char pad090[0x1BD - 0x90];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
void* GetPlayerData(Unit*);   // 0x0000000140236970
void sub_0000000140241A00(Inventory* pInventory, Unit* pItem);   // 0x0000000140241A00
unsigned char sub_000000014023CE30(D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x000000014023CE30
void sub_00000001400CB4A0(Grid_1400CB4A0* pGrid, unsigned char nIndex);   // 0x00000001400CB4A0
void sub_000000014023FAF0(Unit* pPlayer, Inventory* pInventory, Unit** ppItem, int nBodyLoc);   // 0x000000014023FAF0
void sub_000000014023DD50(Unit*);   // 0x000000014023DD50
Unit* sub_000000014023FBB0(Inventory* pInventory);   // 0x000000014023FBB0
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
struct Unit_140067700;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
void CUNIT_RemoveClientSideUnit(Unit_140067700** ppTable, int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
inline void RemoveClient(int nId, int nType) { CUNIT_RemoveClientSideUnit(reinterpret_cast<Unit_140067700**>(&g_0000000141DCF310[nType]), nId & 0x7F, nId, nType); }

inline ItemData_1400AAE70* ITEMS_GetData(Unit* pItem)
{
    return pItem && pItem->dwUnitType == 4 ? pItem->pItemData : nullptr;
}
inline unsigned char ITEMS_GetBodyLoc(Unit* pItem)
{
    ItemData_1400AAE70* pData = ITEMS_GetData(pItem);
    return pData ? pData->nBodyLoc : 0;
}
inline unsigned int ITEMS_CheckFlag(Unit* pItem, unsigned int nFlag)
{
    ItemData_1400AAE70* pData = ITEMS_GetData(pItem);
    return pData ? pData->dwFlags & nFlag : 0;
}
inline ItemLinks_1400AAE70* ITEMS_GetLinks(Unit* pItem)
{
    ItemData_1400AAE70* pData = ITEMS_GetData(pItem);
    if (!pData)
        return nullptr;
    return &pData->tLinks;
}

inline Inventory* GetInv(Unit* p) { ItemLinks_1400AAE70* q = ITEMS_GetLinks(p); return q ? q->pInventory : nullptr; }
inline Inventory* GetInv2(Unit* p) { ItemData_1400AAE70* d = ITEMS_GetData(p); if (!d) return nullptr; ItemLinks_1400AAE70* q = &d->tLinks; if (!q) return nullptr; return q->pInventory; }
inline int GetId(Unit* p) { return !p ? -1 : p->id; }
inline int GetType(Unit* p) { return !p ? 6 : p->dwUnitType; }
inline Unit* TakeOff_1400AAE70(Unit* pPlayer, Inventory* pInventory, Unit* pItem, int nBodyLoc)
{
    sub_000000014023FAF0(pPlayer, pInventory, &pItem, nBodyLoc);
    return pItem;
}
inline void TakeOff2(Unit* pPlayer, Inventory* pInventory, Unit*& pItem, int nBodyLoc)
{
    Unit* p = pItem;
    sub_000000014023FAF0(pPlayer, pInventory, &p, nBodyLoc);
    pItem = p;
}
inline Unit* Off(Unit* pPlayer, Inventory* pInventory, Unit* pItem, int nBodyLoc)
{
        sub_0000000140241A00(pInventory, pItem);
        sub_00000001400CB4A0(reinterpret_cast<Grid_1400CB4A0*>(pPlayer), sub_000000014023CE30(reinterpret_cast<D2UnitStrc*>(pPlayer), reinterpret_cast<D2UnitStrc*>(pItem)));
    sub_000000014023FAF0(pPlayer, pInventory, &pItem, nBodyLoc);
    return pItem;
}
inline Unit* Off2(Unit* pPlayer, Inventory* pInventory, Unit* pItem, int nBodyLoc)
{
    if (nBodyLoc == 4 || nBodyLoc == 5) return Off(pPlayer, pInventory, pItem, nBodyLoc); return pItem;
}
inline Unit* Body(Unit* pPlayer, Unit* pItemHome)
{
    Unit* pItem = pItemHome;
    Inventory* pInventory = static_cast<Inventory*>(GetPlayerData(pPlayer));
    const int nBodyLoc = ITEMS_GetBodyLoc(pItem);
    if (nBodyLoc == 4 || nBodyLoc == 5)
    {
        sub_0000000140241A00(pInventory, pItem);
        sub_00000001400CB4A0(reinterpret_cast<Grid_1400CB4A0*>(pPlayer), sub_000000014023CE30(reinterpret_cast<D2UnitStrc*>(pPlayer), reinterpret_cast<D2UnitStrc*>(pItem)));
        sub_000000014023FAF0(pPlayer, pInventory, &pItemHome, nBodyLoc);
        pItem = pItemHome;
    }
    if (pInventory && GetInv2(pItem) == pInventory)
    {
        sub_000000014023DD50(pItem);
        if (pPlayer)
        {
            if (pPlayer->dwUnitType == 0)
                sub_000000014023FBB0(static_cast<Inventory*>(GetPlayerData(pPlayer)));
            if (!ITEMS_CheckFlag(pItem, 0x100) && pItem->pStatList)
                sub_000000014020D2B0(pItem->nItemsTxtVersion, pItem->pStatList);
        }
    }
    return pItem;
}
// Takes an item off the player and out of the game: its place on the body, its bonuses, then the item.
// 0x00000001400AAE70
void sub_00000001400AAE70(Unit* pPlayer, Unit* pItem)
{
    pItem = Body(pPlayer, pItem);
    RemoveClient(!pItem ? -1 : pItem->id, !pItem ? 6 : pItem->dwUnitType);
}
