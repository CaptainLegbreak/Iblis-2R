// iblis: std:c++17
// Looks up an item unit by id and returns a snapshot of it (mode, two item-data bytes, position), or nothing when the
// id is -1 or no such item exists.
#include <optional>

struct D2DynamicPathStrc { unsigned short wOffsetX,wPosX,wOffsetY,wPosY; };

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2StaticPathStrc
{
    void* pRoom;                                       // +0x00
    int nTargetX;                                      // +0x08
    int nTargetY;                                      // +0x0C
    D2CoordStrc tGameCoords;                           // +0x10
};

struct D2ItemDataStrc
{
    unsigned char pad00[0x54];
    unsigned char n54;                                 // +0x54
    unsigned char n55;                                 // +0x55
};

struct D2UnitStrc
{
    int dwUnitType;                                    // +0x00
    unsigned int dwClassId;                            // +0x04
    int id;                                            // +0x08
    int mode;                                          // +0x0C
    D2ItemDataStrc* pItemData;                         // +0x10
    unsigned char pad0018[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30

inline int PATH_GetXPosition(D2DynamicPathStrc* hPath) {return hPath->wPosX;}
inline int PATH_GetYPosition(D2DynamicPathStrc* hPath) {return hPath->wPosY;}

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetXPosition(pUnit->pDynamicPath);
        return 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetYPosition(pUnit->pDynamicPath);
        return 0;
    }
}

inline int ITEMS_Get55_14014E300(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == UNIT_ITEM && !pItem->pItemData)
        return 0xFF;
    if (pItem->dwUnitType != UNIT_ITEM)
        return 0xFF;
    return pItem->pItemData->n55;
}

inline unsigned char ITEMS_Get54_14014E300(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == UNIT_ITEM && pItem->pItemData)
        return pItem->pItemData->n54;
    return 0;
}

struct ItemSnapshot_14014E300
{
    int nMode;                              // 0x00
    int n04;                                // 0x04
    unsigned short nX;                      // 0x08
    unsigned short nY;                      // 0x0A
    int n0C;                                // 0x0C
};

// 0x000000014014E300
std::optional<ItemSnapshot_14014E300> sub_000000014014E300(int nItemId)
{
    std::optional<ItemSnapshot_14014E300> tResult;
    if (nItemId != -1)
    {
        D2UnitStrc* pItem = sub_000000014006DD30(nItemId, UNIT_ITEM);
        if (pItem)
        {
            ItemSnapshot_14014E300 tSnapshot;
            tSnapshot.nMode = pItem->mode;
            tSnapshot.n04 = ITEMS_Get55_14014E300(pItem);
            tSnapshot.nX = (unsigned short)UNITS_GetXPosition(pItem);
            tSnapshot.nY = (unsigned short)UNITS_GetYPosition(pItem);
            tSnapshot.n0C = ITEMS_Get54_14014E300(pItem);
            tResult = tSnapshot;
        }
    }
    return tResult;
}
