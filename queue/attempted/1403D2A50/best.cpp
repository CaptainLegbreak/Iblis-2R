// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x24];
    D2SeedStrc tSeed;                       // 0x028
    char unk0x30[0x118];
    UnitEvent* pLinkedUnits;                // 0x148
};

struct D2GameStrc
{
    char unk0x00[0x170];
    int frame;                              // 0x170
};

struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x37];
    UnitEvent* next;                        // 0x38
};
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020

inline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    if (pUnit)
    {
        UnitEvent* pNext;
        for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
        {
            pNext = pEvent->next;
            if (pEvent->type == nType)
                sub_0000000140335020(pGame, pEvent);
        }
    }
}

struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    unsigned long long unk0x20;             // 0x20
    unsigned long long unk0x28;             // 0x28
};
struct D2MonStatsTxt
{
    char unk0x00[0x94];
    short nRange;                           // 0x94
    char unk0x96[0x4];
    short nAttackChance;                    // 0x9A
    char unk0x9C[0x4];
    short nTacticChance;                    // 0xA0
    char unk0xA2[0x4];
    unsigned char nTactic;                  // 0xA6
};
struct D2AiTickParamStrc
{
    char unk0x00[0x28];
    const D2MonStatsTxt* pRecord;           // 0x28
};
int sub_00000001403CFB30(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001403CFB30
D2UnitStrc* sub_0000000140485FC0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam, int* pFirst, int* pSecond, void* pArg, int (*pfnFilter)(D2UnitStrc*, D2UnitStrc*));   // 0x0000000140485FC0
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001402CADB0
int sub_000000014042CD00(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nDistance, int nFlag);   // 0x000000014042CD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, int nArg5, int nArg6, int nArg7);   // 0x0000000140336780
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pChange);   // 0x00000001403E5120
int sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nArg3);   // 0x00000001403E4A40
int sub_000000014042C800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nArg5, int nArg6, unsigned char nSteps, unsigned short nArg8);   // 0x000000014042C800

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}

inline unsigned int SEED_RollPercentage(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed) % 100;
}

inline void AITACTICS_Reschedule(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    EVENT_DeleteEvent(pGame, pUnit, 2);
    EVENT_SetEvent(pGame, pUnit, 2, pGame->frame + (nFrames ? nFrames : 1), 0, 0, 0);
}

inline int AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget)
{
    ModeChange tChange;
    sub_00000001403E5120(pUnit, nMode, &tChange);
    tChange.pTarget = pTarget;
    return sub_00000001403E4A40(pGame, &tChange, 1);
}

inline int AITACTICS_WalkToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps)
{
    if (!nSteps)
        nSteps = 1;
    return sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, nSteps, 0);
}

// AI of a monster that keeps its distance: now and then a step aside in melee, an attack within its range, else closer.
// 0x00000001403D2A50
void sub_00000001403D2A50(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const D2MonStatsTxt* pRecord = pAiTickParam->pRecord;
    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
    int nFirst;
    int nSecond;
    D2UnitStrc* pTarget = sub_0000000140485FC0(pGame, pUnit, pAiTickParam, &nFirst, &nSecond, nullptr, sub_00000001403CFB30);
    if (!pTarget)
    {
        sub_000000014042C5B0(pGame, pUnit, 25);
        return;
    }
    const int bInMelee = sub_0000000140283680(pUnit, pTarget, 0, nullptr);
    const int nDistance = UNITS_GetDistanceToOtherUnit(pUnit, pTarget);
    if (bInMelee && static_cast<int>(SEED_RollPercentage(pSeed)) < pRecord->nTacticChance && sub_000000014042CD00(pGame, pUnit, pTarget, pRecord->nTactic, 1))
    {
        AITACTICS_Reschedule(pGame, pUnit, 25);
        return;
    }
    if (nDistance < pRecord->nRange && static_cast<int>(SEED_RollPercentage(pSeed)) < pRecord->nAttackChance && AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget))
        return;
    if (nDistance >= pRecord->nRange && AITACTICS_WalkToTarget(pGame, pUnit, pTarget, static_cast<unsigned char>(nDistance - pRecord->nRange)))
        return;
    sub_000000014042C5B0(pGame, pUnit, 10);
}
