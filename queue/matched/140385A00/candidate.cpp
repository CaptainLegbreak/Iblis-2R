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
    char unk0x0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

bool sub_0000000140321300(D2UnitStrc* pPlayer, ItemPosition* pFrom, ItemPosition* pTo, int* pItemIds, size_t nItems);   // 0x0000000140321300
// iblis: differs the same object under the type this unit uses

struct OutPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C
};
// A place that may be missing.
struct OptionalPosition
{
    OutPosition tValue;                     // 0x00
    bool bSet;                              // 0x10
};
OutPosition* sub_000000014028A520(OutPosition* pPosition);   // 0x000000014028A520
// iblis: differs the same object under the type this unit uses
OptionalPosition* sub_000000014031A300(OptionalPosition* pResult, D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x000000014031A300
bool sub_000000014031A990(D2UnitStrc* pUnit, ItemPosition* pPosition, int* pItemIds, int nItems, bool bArg5);   // 0x000000014031A990
// iblis: differs the same object under the type this unit uses
bool sub_0000000140321BF0(D2UnitStrc* pUnit, void* pArg2, ItemPosition* pPosition, void* pArg4, int* pItemIds, unsigned long long nArg6, unsigned long long nItems, bool bArg8);   // 0x0000000140321BF0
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

// What the lambda captured.
struct Closure_140385A00
{
    const ItemPosition* pBegin;             // 0x00
    int* pItemIds;                          // 0x08
    D2GameStrc** ppGame;                    // 0x10
    D2UnitStrc** ppPlayer;                  // 0x18
    int* pMovedIds;                         // 0x20
    size_t* pMovedCount;                    // 0x28

    void operator()(const ItemPosition* pPosition) const;
};

// Finds a free place for one of the player's items and notes the item when it can go there from the cursor.
// 0x0000000140385A00
void Closure_140385A00::operator()(const ItemPosition* pPosition) const
{
    int& nItemId = pItemIds[pPosition - pBegin];
    const int nFirstId = nItemId;
    ItemPosition tCursor;
    D2UnitStrc* pItem = SUNIT_GetServerUnit(*ppGame, 4, nFirstId);
    // non-original: an empty loop that leaves no code but the alignment the original has here; a one-element array of places gives
    // the alignment too, with the wrong stack slots.
    for (int nOnce = 1; nOnce; --nOnce) {}
    OutPosition tTo;
    sub_000000014028A520(&tTo);
    OptionalPosition tFound;
    sub_000000014031A300(&tFound, *ppGame, *ppPlayer, pItem);

    if (!tFound.bSet)
        return;
    tTo = tFound.tValue;
    if (tTo.nMode == 0)
        return;
    if (!sub_000000014031A990(*ppPlayer, &tCursor, &nItemId, 1, false))
        return;
    if (!sub_0000000140321300(*ppPlayer, &tCursor, reinterpret_cast<ItemPosition*>(&tTo), &nItemId, 1))
    {
        D2_ASSERT(sub_0000000140321BF0(*ppPlayer, nullptr, &tCursor, nullptr, &nItemId, 0, 1, false));
        return;
    }
    pMovedIds[*pMovedCount] = nItemId;
    ++*pMovedCount;
    nItemId = -1;
}
