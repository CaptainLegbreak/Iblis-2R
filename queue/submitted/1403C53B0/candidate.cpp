#include <algorithm>
#include <cstring>
#include "D2Assert.h"

namespace {
// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown
// type. The game keeps the lists in the order players, monsters, objects, items, missiles.
struct D2UnitStrc;
struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};

__declspec(noinline)
// 0x000000014032BC10
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

struct D2ItemDataStrc
{
    char p000[0x18];
    unsigned int dwItemFlags;               // 0x018
    char p01C[0x84];
    void* pParentInv;                       // 0x0A0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    unsigned int dwClassId;                 // 0x004
    unsigned int dwUnitId;                  // 0x008
    int dwAnimMode;                         // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char p018[0x140];
    D2UnitStrc* pListNext;                  // 0x158
};

struct D2TradeItemStrc
{
    unsigned int nItemId;                   // 0x00
    unsigned int nClassId;                  // 0x04
    unsigned int dwFlags;                   // 0x08
    unsigned short nX;                      // 0x0C
    unsigned short nY;                      // 0x0E
};

struct D2TradeStrc
{
    char p00[0x18];
    D2TradeItemStrc* pItems;                // 0x18
    unsigned long long nItems;              // 0x20
};
struct D2ClientStrc;

inline D2UnitStrc* ITEMS_FindServerItem(D2GameStrc* pGame, unsigned int nItemId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_000000014032BC10(4, pGame, nItemId);
    if (ppList)
    {
        for (D2UnitStrc* pItem = *ppList; pItem; pItem = pItem->pListNext)
            if (pItem->dwUnitId == nItemId)
                return pItem;
    }
    return nullptr;
}

inline unsigned int ITEMS_IsIdentified(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & 0x10;
    return 0;
}
}
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970

inline void* ITEMS_GetParentInventory(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem->dwUnitType == 4);
    void** ppParentInv = pItem->pItemData ? &pItem->pItemData->pParentInv : nullptr;
    return ppParentInv ? *ppParentInv : nullptr;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFF;
    return pUnit->dwClassId;
}

inline bool PLRTRADE_IsWrongItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, const D2TradeItemStrc& tItem)
{
    D2UnitStrc* pItem = ITEMS_FindServerItem(pGame, tItem.nItemId);
    if (!pItem)
        return true;
    if (ITEMS_IsIdentified(pItem) && ((pItem->pItemData->dwItemFlags ^ tItem.dwFlags) & 0x15004B10))
        return true;
    if (UNITS_GetClassId(pItem) != tItem.nClassId)
        return true;
    if (ITEMS_GetParentInventory(pItem) != sub_0000000140236970(pPlayer))
        return true;
    return false;
}

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// non-original: a parameter passed as a small class. It keeps the parameter's home slot free, which the original's layout has.
template<class T> struct ParamBox
{
    T value;
    __forceinline ParamBox(T x) : value(x) {}
};

// Says whether every item that a player offers is still theirs, of the same kind and in the same state.
// 0x00000001403C53B0
bool sub_00000001403C53B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2ClientStrc* pClient, ParamBox<D2TradeStrc*> tTrade)
{
    D2UnitStrc* pOwner = pPlayer;
    DroppedBuffer(3);
    return std::none_of(tTrade.value->pItems, tTrade.value->pItems + tTrade.value->nItems, [&](const D2TradeItemStrc& tItem) { return PLRTRADE_IsWrongItem(pGame, pOwner, tItem); });
}
