struct Unit;
extern int g_PlayerIndex;                                   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nPlace);            // 0x000000014006B290
void* sub_0000000140236970(Unit* pUnitArg);                 // 0x0000000140236970

struct D2UnitStrc;
struct ItemExtra
{
    char pad00[0x10];
    D2UnitStrc* pNextItem;                      // 0x10
    char pad18;
    signed char nNodePage;                  // 0x19
};
struct D2ItemDataStrc
{
    char pad00[0x54];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
    char pad56[0x4A];
    ItemExtra tExtra;                       // 0xA0
};
struct ItemPath_1401233F0
{
    char pad00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nY;                      // 0x06
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
    char pad18[0x20];
    union
    {
        ItemPath_1401233F0* pStaticPath;      // 0x38
        D2DynamicPathStrc* pDynamicPath;    // 0x38
    };
};
struct D2InventoryStrc
{
    int dwSignature;                        // 0x00
    char pad04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
};

inline ItemExtra* ITEMS_GetExtra(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return &pItem->pItemData->tExtra;
    return nullptr;
}
inline D2UnitStrc* INVENTORY_GetFirstItem(D2InventoryStrc* pInventory)
{
    if (pInventory && pInventory->dwSignature == 0x1020304)
        return pInventory->pFirstItem;
    return nullptr;
}
inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    ItemExtra* pExtra = ITEMS_GetExtra(pItem);
    return pExtra ? pExtra->pNextItem : nullptr;
}
inline D2UnitStrc* INVENTORY_UnitIsItem(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
        return pItem;
    return nullptr;
}
inline ItemExtra* ITEMS_GetExtraOfItem(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return nullptr;
    struct Data { D2ItemDataStrc* p; };
    const Data tData = { pItem->pItemData };
    if (!tData.p)
        return nullptr;
    return &tData.p->tExtra;
}  
inline unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0xFF;
    D2ItemDataStrc* pData = pItem->pItemData;
    if (!pData)
        return 0xFF;
    return pData->nInvPage;
}
inline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    D2ItemDataStrc* pData = pItem->pItemData;
    if (!pData)
        return 0;
    return pData->nBodyLoc;
}
inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->nX;
    return 0;
}
inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    }
    return pUnit->pDynamicPath ? pUnit->pDynamicPath->nY : 0;
}
struct Place
{
    int nKind;                              // 0x00: 0 in a grid, 1 on the body, 4 nowhere
    int nPage;                              // 0x04
};
struct ItemPlace
{
    Place tPlace;                           // 0x00
    unsigned short nX;                      // 0x08
    unsigned short nY;                      // 0x0A
    int nBodyLoc;                           // 0x0C

    bool IsNone() const { return tPlace.nKind == 4 && nBodyLoc == 0 && tPlace.nPage == 0xFF && nX == 0 && nY == 0; }
};

inline int GetId(D2UnitStrc* p) { if (!p) return -1; return p->dwUnitId; }

// The id of the item that the player has in a place, or -1.
// 0x00000001401233F0
int sub_00000001401233F0(const ItemPlace* pPlace)
{
    const int nKind = pPlace->tPlace.nKind;
    int nResult = -1;
    if (pPlace->IsNone())
        return nResult;
    const Place tPlace = pPlace->tPlace;
    if (tPlace.nKind == 0)
    {
        if (tPlace.nPage != 0)
            goto Done;
    }
    else if (tPlace.nKind != 1)
        goto Done;
    Unit* pPlayer;
    pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return nResult;
    D2UnitStrc* p;
    p = INVENTORY_GetFirstItem(static_cast<D2InventoryStrc*>(sub_0000000140236970(pPlayer)));
    for (; p; p = INVENTORY_GetNextItem(p))
    {
        D2UnitStrc* pItem;
        int nNodePage;
        if (p->dwUnitType != 4)
        {
            nNodePage = 0;
            pItem = nullptr;
        }
        else
        {
            ItemExtra* pExtra = ITEMS_GetExtraOfItem(p);
            pItem = p;
            
            for (int nOnce = 1; nOnce < 2; ++nOnce) {}   // non-original: keeps the test of the item data's part as the original has it
            if (!pExtra)
                nNodePage = 0;
            else
                nNodePage = pExtra->nNodePage;
        }
        if (nKind == 0)
        {
            if (nNodePage == 1 && ITEMS_GetInvPage(pItem) == pPlace->tPlace.nPage && pPlace->nX == UNITS_GetX(pItem) && pPlace->nY == UNITS_GetY(pItem))
                nResult = pItem ? pItem->dwUnitId : -1;
        }
        else if (nKind == 1 && (nNodePage == 3 || nNodePage == 4) && pPlace->nBodyLoc == ITEMS_GetBodyLoc(pItem))
            nResult = GetId(pItem);
    }
Done:
    return nResult;
}
