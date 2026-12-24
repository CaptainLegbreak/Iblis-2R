#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x2129];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
struct D2DynamicPathStrc
{
    char p00[0x10];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char p14[0x5C];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2LevelStrc
{
    char p00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char p00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;              // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x2C];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char p40[0x118];
    D2UnitStrc* pListNext;                  // 0x158
};
void* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001403B6880(D2UnitStrc* pUnit, int nArg2, int nArg3, void* pArg4, int* pArg5, int* pArg6, int* pArg7);   // 0x00000001403B6880
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_0000000140430EA0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, D2UnitStrc* pUnit, int nMonster, short nFlags);   // 0x0000000140430EA0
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

inline D2UnitStrc* GetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit != pUnit ? pPath->pTargetUnit : nullptr;
    if (!pTarget)
    {
        if (pPath->nTargetY != 2)
            return nullptr;
        return FindUnit(pGame, 2, pPath->nTargetX);
    }
    return pTarget;
}

inline int GetLevelId(D2ActiveRoomStrc* pRoom)
{
    return pRoom->pDrlgRoom->pLevel->nLevelId;
}

inline bool IsTown(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}

// 0x000000014047ABD0
int sub_000000014047ABD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill)
{
    if (!sub_000000014006CD90(pGame->nItemsTxtVersion, nSkill))
        return 0;
    int nUnused;
    const int nMonster = sub_00000001403B6880(pUnit, 0, nSkill, nullptr, &nUnused, nullptr, nullptr);
    if (nMonster < 0)
        return 0;
    D2UnitStrc* pTarget = GetTarget(pGame, pUnit);
    if (!pTarget)
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
    if (!pRoom |\
| IsTown(GetLevelId(pRoom)))
        return 0;
    sub_0000000140430EA0(pGame, UNITS_GetRoom(pTarget), 0, 0, pTarget, static_cast<short>(nMonster), 0);
    return 1;
}
