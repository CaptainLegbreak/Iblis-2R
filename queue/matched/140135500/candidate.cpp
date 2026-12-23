#include "D2Assert.h"

// sub_0046CCD0_AiType1 (1.14d 0x0046CCD0 in Source/D2Client/ENGINE/Gfx.cpp, body from Iblis-Codex), D2R form: a
// client-side unit in mode 1 that has another live unit near it steps away from it when closer than 4, else
// wanders off at random three times in ten, else waits 5.

struct D2UnitStrc;
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char p08[0x38];
    unsigned int nNumRooms;                 // 0x40
    char p44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
struct D2DynamicPathStrc;
struct D2MonsterDataStrc
{
    char p00[0x48];
    int nAiTimer;                           // 0x48
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char p008[4];
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x10];
    unsigned int nLowSeed;                  // 0x028
    unsigned int nHighSeed;                 // 0x02C
    char p030[0x8];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char p040[0x120];
    D2UnitStrc* pRoomNext;                  // 0x160
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void* sub_00000001401347A0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc** ppBest, int* pnBest);   // 0x00000001401347A0
// iblis: differs the caller tests the whole return register
void sub_000000014026CC80(D2DynamicPathStrc* pPath, int nMask);   // 0x000000014026CC80
int GFX_StepAwayFromUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nScale, int nEvent, int nArg);   // 0x0000000140134F70
void sub_0000000140135150(D2UnitStrc* pUnit, unsigned char nScale, int nEvent, int nArg);   // 0x0000000140135150

inline int AI_GetUnitMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}

inline D2UnitStrc* UNITS_GetRoomNext(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pRoomNext;
}

inline void GFXUTIL_ForEachUnitInAdjacentRooms(D2UnitStrc* pUnit, D2UnitStrc** ppFound, int* pnDistance)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return;
    const unsigned int nNumRooms = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppRooms = pRoom->ppRoomList;
    for (unsigned int i = 0; i < nNumRooms; ++i)
    {
        D2ActiveRoomStrc* pAdjacent = ppRooms[i];
        D2_ASSERT(pAdjacent);
        for (D2UnitStrc* pTarget = pAdjacent->pUnitFirst; pTarget; pTarget = UNITS_GetRoomNext(pTarget))
        {
            if (sub_00000001401347A0(pUnit, pTarget, ppFound, pnDistance))
                return;
        }
    }
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline unsigned long long SEED_Roll(D2UnitStrc* pUnit)
{
    unsigned long long lSeed = pUnit->nHighSeed + 0x6AC690C5ull * pUnit->nLowSeed;
    pUnit->nLowSeed = static_cast<unsigned int>(lSeed);
    pUnit->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
}

inline int* AI_GetTimer(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    int* pTimer = &pMonsterData->nAiTimer;   // the field address first, then null when there is no monster data
    if (!pMonsterData)
        pTimer = nullptr;
    return pTimer;
}

// 0x0000000140135500
void sub_0000000140135500(D2UnitStrc* pUnit, D2UnitStrc* pFound, int nDistance)
{
    if (AI_GetUnitMode(pUnit) != 1)
        return;

    pFound = nullptr;
    nDistance = 0x7FFFFFFF;
    GFXUTIL_ForEachUnitInAdjacentRooms(pUnit, &pFound, &nDistance);
    if (!pFound)
        return;

    D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pUnit);
    sub_000000014026CC80(pPath, 0x3C01);
    if (nDistance < 4)
    {
        sub_000000014026CC80(pPath, 0xC01);
        if (!GFX_StepAwayFromUnit(pUnit, pFound, 4, 0xC, 0x78))
            sub_0000000140135150(pUnit, 4, 0xC, 0x78);
        return;
    }

    if ((int)((unsigned int)SEED_Roll(pUnit) % 100) < 30)
    {
        sub_0000000140135150(pUnit, 2, 1, 0);
        return;
    }

    if (int* pTimer = AI_GetTimer(pUnit))
        *pTimer = 5;
}
