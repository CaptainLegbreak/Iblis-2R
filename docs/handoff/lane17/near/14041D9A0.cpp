#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x2230];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
struct D2ItemOwnerStrc
{
    void* pOwnerData;                       // 0x00
};
struct D2ItemDataStrc
{
    char p00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char p1C[0x84];
    D2ItemOwnerStrc tOwner;                 // 0xA0
};
struct TradeItem
{
    unsigned int nItemId;                   // 0x00
    int nClassId;                           // 0x04
    unsigned int dwItemFlags;               // 0x08
    int nUnk0C;                             // 0x0C
};
struct TradeItems
{
    char p00[0x18];
    TradeItem* pItems;                      // 0x18
    unsigned long long nItems;              // 0x20

    TradeItem* begin() const { return pItems; }
    TradeItem* end() const { return pItems + nItems; }
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x4];
    D2ItemDataStrc* pItemData;              // 0x010
    char p18[0x140];
    D2UnitStrc* pListNext;                  // 0x158
};
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

inline int GetClassId(D2UnitStrc* pUnit) { return pUnit->dwClassId; }
inline int GetClassId2(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwClassId : -1; }
inline unsigned int CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (!pItem |\
| pItem->dwUnitType != 4 |\
| !pItem->pItemData) return 0; return pItem->pItemData->dwItemFlags & nFlag;
}
inline unsigned int GetItemFlags(D2UnitStrc* pItem)
{
    return pItem->pItemData ? pItem->pItemData->dwItemFlags : 0;
}

inline D2ItemOwnerStrc* GetOwner(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem->dwUnitType == 4);
    return pItem->pItemData ? &pItem->pItemData->tOwner : nullptr;
}

inline void* GetOwnerData(D2UnitStrc* pItem)
{
    D2ItemOwnerStrc* pOwner = GetOwner(pItem);
    return pOwner ? pOwner->pOwnerData : nullptr;
}

// 0x000000014041D9A0
bool sub_000000014041D9A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pUnused, TradeItems* pIn)
{ TradeItems* pTrade = pIn;
    TradeItem* p = pTrade->pItems; TradeItem* pEnd = p + pTrade->nItems; for (; p != pEnd; ++p)
    {
        const TradeItem& t = *p;
        D2UnitStrc* pItem = FindUnit(pGame, 4, t.nItemId);
        if (!pItem)
            return false;
        if (CheckItemFlag(pItem, 0x10) && ((GetItemFlags(pItem) ^ t.dwItemFlags) & 0x15004B10))
            return false;
        if (t.nClassId != GetClassId(pItem))
            return false;
        if (GetOwnerData(pItem) != sub_000000014027D6D0(pPlayer))
            return false;
    }
    return true;
}
