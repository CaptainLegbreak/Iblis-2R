#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    char unk0x00C[0x158 - 0xC];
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
struct D2PlayerPetEntryStrc
{
    unsigned char nFlags;                   // 0x00
    char unk0x01[3];
    unsigned int nUnitId;                   // 0x04
    char unk0x08[0x10];
    D2PlayerPetEntryStrc* pNext;            // 0x18
};
struct D2PlayerPetListStrc
{
    D2PlayerPetEntryStrc* pEntries;           // 0x00
};

// The link knew which registers this callee leaves alone, so its verified body stands in this unit.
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

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_000000014032BC10(nUnitType, pGame, nUnitGUID);
    if (!ppUnit)
        return nullptr;
    D2UnitStrc* pUnit = *ppUnit;
    while (pUnit)
    {
        if (pUnit->dwUnitId == nUnitGUID)
            return pUnit;
        pUnit = pUnit->pListNext;
    }
    return nullptr;
}

// Calls a function for every living pet of a player's pet list.
// 0x0000000140319D20
void sub_0000000140319D20(D2GameStrc* pGame, D2UnitStrc* pOwner, void (*pfnCallback)(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, void* pArg), void* pArg, D2PlayerPetListStrc* pList)
{
    D2PlayerPetEntryStrc* pEntry = pList->pEntries;
    while (pEntry)
    {
        D2PlayerPetEntryStrc* pNext = pEntry->pNext;
        if (!(pEntry->nFlags & 1))
        {
            D2UnitStrc* pPet = SUNIT_GetServerUnit(pGame, 1, pEntry->nUnitId);
            if (pPet)
                pfnCallback(pGame, pOwner, pPet, pArg);
        }
        pEntry = pNext;
    }
}
