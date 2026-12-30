struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2ItemDataStrc
{
    char unk0x00[0x54];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nPage;                    // 0x55
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
struct D2InventoryStrc;
struct Settings_077F30
{
    char a00[0x5C];
    unsigned char nMode;                    // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nPage, int bExpansion);   // 0x00000001402385C0
int sub_000000014023E300(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nX, int nY, int nPage, int nRecord, int nUnused);   // 0x000000014023E300
void sub_000000014023FEC0(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x000000014023FEC0
int sub_0000000140240480(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nSlot);   // 0x0000000140240480
void sub_0000000140241890(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x0000000140241890

static __forceinline bool GAME_IsClassic() { const Settings_077F30* p = g_0000000141D22448; return p ? p->nMode == 1 : false; }
static __forceinline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem) { return pItem->dwUnitType == 4 ? pItem->pItemData : nullptr; }
static __forceinline int UNITS_GetType(const D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
static __forceinline bool IsItem(const D2UnitStrc* pItem) { if (!pItem) return false; const int nType = pItem->dwUnitType; return nType == 4; }
static __forceinline D2ItemDataStrc* GetData(D2UnitStrc* pItem) { if (!pItem) return nullptr; const int nType = pItem->dwUnitType; if (nType != 4) return nullptr; return pItem->pItemData; }
static __forceinline bool NotItem(D2UnitStrc* p) { return !p || UNITS_GetType(p) != 4; }
static __forceinline void ITEMS_SetBodyLoc(D2UnitStrc* pItem, const unsigned char nBodyLoc)
{
    if (pItem && UNITS_GetType(pItem) == 4 && pItem->pItemData)
        pItem->pItemData->nBodyLoc = nBodyLoc;
}
static __forceinline void ITEMS_SetPage(D2UnitStrc* pItem, const unsigned char nPage)
{
    if (pItem && UNITS_GetType(pItem) == 4 && pItem->pItemData)
        pItem->pItemData->nPage = nPage;
}
static __forceinline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    D2ItemDataStrc* const pData = pItem->pItemData;
    if (!pData)
        return 0;
    return pData->nBodyLoc;
}
static __forceinline unsigned char ITEMS_GetPage(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0xFF;
    D2ItemDataStrc* const pData = pItem->pItemData;
    if (!pData)
        return 0xFF;
    return pData->nPage;
}
static __forceinline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}
static __forceinline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}
static __forceinline int UNITS_GetAnimMode(const D2UnitStrc* pUnit) { return !pUnit ? 0 : pUnit->dwAnimMode; }
static __forceinline void INVENTORY_PlaceItemInBodyLoc(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nBodyLoc)
{
    if (!pInventory)
        return;
    if (nBodyLoc < 0 || nBodyLoc >= 13)
        return;
    sub_000000014023E300(pInventory, pItem, nBodyLoc, 0, 0, 0, 0);
}
static __forceinline void INVENTORY_PlaceItemInGrid(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nX, int nY, int nRecord, int nUnused, unsigned char nPage)
{
    if (!pInventory)
        return;
    const int nGrid = nPage + 2;
    sub_000000014023E300(pInventory, pItem, nX, nY, nGrid, nRecord, nUnused);
}

// Where an item is: on the ground, in a page of the inventory, on the belt or on the body.
struct ItemPlace_14015D510
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    unsigned short nX;                      // 0x08
    unsigned short nY;                      // 0x0A
    int nBodyLoc;                           // 0x0C

    __forceinline ItemPlace_14015D510(D2UnitStrc* pItem)
    {
        nMode = UNITS_GetAnimMode(pItem);
        nPage = ITEMS_GetPage(pItem);
        nX = (unsigned short)UNITS_GetX(pItem);
        nY = (unsigned short)UNITS_GetY(pItem);
        nBodyLoc = ITEMS_GetBodyLoc(pItem);
    }
    __forceinline bool operator==(const ItemPlace_14015D510& t) const
    {
        return nMode == t.nMode && nBodyLoc == t.nBodyLoc && nPage == t.nPage && nX == t.nX && nY == t.nY;
    }
};

// Puts an item back where it was before the trade; true when it is there afterwards.
// 0x000000014015D510
bool sub_000000014015D510(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, D2UnitStrc* pItem, const ItemPlace_14015D510* pPlace)
{
    const int nMode = pPlace->nMode; switch (nMode)
    {
    case 4:
        UNITS_ChangeAnimMode(pItem, 4);
        ITEMS_SetBodyLoc(pItem, 0);
        ITEMS_SetPage(pItem, 0xFF);
        sub_000000014023FEC0(pInventory, pItem);
        break;
    case 1:
        UNITS_ChangeAnimMode(pItem, 1);
        ITEMS_SetBodyLoc(pItem, (unsigned char)pPlace->nBodyLoc);
        ITEMS_SetPage(pItem, 0xFF);
        INVENTORY_PlaceItemInBodyLoc(pInventory, pItem, pPlace->nBodyLoc);
        if (ITEMS_GetBodyLoc(pItem) == 4 || ITEMS_GetBodyLoc(pItem) == 5)
            sub_0000000140241890(pInventory, pItem);
        break;
    case 0:
    {
        UNITS_ChangeAnimMode(pItem, 0);
        ITEMS_SetBodyLoc(pItem, 0);
        const unsigned char nPage = (unsigned char)pPlace->nPage;
        const int nRecord = sub_00000001402385C0(pUnit, nPage, !GAME_IsClassic());
        INVENTORY_PlaceItemInGrid(pInventory, pItem, pPlace->nX, pPlace->nY, nRecord, 0, (unsigned char)pPlace->nPage);
        break;
    }
    case 2:
        UNITS_ChangeAnimMode(pItem, 2);
        ITEMS_SetBodyLoc(pItem, 0);
        ITEMS_SetPage(pItem, 0xFF);
        sub_0000000140240480(pInventory, pItem, pPlace->nX);
        break;
    }
    return ItemPlace_14015D510(pItem) == *pPlace;
}
