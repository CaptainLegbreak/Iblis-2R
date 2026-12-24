#include "D2Assert.h"
typedef unsigned char uint8_t;
struct D2ActiveRoomStrc;
struct D2UnitStrc;

struct D2DynamicPathStrc
{
    char unk0x00[0x10];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char unk0x14[0x70 - 0x14];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int nClassId;                           // 0x04
    unsigned int nUnitId;                   // 0x08
    char unk0x0C[0x38 - 0x0C];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0x158 - 0x40];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2GameStrc
{
    char p00[0x106];
    unsigned char nVersion;                 // 0x106
    char p107[0x2230 - 0x107];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct Level_14047ABD0
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomEx_14047ABD0
{
    char unk0x00[0x90];
    Level_14047ABD0* pLevel;                // 0x90
};
struct Room_14047ABD0
{
    char unk0x00[0x18];
    RoomEx_14047ABD0* pRoomEx;              // 0x18
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
int sub_00000001403B6880(D2UnitStrc* pUnit, int nArg2, int nArg3, void* pArg4, int* pArg5, int* pArg6, int* pArg7);   // 0x00000001403B6880
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_0000000140430EA0(void* pGame, void* pSource, void* pUnused3, void* pUnused4, D2UnitStrc* pUnit, int nSkill, unsigned short nArg);   // 0x0000000140430EA0

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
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

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->nUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

// The object a skill is aimed at: the unit in the path, or the one whose id the path keeps in place of a position.
inline D2UnitStrc* GetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    auto nWord = reinterpret_cast<unsigned long long>(pPath->pTargetUnit);
    D2UnitStrc* pTarget = reinterpret_cast<D2UnitStrc*>(nWord != reinterpret_cast<unsigned long long>(pUnit) ? nWord : 0);
    if (!pTarget && pPath->nTargetY == 2)
        pTarget = FindUnit(pGame, 2, pPath->nTargetX);
    return pTarget;
}

inline bool IsInTown(D2ActiveRoomStrc* pRoom)
{
    switch (reinterpret_cast<Room_14047ABD0*>(pRoom)->pRoomEx->pLevel->nLevelId)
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

// Summons the skill's monster at the targeted object, unless that object stands in a town.
// 0x000000014047ABD0
int sub_000000014047ABD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId)
{
    if (!sub_000000014006CD90(pGame->nVersion, nSkillId))
        return 0;
    int nMode;
    const int nMonsterId = sub_00000001403B6880(pUnit, 0, nSkillId, reinterpret_cast<void*>(1), &nMode, nullptr, nullptr);
    if (nMonsterId < 0)
        return 0;
    D2UnitStrc* pTarget = GetTarget(pGame, pUnit);
    if (!pTarget)
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
    if (!pRoom || IsInTown(pRoom))
        return 0;
    sub_0000000140430EA0(pGame, UNITS_GetRoom(pTarget), pTarget, pTarget, pTarget, (short)nMonsterId, 0);
    return 1;
}
