#include "D2Assert.h"

extern "C" void* _ReturnAddress();
#pragma intrinsic(_ReturnAddress)
namespace Fog
{
static __declspec(noinline) const char* FOG_GetReturnAddress();
}
// The verified leaf, kept here so the compiler sees that it leaves the registers alone, as the original's
// whole-program build did.
// 0x00000001407C0760
const char* Fog::FOG_GetReturnAddress()
{
    return static_cast<const char*>(_ReturnAddress());
}
#define FOG_GetReturnAddress() Fog::FOG_GetReturnAddress()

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
struct D2MonsterDataStrc
{
    char p00[0x48];
    unsigned int nOwnerUnitId;              // 0x48
    int nOwnerKind;                         // 0x4C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x4];
    D2MonsterDataStrc* pMonsterData;        // 0x010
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

// Returns the unit a monster's data names as its owner: a player (kind 1) or a monster (kind 2).
// 0x00000001404B7B90
D2UnitStrc* sub_00000001404B7B90(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* pData = pUnit->pMonsterData;
    if (!pData)
        return nullptr;
    if (!pData->nOwnerKind)
        return nullptr;
    D2UnitStrc* pOwner = nullptr;
    switch (pData->nOwnerKind)
    {
    case 1:
        pOwner = FindUnit(pGame, 0, pData->nOwnerUnitId);
        break;
    case 2:
        pOwner = FindUnit(pGame, 1, pData->nOwnerUnitId);
        break;
    }
    return pOwner;
}
