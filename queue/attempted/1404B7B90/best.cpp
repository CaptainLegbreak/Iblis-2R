#include "D2Assert.h"
// Returns a monster's owner unit (a player or a monster, by the owner type and GUID in its monster data), or null.
namespace {
struct D2UnitStrc;
struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
    D2UnitStrc* pSpecialList;           // 0x3630
};

// The verified bucket helper, defined here so the compiler knows which registers it keeps (LTCG did).
__declspec(noinline)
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

struct D2MonsterDataStrc
{
    char _unk0x00[0x48];
    int nOwnerGUID;                         // +0x48
    int nOwnerType;                         // +0x4C  0 none, 1 player, 2 monster
};

struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    char unknown04[4];
    int dwUnitId;                           // +0x08
    char unknown0c[4];
    D2MonsterDataStrc* pMonsterData;        // +0x10
    char unknown18[0x158 - 0x18];
    D2UnitStrc* nextBucket;                 // +0x158
};

// LTCG inlined this (0x00000001403772D0) into the function below.
inline D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id)
{
    D2_ASSERT(game);
    D2UnitStrc** list;
    if (type == 5)
        list = &game->pSpecialList;
    else
        list = sub_0000000140377260(type, game, static_cast<unsigned>(id));
    if (list)
    {
        for (auto unit = *list; unit; unit = unit->nextBucket)
            if (unit->dwUnitId == id)
                return unit;
    }
    return nullptr;
}

// 0x00000001404B7B90
D2UnitStrc* sub_00000001404B7B90(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData->nOwnerType)
        return nullptr;
    switch (pMonsterData->nOwnerType)
    {
    case 1:
        return sub_00000001403772D0(pGame, 0, pMonsterData->nOwnerGUID);
    case 2:
        return sub_00000001403772D0(pGame, 1, pMonsterData->nOwnerGUID);
    }
    return nullptr;
}
}
