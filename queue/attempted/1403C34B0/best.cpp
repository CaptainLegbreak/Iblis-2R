#include "D2Assert.h"
#include <new>
#include <string.h>

struct D2UnitStrc;

struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02
};

// One place an item can be: on the ground, in a grid, on the body or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    ItemPosition(D2UnitStrc* pItem);
    ItemPosition(void*, char) {}            // left empty
};

struct D2ItemDataStrc
{
    char unk0x00[0x54];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
};

struct D2DynamicPathStrc
{
    unsigned short unk0x00;
    unsigned short nX;                      // 0x02
    unsigned short unk0x04;
    unsigned short nY;                      // 0x06
    int unk0x08;
    int unk0x0C;
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char unk0x040[0x118];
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

struct Array_1401254E0;
void sub_00000001401254E0(Array_1401254E0* pThis, unsigned long long nRequired);   // 0x00000001401254E0
struct GrowArray_1400D6190;
void* sub_00000001400D6190(GrowArray_1400D6190* pArray, unsigned long long nMinimum);   // 0x00000001400D6190
struct ByteArray_00000001402206E0;
void sub_00000001402206E0(ByteArray_00000001402206E0* pArray, unsigned char* pDest);   // 0x00000001402206E0
// iblis: differs called with this source file's own structures

struct Element_1401254E0
{
    unsigned long long a, b;
};

struct PositionArray
{
    ItemPosition* pData;                    // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ItemPosition& operator[](unsigned long long nIndex) { return pData[nIndex]; }
    ItemPosition& back() { return pData[nCount - 1]; }
    __forceinline void push_back(const ItemPosition& tValue)
    {
        const unsigned long long nIndex = &tValue - pData;
        if (nCount == nCapacity)
            sub_00000001401254E0(reinterpret_cast<Array_1401254E0*>(this), nCapacity + 1);
        Element_1401254E0* pDest = reinterpret_cast<Element_1401254E0*>(&pData[nCount]);
        const Element_1401254E0* pSource = reinterpret_cast<const Element_1401254E0*>(&tValue);
        if (nIndex < nCount)
            *pDest = reinterpret_cast<Element_1401254E0*>(pData)[nIndex];
        else
            *pDest = *pSource;
        ++nCount;
    }
};

struct ItemIdArray
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            void* pMemory = sub_00000001400D6190(reinterpret_cast<GrowArray_1400D6190*>(this), nRequired);
            sub_00000001402206E0(reinterpret_cast<ByteArray_00000001402206E0*>(this), static_cast<unsigned char*>(pMemory));
            bNotOwned = 0;
            pData = static_cast<int*>(pMemory);
        }
    }
    __forceinline void push_back(const int& nValue)
    {
        const unsigned long long nIndex = &nValue - pData;
        if (nCount == nCapacity)
            reserve(nCapacity + 1);
        if (nIndex < nCount)
            new (&pData[nCount]) int(pData[nIndex]);
        else
            new (&pData[nCount]) int(nValue);
        ++nCount;
    }
};

template<class T>
struct TradeArray
{
    T* pData;                               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    T* begin() { return pData; }
    T* end() { return pData + nCount; }
};

struct D2TradeItemStrc
{
    int nItemId;                            // 0x00
    char p04[0xC];
};

struct D2TradeWantedStrc
{
    int nItemId;                            // 0x00
    char p04[0x8];
    unsigned short nX;                      // 0x0C
    unsigned short nY;                      // 0x0E
    int nParentId;                          // 0x10
};

struct D2TradePlaceStrc
{
    int nItemId;                            // 0x00
    unsigned char nPlace;                   // 0x04
    unsigned char nBodyLoc;                 // 0x05
    unsigned char nPage;                    // 0x06
    unsigned short nX;                      // 0x08
    unsigned short nY;                      // 0x0A
};

struct D2TradeStrc
{
    int nTradeId;                           // 0x00
    int nPlayerTradeId;                     // 0x04
    int nUnitGUID;                          // 0x08
    unsigned int nGold;                     // 0x0C
    int nAccepted;                          // 0x10
    int nUnk14;                             // 0x14
    TradeArray<D2TradeItemStrc> tOffered;   // 0x18
    TradeArray<D2TradeItemStrc> tShown;     // 0x30
    TradeArray<D2TradeWantedStrc> tWanted;  // 0x48
    TradeArray<D2TradePlaceStrc> tPlaces;   // 0x60
};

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

