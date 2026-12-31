// iblis: std:c++17
#include "D2Assert.h"
struct D2UnitStrc
{
    char unk0x00[0x08];
    unsigned int id;              // 0x08
    char unk0x0C[0x14C];
    D2UnitStrc* pListNext;              // 0x158
};
struct D2GameStrc
{
    char unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};


namespace
{
// The verified unit-list lookup, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did.
// 0x000000014032BC10
__declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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
}

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};
// One place an item can be: in a grid, on the body, in the belt or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    __forceinline ItemPosition() { nMode = 4; nPage = 0xFF; tPoint.X = 0; tPoint.Y = 0; nBodyLoc = 0; }
    __forceinline ItemPosition(int nItemMode, int nItemPage, D2PathPointStrc tCell, int nLoc)
    {
        nMode = nItemMode;
        nPage = nItemPage;
        tPoint = tCell;
        nBodyLoc = nLoc;
    }
};
__forceinline D2PathPointStrc MakePoint(unsigned short X, unsigned short Y) { D2PathPointStrc t; t.X = X; t.Y = Y; return t; }
#pragma pack(push, 1)
struct Command_14030DDD0
{
    unsigned char nHeader;                  // 0x00
    int n01;                                // 0x01
    int n05;                                // 0x05
    int nItemId;                            // 0x09
    D2PathPointStrc tFrom;                  // 0x0D
    D2PathPointStrc tTo;                    // 0x11
    unsigned char nFromPage;                // 0x15
    unsigned char nKind;                    // 0x16
    unsigned char nFlags;                   // 0x17
};
#pragma pack(pop)
static __forceinline int MakePage(unsigned int nPage) { return nPage < 5 ? nPage : 0xFF; }
struct Holder
{
    D2UnitStrc** ppUnit;                    // 0x00
    bool bChanged;                          // 0x08
};
void sub_000000014030CBA0(Holder* pHolder);   // 0x000000014030CBA0
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* sub_0000000140377F60(D2UnitStrc* pUnit, int nUnitId);   // 0x0000000140377F60
int sub_0000000140372E40(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem, int nArg4, int nPage, D2PathPointStrc tFrom, ItemPosition tTo, int nArg8, bool bArg9, bool bArg10, bool bArg11);   // 0x0000000140372E40
// iblis: differs the same object, seen through the types this unit names
// Tells the player's client their gold again when they leave with the request refused.
struct GoldGuard
{
    Holder t;                               // 0x00

    GoldGuard(D2UnitStrc*& pUnit) { t.ppUnit = &pUnit; t.bChanged = true; }
    ~GoldGuard() { sub_000000014030CBA0(&t); }
};
// What the waiting call kept: who asked, the request itself and the place the item was to go to.
struct Retry_14030DDD0
{
    void** pVtbl;                           // 0x00
    unsigned int nPlayerGUID;               // 0x08
    D2GameStrc* pGame;                      // 0x10
    Command_14030DDD0 tCommand;             // 0x18
    ItemPosition tTo;                       // 0x30
};

__forceinline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (ppUnit)
    {
        for (D2UnitStrc* pUnit = *ppUnit; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitId)
                return pUnit;
        }
    }
    return nullptr;
}

// Runs a player's request to move an item again, once the wait is over and if the player is still there.
// 0x000000014030DDD0
void sub_000000014030DDD0(Retry_14030DDD0* pRetry, const bool* pbEnabled)
{
    const bool bEnabled = *pbEnabled;
    D2UnitStrc* pPlayer = SUNIT_GetServerUnit(pRetry->pGame, 0, pRetry->nPlayerGUID);
    if (!pPlayer)
        return;
    GoldGuard tGuard(pPlayer);
    if (bEnabled)
    {
        ItemPosition tTo = pRetry->tTo;
        const D2PathPointStrc tFrom = MakePoint(pRetry->tCommand.tFrom.X, pRetry->tCommand.tFrom.Y);
        tGuard.t.bChanged = false;
        sub_0000000140372E40(pRetry->pGame, pPlayer, sub_0000000140377F60(pPlayer, pRetry->tCommand.nItemId), pRetry->tCommand.n05, MakePage(pRetry->tCommand.nFromPage), tFrom, tTo, pRetry->tCommand.n01, pRetry->tCommand.nFlags & 1, (pRetry->tCommand.nFlags >> 1) & 1, true);
    }
}
