#include "D2Assert.h"
struct D2GameStrc;
struct ItemData
{
    char pad00[0x54];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
};
struct D2StaticPathStrc
{
    char pad00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    int dwAnimMode;                         // 0x00C
    ItemData* pItemData;                    // 0x010
    char pad018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };   // 0x038
    char pad040[0x98];
    D2GameStrc* pGame;                      // 0x0D8
    char pad0E0[0x78];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02
};
D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x000000014032BC10
void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x0000000140347120

struct ItemPlace_14033A520
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPosition;              // 0x08
    int nBodyLoc;                           // 0x0C
};
struct Request_14033A520
{
    D2GameStrc** ppGame;                    // 0x00
    D2UnitStrc** ppPlayer;                  // 0x08
};

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    return nullptr;
}
inline int GetMode(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwAnimMode : 0; }
inline unsigned char GetInvPage(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 255;
    ItemData* pData = pItem->pItemData;
    if (!pData)
        return 255;
    return pData->nInvPage;
}
inline unsigned char GetBodyLoc(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return 0;
    ItemData* pData = pItem->pItemData;
    if (!pData)
        return 0;
    return pData->nBodyLoc;
}
inline int GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->wPosX : 0;
    }
}
inline int GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->wPosY : 0;
    }
}
inline ItemPlace_14033A520 GetPlace(D2UnitStrc* pItem)
{
    ItemPlace_14033A520 tPlace;
    tPlace.nMode = GetMode(pItem);
    tPlace.nPage = GetInvPage(pItem);
    tPlace.tPosition.X = (unsigned short)GetX(pItem);
    tPlace.tPosition.Y = (unsigned short)GetY(pItem);
    tPlace.nBodyLoc = GetBodyLoc(pItem);
    return tPlace;
}
inline D2GameStrc* GetGame(D2UnitStrc* pUnit) { D2_ASSERT(pUnit); return pUnit->pGame; }

// Sends the player the place of one of the items again.
// 0x000000014033A520
void sub_000000014033A520(Request_14033A520* pRequest, const int* pItemId)
{
    D2UnitStrc* pItem = FindUnit(*pRequest->ppGame, 4, *pItemId);
    const ItemPlace_14033A520 tPlace = GetPlace(pItem);
    int nFlags = 0;
    switch (tPlace.nMode)
    {
    case 0:
        nFlags = 0x80;
        break;
    case 1:
        nFlags = 0x200;
        break;
    case 2:
        nFlags = 0x2000;
        break;
    default:
        D2_ASSERT(false);
    }
    D2UnitStrc* pPlayer = *pRequest->ppPlayer;
    sub_0000000140347120(GetGame(*pRequest->ppPlayer), pPlayer, pItem, 1, nFlags, tPlace.nMode, tPlace.nPage, tPlace.nBodyLoc, tPlace.tPosition);
}
