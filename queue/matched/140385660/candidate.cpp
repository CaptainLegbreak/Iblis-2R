#include "D2Assert.h"
#include <cstring>

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};
// One place an item can be: on the ground, in a grid, on the body or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    // On the cursor (0x14028A520).
    ItemPosition()
    {
        nMode = 4;
        nPage = 0xFF;
        tPoint.X = 0;
        tPoint.Y = 0;
        nBodyLoc = 0;
    }
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x40];
    unsigned char nPrevPage;                // 0x5C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int nUnitId;                            // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x110];
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nVersion;                 // 0x0106
    char unk0x0107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_0000000140321300(D2UnitStrc* pPlayer, ItemPosition* pFrom, ItemPosition* pTo, int* pItemIds, size_t nItems);   // 0x0000000140321300
// iblis: differs the same object under the type this unit uses

int sub_000000014026E900(D2UnitStrc* pItem, D2UnitStrc* pUnit, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7);   // 0x000000014026E900
int sub_0000000140289C30(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2UnitStrc* pOther, int nBodyLoc, unsigned char nArg5);   // 0x0000000140289C30
int sub_000000014027F560(D2UnitStrc* pUnit, unsigned char nPage, int bExpansion);   // 0x000000014027F560
struct Inventory
{
    unsigned int signature;               // 0x00
};
Inventory* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs the same object under the type this unit uses
struct GridInfo;
struct Info;
struct Grid
{
    char unk0x00[0x18];
    D2UnitStrc** slots;                   // 0x18
};
Grid* INVENTORY_GetGrid(Inventory* pInventory, size_t nGrid, const Info* pInfo);   // 0x0000000140285100
int sub_0000000140286420(Inventory* pInventory, D2UnitStrc* pItem, int nInventoryRecord, int* pX, int* pY, unsigned char nPage);   // 0x0000000140286420
// iblis: differs the same object under the type this unit uses
extern GridInfo g_GridInfo;   // 0x0000000141995918
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_000000014031A990(D2UnitStrc* pUnit, ItemPosition* pPosition, int* pItemIds, int nItems, bool bArg5);   // 0x000000014031A990
// iblis: differs the same object under the type this unit uses
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_0000000140321BF0(D2UnitStrc* pUnit, void* pArg2, ItemPosition* pPosition, void* pArg4, int* pItemIds, unsigned long long nArg6, unsigned long long nItems, bool bArg8);   // 0x0000000140321BF0
// iblis: differs the same object under the type this unit uses

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x0000000140377260
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->nUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

// The item worn at a body location, or nullptr.
inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(Inventory* pInventory, int nBodyLoc)
{
    if (!pInventory || pInventory->signature != 0x1020304)
        return nullptr;
    if ((unsigned int)nBodyLoc > 12)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!pGrid)
        return nullptr;
    return pGrid->slots[nBodyLoc];
}

inline D2UnitStrc* INVENTORY_GetWornItem(Inventory* pInventory, const ItemPosition* pPlace, int* pBodyLoc)
{
    if (!pInventory || pInventory->signature != 0x1020304)
        return nullptr;
    *pBodyLoc = pPlace->nBodyLoc;
    if ((unsigned int)*pBodyLoc > 12)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!pGrid)
        return nullptr;
    return pGrid->slots[*pBodyLoc];
}

// The other place for the same kind of item: the other hand, ring finger or weapon switch hand.
inline int GetOtherBodyLoc(int nBodyLoc)
{
    switch (nBodyLoc)
    {
    case 4:
        return 5;
    case 5:
        return 4;
    case 6:
        return 7;
    case 7:
        return 6;
    case 11:
        return 12;
    case 12:
        return 11;
    }
    return 0;
}

inline ItemPosition MakeBodyPosition(int nBodyLoc)
{
    ItemPosition tPosition;
    tPosition.nMode = 1;
    tPosition.nPage = 0xFF;
    tPosition.tPoint.X = (unsigned short)nBodyLoc;
    tPosition.tPoint.Y = 0;
    tPosition.nBodyLoc = nBodyLoc;
    return tPosition;
}

inline ItemPosition MakeGridPosition(int nX, int nY)
{
    ItemPosition tPosition;
    tPosition.nMode = 0;
    tPosition.nPage = 0;
    tPosition.tPoint.X = (unsigned short)nX;
    tPosition.tPoint.Y = (unsigned short)nY;
    tPosition.nBodyLoc = 0;
    return tPosition;
}

// What the lambda captured.
struct Closure_140385660
{
    const ItemPosition* pBegin;             // 0x00
    int* pItemIds;                          // 0x08
    D2GameStrc** ppGame;                    // 0x10
    D2UnitStrc** ppPlayer;                  // 0x18
    int* pMovedIds;                         // 0x20
    size_t* pMovedCount;                    // 0x28

    void operator()(const ItemPosition* pPosition) const;
};

// Puts one of the player's items on the body when it goes there, else in the other place for its kind or the backpack.
// 0x0000000140385660
void Closure_140385660::operator()(const ItemPosition* pPosition) const
{
    if (pPosition->nMode != 1)
        return;
    const size_t nIndex = pPosition - pBegin;
    ItemPosition tCursor;
    ItemPosition aTo[1] = { *pPosition };
    int& nItemId = pItemIds[nIndex];
    D2UnitStrc* pItem = SUNIT_GetServerUnit(*ppGame, 4, nItemId);
    if (!sub_000000014026E900(pItem, *ppPlayer, nullptr, nullptr, nullptr, nullptr, 0))
        return;
    Inventory* pInventory = sub_000000014027D6D0(*ppPlayer);
    int nBodyLoc;
    D2UnitStrc* pWorn = INVENTORY_GetWornItem(pInventory, aTo, &nBodyLoc);
    if (pWorn)
    {
        const int nOtherLoc = GetOtherBodyLoc(nBodyLoc);
        if (sub_0000000140289C30(*ppPlayer, pItem, pWorn, nBodyLoc, 0xFF) && nOtherLoc
            && !INVENTORY_GetItemFromBodyLoc(sub_000000014027D6D0(*ppPlayer), nOtherLoc))
        {
            aTo[0] = MakeBodyPosition(nOtherLoc);
        }
        else
        {
            int nX;
            int nY;
            const int nRecord = sub_000000014027F560(*ppPlayer, 0, (*ppGame)->nVersion != 1);
            Inventory* pGridInventory = sub_000000014027D6D0(*ppPlayer);
            if (!sub_0000000140286420(pGridInventory, pItem, nRecord, &nX, &nY, 0))
                return;
            aTo[0] = MakeGridPosition(nX, nY);
        }
    }
    if (!sub_000000014031A990(*ppPlayer, &tCursor, &nItemId, 1, false))
        return;
    if (!sub_0000000140321300(*ppPlayer, &tCursor, aTo, &nItemId, 1))
    {
        D2_ASSERT(sub_0000000140321BF0(*ppPlayer, nullptr, &tCursor, nullptr, &nItemId, 0, 1, false));
        return;
    }
    pMovedIds[*pMovedCount] = nItemId;
    ++*pMovedCount;
    nItemId = -1;
}
