#include "D2Assert.h"

// GFX_AiType5 (1.14d 0x0046D110 in Source/D2Client/ENGINE/Gfx.cpp, body from Iblis-Codex), D2R form: a client-side
// scavenger: next to its target it acts, close by it steps away, otherwise it goes for a corpse found further off,
// or waits and wanders.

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
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MonsterDataStrc
{
    char p00[0x48];
    int nAiTimer;                           // 0x48
    unsigned char nAiState;                 // 0x4C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char p008[4];
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x10];
    D2SeedStrc tSeed;                       // 0x028
    char p030[0x8];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char p040[0x120];
    D2UnitStrc* pRoomNext;                  // 0x160
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void* sub_0000000140112A10(D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc** ppPick, int* pnDistance);   // 0x0000000140112A10
// iblis: differs the caller tests the whole return register
int sub_0000000140113070(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x0000000140113070
void sub_0000000140112F10(D2UnitStrc* pUnit);   // 0x0000000140112F10
void sub_0000000140112AF0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140112AF0
void sub_0000000140112FC0(D2UnitStrc* pUnit);   // 0x0000000140112FC0
int GFX_StepAwayFromUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nScale, int nEvent, int nArg);   // 0x0000000140112BC0
void sub_0000000140112DA0(D2UnitStrc* pUnit, unsigned char nScale, int nEvent, int nArg);   // 0x0000000140112DA0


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
            if (sub_0000000140112A10(pUnit, pTarget, ppFound, pnDistance))
                return;
        }
    }
}


inline unsigned long long SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
}

inline int* AI_GetTimer(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    int* pTimer = &pMonsterData->nAiTimer;
    if (!pMonsterData)
        pTimer = nullptr;
    return pTimer;
}

inline unsigned char* MONSTER_GetAiState(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    unsigned char* pState = &pMonsterData->nAiState;   // the field address first, then null when there is no monster data
    if (!pMonsterData)
        pState = nullptr;
    return pState;
}

inline void AI_SetTimer(D2UnitStrc* pUnit, int nTimer)
{
    if (int* pTimer = AI_GetTimer(pUnit))
        *pTimer = nTimer;
}

inline int SEED_RollPercent(D2SeedStrc* pSeed)
{
    return (int)((unsigned int)SEED_Roll(pSeed) % 100);
}

// 0x0000000140113660
void GFX_AiType5(D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned int nDistance)
{
    if (!pUnit)
        return;

    const int nMode = pUnit->mode;
    if (nMode == 12 || nMode == 0)
        return;

    if (nDistance < 2 && sub_0000000140113070(pUnit, pTarget))
    {
        sub_0000000140112F10(pUnit);
        return;
    }

    if (nMode != 1)
        return;

    if (nDistance < 4)
    {
        GFX_StepAwayFromUnit(pUnit, pTarget, 6, 1, 0);
        return;
    }

    D2UnitStrc* pFound = nullptr;
    int nFoundDistance = 0;
    if (nDistance > 7)
        GFXUTIL_ForEachUnitInAdjacentRooms(pUnit, &pFound, &nFoundDistance);

    D2SeedStrc* pSeed = &pUnit->tSeed;
    unsigned char* pState = MONSTER_GetAiState(pUnit);
    if (!pState)
    {
        AI_SetTimer(pUnit, 32);
        sub_0000000140112FC0(pUnit);
        return;
    }

    int bDone = 0;
    if (!pFound || nDistance <= 7)
    {
        if (*pState)
        {
        Busy:
            if (SEED_RollPercent(pSeed) < 20)
                *pState = 0;
            AI_SetTimer(pUnit, 32);
            sub_0000000140112FC0(pUnit);
            bDone = 1;
        }
        else
        {
            if (SEED_RollPercent(pSeed) < 75)
            {
                AI_SetTimer(pUnit, 30);
                sub_0000000140112FC0(pUnit);
                return;
            }
            sub_0000000140112DA0(pUnit, 5, 1, 0);
            return;
        }
    }

    if (!bDone)
    {
        if (*pState)
            goto Busy;
        sub_0000000140112AF0(pUnit, pFound);
        *pState = 1;
    }
}
