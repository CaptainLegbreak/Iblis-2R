// Iblis-Codex: D2GAME_UpdatePlayerVitals (Source/D2Game/ITEMS/ItemMode.cpp).
struct Unit;
struct D2GameStrc;
struct D2UnitStrc;
struct ItemExtra
{
    char aPad00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};
struct ItemData
{
    char aPad00[0xA0];
    ItemExtra tExtra;                       // 0xA0
};
struct StatListParent
{
    char aPad00[0x1C];
    int nFlags;                             // 0x1C
    char aPad20[0xC0];
    D2UnitStrc* pOwner;                     // 0xE0
};
struct StatList
{
    char aPad00[0x1C];
    unsigned int flags;                   // 0x1C
    char aPad20[0x58];
    StatListParent* pParent;                // 0x78
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char aPad004[0xC];
    ItemData* pItemData;                    // 0x010
    char aPad018[0x70];
    StatList* stats;                        // 0x088
    char aPad090[0x12D];
    unsigned char nVersion;                 // 0x1BD
};
struct Inventory
{
    int signature;                          // 0x00
    char aPad04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
};
struct Vitals_1402D1C20
{
    int nLife;                              // 0x00
    int nMaxLife;                           // 0x04
    int nMana;                              // 0x08
    int nMaxMana;                           // 0x0C
    int nStamina;                           // 0x10
    int nMaxStamina;                        // 0x14
    int nRightSkillId;                      // 0x18
    int nLeftSkillId;                       // 0x1C
    int nRightValue;                        // 0x20
    int nLeftValue;                         // 0x24
};
struct RefreshState : Vitals_1402D1C20
{
    char aPad28[0x58];
    unsigned char n80;                      // 0x80

    RefreshState() { n80 = 0; }
};

void* sub_0000000140236970(Unit* pUnitArg);   // 0x0000000140236970
void sub_00000001402D1C20(D2UnitStrc* pUnit, Vitals_1402D1C20* pOut);   // 0x00000001402D1C20
void sub_00000001402D1E60(D2UnitStrc* pUnit, Vitals_1402D1C20* pState);   // 0x00000001402D1E60
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
void STATLIST_MergeStatLists(D2UnitStrc* pTarget, D2UnitStrc* pUnit, int bType);   // 0x000000014020EEF0

__forceinline D2UnitStrc* INVENTORY_GetFirstItem(Inventory* pInventory)
{
    if (!pInventory || pInventory->signature != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}
__forceinline ItemExtra* ITEMS_GetExtraData(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return &pItem->pItemData->tExtra;
    return nullptr;
}
__forceinline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    ItemExtra* const pExtra = ITEMS_GetExtraData(pItem);
    return pExtra ? pExtra->pNextItem : nullptr;
}
__forceinline D2UnitStrc* INVENTORY_UnitIsItem(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 4 ? pUnit : nullptr;
}
__forceinline D2UnitStrc* STATLIST_GetOwner(D2UnitStrc* pUnit, int* pbStatNotDynamic)
{
    if (!pUnit->stats || !pUnit->stats->pParent || pUnit->stats->pParent->nFlags >= 0)
        return nullptr;
    *pbStatNotDynamic = !((pUnit->stats->flags >> 30) & 1);
    return pUnit->stats->pParent->pOwner;
}

// Applies the worn items' stats to a player again and restores the vitals and skills he had before.
// 0x00000001402D4290
void sub_00000001402D4290(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;
    Inventory* const pInventory = static_cast<Inventory*>(sub_0000000140236970(reinterpret_cast<Unit*>(pUnit)));
    if (!pInventory)
        return;

    RefreshState tState;
    sub_00000001402D1C20(pUnit, &tState);
    D2UnitStrc* pCurrent = INVENTORY_GetFirstItem(pInventory);
    while (pCurrent)
    {
        if (pCurrent->dwUnitType != 4)
            break;
        D2UnitStrc* const pNext = INVENTORY_GetNextItem(pCurrent);
        D2UnitStrc* const pItem = pCurrent;
        int bStatNotDynamic = 0;
        if (STATLIST_GetOwner(pItem, &bStatNotDynamic))
        {
            sub_000000014020D2B0(pItem->nVersion, pItem->stats);
            STATLIST_MergeStatLists(pUnit, pItem, bStatNotDynamic);
        }
        pCurrent = pNext;
    }
    sub_00000001402D1E60(pUnit, &tState);
}
