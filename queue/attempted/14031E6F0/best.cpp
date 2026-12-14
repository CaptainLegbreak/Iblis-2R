#include "D2Assert.h"

struct D2ItemDataStrc
{
    char _unk0x00[0x14];
    unsigned int dwFlags14;                 // 0x14
    unsigned int dwItemFlags;               // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    unsigned int dwUnitId;                  // 0x08
    char _unk0x0C[0x10 - 0x0C];
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x158 - 0x18];
    D2UnitStrc* pListNext;                  // 0x158
};

struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};

// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

// Returns false only when the GUID names an item that has item data with neither flag 0x1 at +0x14
// nor item flag 0x20 set; true otherwise, including when no such item is found.
// 0x000000014031E6F0
int sub_000000014031E6F0(D2GameStrc* pGame, unsigned int nItemGUID)
{
    D2_ASSERT(pGame);

    D2UnitStrc** ppBucket = sub_0000000140377260(4, pGame, nItemGUID);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->dwUnitId == nItemGUID)
            {
                if (pUnit->dwUnitType != 4)
                {
                    return 1;
                }
                if (pUnit->pItemData && ((pUnit->pItemData->dwFlags14 & 1) || (pUnit->pItemData->dwItemFlags & 0x20)))
                {
                    return 1;
                }
                return 0;
            }
        }
    }
    return 1;
}