inline unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0xFF;
        return pItem->pItemData->nInvPage;
    }
    return 0xFF;
}

inline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0;
        return pItem->pItemData->nBodyLoc;
    }
    return 0;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticX;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->nX;
    return 0;
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticY;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->nY;
    return 0;
}

// Where the item is now.
__forceinline ItemPosition::ItemPosition(D2UnitStrc* pItem)
{
    nMode = pItem->mode;
    nPage = ITEMS_GetInvPage(pItem);
    tPoint.X = static_cast<unsigned short>(UNITS_GetXPosition(pItem));
    tPoint.Y = static_cast<unsigned short>(UNITS_GetYPosition(pItem));
    nBodyLoc = ITEMS_GetBodyLoc(pItem);
}

// non-original: the empty loops leave no code; both halves of a point are read before the place is written.
// A place in a grid of the inventory.
struct GridPosition : ItemPosition
{
    __forceinline GridPosition(int nItemPage, unsigned short nX, unsigned short nY) : ItemPosition(nullptr, 0)
    {
        for (int nOnce = 1; nOnce; --nOnce) {}
        nMode = 0;
        nPage = nItemPage;
        tPoint.X = nX;
        tPoint.Y = nY;
        nBodyLoc = 0;
    }
};
// A place on the body.
struct BodyPosition : ItemPosition
{
    __forceinline BodyPosition(int nItemLoc) : ItemPosition(nullptr, 0)
    {
        for (int nOnce = 1; nOnce; --nOnce) {}
        nMode = 1;
        nPage = 0xFF;
        tPoint.X = (unsigned short)nItemLoc;
        tPoint.Y = 0;
        nBodyLoc = nItemLoc;
    }
};
// A place in the belt.
struct BeltPosition : ItemPosition
{
    __forceinline BeltPosition(unsigned short nSlot) : ItemPosition(nullptr, 0)
    {
        for (int nOnce = 1; nOnce; --nOnce) {}
        nMode = 2;
        nPage = 0xFF;
        tPoint.X = nSlot;
        tPoint.Y = 0;
        nBodyLoc = 0;
    }
};
// Lists where the items of a trade are now, and where they go: the player's own that move, the ones offered, and the ones
// wanted from the other side. False when an item is gone, lies outside the inventory or gets an impossible place.
// 0x00000001403C34B0
bool sub_00000001403C34B0(D2GameStrc* pGame, D2TradeStrc* pTrade, PositionArray* pFrom, ItemIdArray* pFromIds, PositionArray* pTo, ItemIdArray* pToIds)
{
    for (const D2TradePlaceStrc& tPlace : pTrade->tPlaces)
    {
        D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, tPlace.nItemId);
        if (!pItem)
            return false;
        pFrom->push_back(ItemPosition(pItem));
        if (pFrom->back().nMode != 1 && pFrom->back().nMode != 2 && (pFrom->back().nMode != 0 || pFrom->back().nPage != 0))
            return false;
        const int nFromId = tPlace.nItemId;
        pFromIds->push_back(nFromId);
        switch (tPlace.nPlace)
        {
        case 0:
        {
            if (tPlace.nPage != 0)
                return false;
            pTo->push_back(GridPosition(0, tPlace.nX, tPlace.nY));
            break;
        }
        case 1:
            if (tPlace.nBodyLoc == 0 || tPlace.nBodyLoc >= 13)
                return false;
            pTo->push_back(BodyPosition(tPlace.nBodyLoc));
            break;
        case 2:
            if (tPlace.nX >= 16)
                return false;
            pTo->push_back(BeltPosition(tPlace.nX));
            break;
        }
        const int nToId = tPlace.nItemId;
        pToIds->push_back(nToId);
    }
    for (const D2TradeItemStrc& tItem : pTrade->tOffered)
    {
        D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, tItem.nItemId);
        if (!pItem)
            return false;
        pFrom->push_back(ItemPosition(pItem));
        if (pFrom->back().nMode != 1 && pFrom->back().nMode != 2 && (pFrom->back().nMode != 0 || pFrom->back().nPage != 0))
            return false;
        const int nFromId = tItem.nItemId;
        pFromIds->push_back(nFromId);
    }
    for (const D2TradeWantedStrc& tWanted : pTrade->tWanted)
    {
        if (tWanted.nParentId != -1)
            continue;
        pTo->push_back(GridPosition(0, tWanted.nX, tWanted.nY));
        const int nToId = tWanted.nItemId;
        pToIds->push_back(nToId);
    }
    return true;
}
