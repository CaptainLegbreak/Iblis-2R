// After Iblis-Codex's AITACTICS_MoveToTarget (1.14d, Source/D2Game/Ai/AiTactics.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

struct D2DynamicPathStrc
{
    char unk0x00[0xBF];
    unsigned char nStepNum;                 // 0xBF
};
struct D2AiControlStrc
{
    char unk0x00[0x38];
    unsigned short nAiFlags;                // 0x38
};
struct D2MonsterVelocityStrc
{
    char unk0x00[0x20];
    void* pVelocity;                        // 0x20
    unsigned char nVelocity;                // 0x28
};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
    D2MonsterVelocityStrc* pVelocityParams; // 0x40
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char p01[0x37];
    UnitEvent* next;                        // 0x38
};
struct D2StatListExStrc
{
    char _unk0x000[0x1C];
    int dwFlags;                            // 0x1C
    char _unk0x020[0xB30 - 0x20];
    unsigned int StatFlags[1];              // 0xB30: one bit per states.txt row
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                               // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x08];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0x48];
    D2StatListExStrc* stats;                // 0x88
    char unk0x90[0xB8];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nDataSet;                 // 0x1BD
};
struct D2GameStrc;
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x;                                  // 0x18
    int y;                                  // 0x1C
    unsigned char direction, event;         // 0x20
    unsigned short pad22;
    int velocity;                           // 0x24
    unsigned char distance, pad29;          // 0x28
    unsigned short pad2A;
};
struct D2DataTablesStrc
{
    char _unk0x000[0x2D0];
    int nFlagCount;                         // 0x2D0: states.txt rows
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x00000001403E5120
int sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x00000001403E4A40
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x000000014042CEE0
void sub_000000014042C5B0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x000000014042C5B0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet)
{
    D2_ASSERT(nDataSet >= 1 && nDataSet <= 3);
    return g_aDataTables[nDataSet].pDataTables;
}
inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    const int nType = pUnit ? pUnit->dwUnitType : 6;
    switch (nType)
    {
    case 0:
    case 1:
    case 3:
        if (nState < DATATBLS_GetDataTables(pUnit->nDataSet)->nFlagCount)
        {
            D2StatListExStrc* pStatList = pUnit->stats;
            if (pStatList && pStatList->dwFlags < 0)
                return (pStatList->StatFlags[nState >> 5] & (1 << (nState & 31))) != 0;
        }
        break;
    }
    return 0;
}
inline void D2GAME_MONSTERMODE_ResetVelocityParams(D2UnitStrc* pUnit)
{
    D2MonsterVelocityStrc* pParams = (pUnit->dwUnitType == 1 && pUnit->pMonsterData) ? pUnit->pMonsterData->pVelocityParams : 0;
    pParams->pVelocity = 0;
    pParams->nVelocity = 0;
}
inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}
inline void PATH_SetStepNum(D2DynamicPathStrc* pPath, unsigned char nSteps)
{
    if (pPath)
    {
        unsigned char nStep = nSteps - 1;
        pPath->nStepNum = nStep <= 18 ? nStep : 0;
    }
}
inline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->next;
        if (pEvent->type == nType)
            sub_0000000140335020(pGame, pEvent);
    }
}
inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return 0;
}
inline void AIUTIL_ToggleAiControlFlag(D2AiControlStrc* pAiControl, unsigned short nFlag, int bSet)
{
    if (bSet)
        pAiControl->nAiFlags |= nFlag;
    else
        pAiControl->nAiFlags &= ~nFlag;
}
inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}
inline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return SEED_RollRandomNumber(&pUnit->pSeed) % 100;
}

// Starts a monster moving to a unit or a point; when it can't, it stops thinking, flags its AI or wanders off.
// 0x000000014042C800
int AITACTICS_MoveToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned char nFlags)
{
    int nNewMode = nMode;

    if (nNewMode == 15 && STATES_CheckState(pUnit, 60))
    {
        D2GAME_MONSTERMODE_ResetVelocityParams(pUnit);
        nNewMode = 2;
    }

    PATH_SetStepNum(UNITS_GetDynamicPath(pUnit), bStep);

    ModeChange modeChange;
    sub_00000001403E5120(pUnit, nNewMode, &modeChange);

    if (pTarget)
    {
        modeChange.target = pTarget;
    }
    else
    {
        modeChange.x = nX;
        modeChange.y = nY;
    }

    int nResult = sub_00000001403E4A40(pGame, &modeChange, 1);
    if (!nResult)
    {
        if (nFlags & 4)
            EVENT_DeleteEvent(pGame, pUnit, 2);

        if (nFlags & 1)
        {
            D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
            if (pAiControl)
                AIUTIL_ToggleAiControlFlag(pAiControl, 0x40, 1);
        }

        if (nFlags & 2)
        {
            nResult = 1;
            if (AI_RollPercentage(pUnit) < 70)
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 4);
            else
                sub_000000014042C5B0(pGame, pUnit, 10);
        }
    }

    return nResult;
}
