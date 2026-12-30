#include "D2Assert.h"
#include <algorithm>
#include <iterator>

struct D2ClientStrc;

struct D2ItemDataStrc
{
    char p00[0x5C];
    bool b5C;                               // 0x5C
};

struct D2DynamicPathStrc
{
    unsigned short nFracX;                  // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nFracY;                  // 0x04
    unsigned short nY;                      // 0x06
};

struct D2StaticCoordsStrc
{
    char p00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char p018[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticCoordsStrc* pStaticPath;
    };
    char p040[0x118];
    D2UnitStrc* pListNext;                  // 0x158
};

struct D2GameStrc
{
    char p0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct Allocator_140B3AC60
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p);
};
Allocator_140B3AC60* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the types are named apart in each function's own file, with the same layout

struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02
};

struct D2TradeItemStrc
{
    int nId;                                // 0x00
    int nUnk04;                             // 0x04
    int nCmd;                               // 0x08
    unsigned short nX;                      // 0x0C
    unsigned short nY;                      // 0x0E
};

struct Array_1401254E0
{
    using value_type = D2TradeItemStrc;
    D2TradeItemStrc* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_1401254E0() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    ~Array_1401254E0()
    {
        if (!bNotOwned)
        {
            D2TradeItemStrc* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
    D2TradeItemStrc* begin() { return pData; }
    D2TradeItemStrc* end() { return pData + nCount; }
    unsigned long long size() const { return nCount; }
    void push_back(const D2TradeItemStrc& tValue);
};

struct Optional_1403C2E30
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08

    Optional_1403C2E30() : bHasValue(false) {}
    Optional_1403C2E30(const unsigned long long& n) : bHasValue(true) { new (&nValue) unsigned long long(n); } 
};

struct Less
{
    bool operator()(const D2TradeItemStrc& a, const D2TradeItemStrc& b) const { return a.nId < b.nId; }
};

bool sub_00000001403C6780(D2TradeItemStrc* pFirst, D2TradeItemStrc* pLast, D2GameStrc** ppOwner);   // 0x00000001403C6780
// iblis: differs the types are named apart in each function's own file, with the same layout
void sub_00000001403C6EB0(D2TradeItemStrc* pFirst, D2TradeItemStrc* pLast, long long nDepth, unsigned char tLess);   // 0x00000001403C6EB0
// iblis: differs the types are named apart in each function's own file, with the same layout
std::back_insert_iterator<Array_1401254E0> sub_00000001403C6800(const D2TradeItemStrc* first, const D2TradeItemStrc* end, const D2TradeItemStrc* second, const D2TradeItemStrc* secondEnd, std::back_insert_iterator<Array_1401254E0> out);   // 0x00000001403C6800
// iblis: differs the types are named apart in each function's own file, with the same layout
void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x0000000140347120

static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// Defined here because the original keeps values in registers across the call: the link knew the callee leaves it alone.
// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline void ITEMS_SetFlag5C(D2UnitStrc* pItem, bool bSet)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->b5C = bSet;
}

struct Pair_1403C2E30 { D2GameStrc** a; D2ClientStrc** b; };
inline void Use(D2ClientStrc*& p) { }

// Tells a player which items left and which joined the other side of a trade: the first list is the new one, the
// second the one that the player knows. Gives the number of changes, or nothing when an item no longer exists.
// 0x00000001403C2E30
Optional_1403C2E30 sub_00000001403C2E30(D2GameStrc* pGame, D2ClientStrc* pClient, D2UnitStrc* pPlayer, Array_1401254E0 tNew, Array_1401254E0 tOld)
{
    const D2ClientStrc* pUnused = pClient;
    pUnused;
    Array_1401254E0 tRemoved;
    Array_1401254E0 tAdded;
    if (sub_00000001403C6780(tNew.begin(), tNew.end(), &pGame) || sub_00000001403C6780(tOld.begin(), tOld.end(), &pGame))
        return Optional_1403C2E30();
    sub_00000001403C6EB0(tNew.begin(), tNew.end(), tNew.end() - tNew.begin(), {});
    sub_00000001403C6EB0(tOld.begin(), tOld.end(), tOld.end() - tOld.begin(), {});
    sub_00000001403C6800(tNew.begin(), tNew.end(), tOld.begin(), tOld.end(), std::back_insert_iterator<Array_1401254E0>(tAdded));
    sub_00000001403C6800(tOld.begin(), tOld.end(), tNew.begin(), tNew.end(), std::back_insert_iterator<Array_1401254E0>(tRemoved));
    unsigned long long nChanges = tRemoved.size();
    for (const D2TradeItemStrc& tItem : tRemoved)
    {
        D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, tItem.nId);
        D2_ASSERT(pItem);
        ITEMS_SetFlag5C(pItem, true);
        D2PathPointStrc tPosition;
        tPosition.X = (unsigned short)UNITS_GetX(pItem);
        tPosition.Y = (unsigned short)UNITS_GetY(pItem);
        sub_0000000140347120(pGame, pPlayer, pItem, 0x20, 4, 0, 1, 0, tPosition);
        ITEMS_SetFlag5C(pItem, false);
    }
    nChanges += tAdded.size();
    for (const D2TradeItemStrc& tItem : tAdded)
    {
        D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, tItem.nId);
        D2_ASSERT(pItem);
        D2PathPointStrc tPosition;
        tPosition.X = tItem.nX;
        tPosition.Y = tItem.nY;
        sub_0000000140347120(pGame, pPlayer, pItem, tItem.nCmd | 1, 2, 0, 1, 0, tPosition);
    }
    return nChanges;
}
