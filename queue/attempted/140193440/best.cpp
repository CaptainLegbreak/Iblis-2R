// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2UnitStrc;

struct D2ItemDataStrc
{
    char ab00[0x18];                        // 0x00
    int dwItemFlags;                        // 0x18
    char ab1C[0x39];                        // 0x1C
    unsigned char nInvPage;                 // 0x55
    char ab56[0x4A];                        // 0x56
    struct Extra
    {
        char ab00[0x10];                    // 0x00
        D2UnitStrc* pNextItem;              // 0x10
    } tExtra;                               // 0xA0
};

struct D2StaticPathStrc
{
    char ab00[0x10];                        // 0x00
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

enum { UNIT_OBJECT = 2, UNIT_ITEM = 4, UNIT_TILE = 5 };

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
    char ab18[0x20];                        // 0x18
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x38
        D2DynamicPathStrc* pDynamicPath;
    };
};

struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char ab04[0xC];                         // 0x04
    D2UnitStrc* pFirstItem;                 // 0x10
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void* GetPlayerData(Unit* pUnit);   // 0x000000014027D6D0

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

static __forceinline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != UNIT_ITEM || !pItem->pItemData)
        return nullptr;
    D2ItemDataStrc::Extra* pExtra = &pItem->pItemData->tExtra;
    return pExtra ? pExtra->pNextItem : nullptr;
}

static __forceinline unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == UNIT_ITEM && pItem->pItemData)
        return pItem->pItemData->nInvPage;
    return 0xFF;
}

// An item on the trade page as it is remembered between updates.
struct TradeItem_140193440
{
    int nUnitId;                            // 0x00
    int nFlags;                             // 0x04
    int nClassId;                           // 0x08
    unsigned short nX;                      // 0x0C
    unsigned short nY;                      // 0x0E

    TradeItem_140193440(int nNewUnitId, int nNewFlags, int nNewClassId, unsigned short nNewX, unsigned short nNewY)
        : nUnitId(nNewUnitId), nFlags(nNewFlags), nClassId(nNewClassId), nX(nNewX), nY(nNewY) {}
};

struct Vector_140193440
{
    TradeItem_140193440* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            TradeItem_140193440* pNew = (TradeItem_140193440*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(TradeItem_140193440), 0x10);
            TradeItem_140193440* pOut = pNew;
            TradeItem_140193440* pEnd = pData + nSize;
            for (TradeItem_140193440* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) TradeItem_140193440(*p);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    template <class... A>
    __forceinline void EmplaceBack(A... args)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) TradeItem_140193440(args...);
        ++nSize;
    }
};

// Records every item of the local player's inventory that is in the trade page.
// 0x0000000140193440
void sub_0000000140193440_CollectTradeItems(Vector_140193440* pItems)
{
    D2InventoryStrc* pInventory = (D2InventoryStrc*)GetPlayerData(sub_0000000140073B10(g_PlayerIndex));
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return;
    for (D2UnitStrc* pItem = pInventory->pFirstItem; pItem; pItem = INVENTORY_GetNextItem(pItem))
    {
        [&]()
        {
            if (pItem->dwAnimMode != 0 || ITEMS_GetInvPage(pItem) != 2)
                return;
            int nX = pItem->pStaticPath->nX;
            int nY = UNITS_GetYPosition(pItem);
            TradeItem_140193440 tItem(pItem->dwUnitId, pItem->pItemData->dwItemFlags, pItem->dwClassId, (unsigned short)nX, (unsigned short)nY);
            pItems->EmplaceBack(tItem.nUnitId, tItem.nFlags, tItem.nClassId, tItem.nX, tItem.nY);
        }();
    }
}
