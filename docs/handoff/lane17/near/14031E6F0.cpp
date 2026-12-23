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
struct D2ItemDataStrc
{
    char p00[0x14];
    unsigned int dwCommandFlags;            // 0x14
    unsigned int dwItemFlags;               // 0x18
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

inline D2ItemDataStrc* GetItemData(D2UnitStrc* pItem)
{
    return pItem && pItem->dwUnitType == 4 ? pItem->pItemData : nullptr;
}
inline unsigned int CheckCommandFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    return pItem->pItemData ? pItem->pItemData->dwCommandFlags & nFlag : 0;
}
inline unsigned int CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (!pItem |\
| pItem->dwUnitType != 4) return 0; D2ItemDataStrc* pData = pItem->pItemData; if (pData) return pData->dwItemFlags & nFlag; return 0;
}

// 0x000000014031E6F0
int sub_000000014031E6F0(D2GameStrc* pGame, unsigned int nItemId)
{
    D2UnitStrc* pItem = FindUnit(pGame, 4, nItemId);
    if (!pItem |\
| pItem->dwUnitType != 4)
        return 1;
    if (CheckCommandFlag(pItem, 1))
        return 1;
    if (CheckItemFlag(pItem, 0x20))
        return 1;
    return 0;
}
