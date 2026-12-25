struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemFormat;              // 0x106
};
struct D2InventoryStrc;
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x54 - 0x1C];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2ItemDataStrc* pItemData;              // 0x10
};

void sub_000000014036FE20(D2GameStrc* pGame, D2UnitStrc* pItem, int bFlag);   // 0x000000014036FE20
// iblis: differs the other unit takes only its address; it reads the game, the item and a flag
int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nPage, int bExpansion);   // 0x00000001402385C0
int sub_000000014023F460(void* pInventory, D2UnitStrc* pItem, int nGrid, int* pX, int* pY, unsigned char nPage);   // 0x000000014023F460
// iblis: differs the same object, seen through the types this unit names
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
int sub_000000014023E300(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nX, int nY, int nPage, int nRecord, int nUnused);   // 0x000000014023E300
void sub_00000001402E4020(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E4020

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
        return nullptr;
    return pItem->pItemData;
}

inline void ITEMS_SetInvPage(D2UnitStrc* pItem, unsigned char nPage)
{
    if (D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem))
        pItemData->nInvPage = nPage;
}

inline void ITEMS_SetBodyLoc(D2UnitStrc* pItem, unsigned char nBodyLoc)
{
    if (D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem))
        pItemData->nBodyLoc = nBodyLoc;
}

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet)
{
    if (D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem))
    {
        if (bSet)
            pItemData->dwItemFlags |= dwFlag;
        else
            pItemData->dwItemFlags &= ~dwFlag;
    }
}

inline int INVENTORY_PlaceItemAtFreePosition(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nX, int nY, int nRecord, int nUnused, unsigned char nPage)
{
    if (!pInventory)
        return 0;
    return sub_000000014023E300(pInventory, pItem, nX, nY, nPage + 2, nRecord, nUnused);
}

inline int GAME_IsExpansion(D2GameStrc* pGame)
{
    if (pGame->nItemFormat == 1)
        return 0;
    return 1;
}

// Puts an item into an inventory where it fits first, and drops its page when there is no room.
// 0x0000000140372570
bool sub_0000000140372570(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, D2InventoryStrc* pInventory)
{
    bool bPlaced = false;
    if (pItem)
    {
        int nX;
        int nY;
        ITEMS_SetInvPage(pItem, 0);
        sub_000000014036FE20(pGame, pItem, 0);
        ITEMS_SetItemFlag(pItem, 0x10, 0);
        if (sub_000000014023F460(pInventory, pItem, sub_00000001402385C0(pUnit, 0, GAME_IsExpansion(pGame)), &nX, &nY, 0))
        {
            UNITS_ChangeAnimMode(pItem, 0);
            ITEMS_SetBodyLoc(pItem, 0);
            const int nRecord = sub_00000001402385C0(pUnit, 0, GAME_IsExpansion(pGame));
            bPlaced = INVENTORY_PlaceItemAtFreePosition(pInventory, pItem, nX, nY, nRecord, 0, 0) ? true : false;
        }
        if (!bPlaced)
            sub_00000001402E4020(pGame, pItem);
    }
    return bPlaced;
}
