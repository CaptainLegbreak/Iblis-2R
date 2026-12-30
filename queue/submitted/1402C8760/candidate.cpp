#include "D2Assert.h"

struct D2GameStrc;
struct D2ItemDataStrc
{
    char unk0x00[0x54];
    unsigned char nBodyLoc;                 // 0x54
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
};
struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02
};
// One place an item can be: in a grid, on the body, in the belt or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    __forceinline ItemPosition() { nMode = 4; nPage = 0xFF; tPoint.X = 0; tPoint.Y = 0; nBodyLoc = 0; }
    __forceinline explicit ItemPosition(int nLocation) { nMode = 1; nPage = 0xFF; tPoint.X = (unsigned short)nLocation; tPoint.Y = 0; nBodyLoc = nLocation; }
};
struct Object_140BCFD40_1
{
    unsigned char nUnk0x00;                 // 0x00
    unsigned char nSockets;                 // 0x01
};
D2UnitStrc* PLRSAVE_CreateItemFromSavedData(D2GameStrc* pGame, Object_140BCFD40_1* pSaved);   // 0x00000001402C7B70
// iblis: differs it makes and returns an item for the game given
int UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
// iblis: differs the same unit under the type this function uses
int D2GAME_ITEMSOCKET_PlaceItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nItemId, int nTargetId, bool bArg5);   // 0x00000001402D3520
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
 bool sub_00000001402D13C0(D2UnitStrc* pUnit, ItemPosition* pPosition, int* pItemIds, int nItems, bool bArg5);   // 0x00000001402D13C0

__forceinline int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    unsigned int nUnitId = -1;
    if (pUnit)
        nUnitId = pUnit->dwUnitId;
    return nUnitId;
}
__forceinline unsigned int UNITS_GetMode(D2UnitStrc* pUnit) { unsigned int n = 0; if (pUnit) n = pUnit->mode; return n; }
__forceinline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return 0;
    return pItemData->nBodyLoc;
}
// Takes the item out of the game again unless it found its place.
// Runs a function when the scope ends, unless it was switched off.
template <typename F>
struct FinalAction
{
    F fn;
    bool bActive;
    __forceinline FinalAction(F&& f) : fn((F&&)f), bActive(true) { }
    __forceinline FinalAction(FinalAction&& o) : fn((F&&)o.fn), bActive(o.bActive) { o.bActive = false; }
    __forceinline ~FinalAction() { if (bActive) fn(); }
};
template <typename F> __forceinline FinalAction<F> Finally(F&& f) { return FinalAction<F>((F&&)f); }



// Puts one item of a save into a player's hands: worn, on the cursor or into the item before it; 13 when that fails.
// 0x00000001402C8760
int sub_00000001402C8760(D2GameStrc* pGame, D2UnitStrc* pPlayer, Object_140BCFD40_1* pSaved, D2UnitStrc** ppParent, int* pnSockets, unsigned int nVersion)
{
    D2UnitStrc* pItem = PLRSAVE_CreateItemFromSavedData(pGame, pSaved);
    if (!pItem)
        return 13;
    auto tGuard = Finally([&pGame, pItem]() { Remove(pGame, pItem); });
    switch (UNITS_GetMode(pItem))
    {
    case 1:
    {
        ItemPosition tTo(ITEMS_GetBodyLoc(pItem));
        int nItemId = UNITS_GetUnitId(pItem);
        if (!sub_00000001402D13C0(pPlayer, &tTo, &nItemId, 1, false))
            return 13;
        break;
    }
    case 0:
        if (nVersion > 0x60)
            return 13;
        
    case 4:
    {
        if (nVersion <= 0x60 && pItem->mode != 0)
            return 13;
        ItemPosition tTo;
        int nItemId = UNITS_GetUnitId(pItem);
        if (!sub_00000001402D13C0(pPlayer, &tTo, &nItemId, 1, false))
            return 13;
        break;
    }
    case 6:
        if (!*ppParent)
            return 13;
        UNITS_ChangeAnimMode(pItem, 4);
        if (!D2GAME_ITEMSOCKET_PlaceItem(pGame, pPlayer, UNITS_GetUnitId(pItem), UNITS_GetUnitId(*ppParent), false))
            return 13;
        break;
    default:
        return 13;
    }
    tGuard.bActive = false;
    const unsigned char nSockets = pSaved->nSockets;
    if (nSockets > 0)
        *ppParent = pItem;
    *pnSockets = nSockets;
    return 0;
}
