#include "D2Assert.h"

struct D2UnitStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc;
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
};
struct D2MonsterDataStrc
{
    char unk0x00[0x68];
    int nState;                             // 0x68
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                           // 0x08
    int mode;                               // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short nAiParam1[3];                     // 0x90
    short nAiParam2[3];                     // 0x96
    short nAiParam3[3];                     // 0x9C
    short nAiParam4[3];                     // 0xA2
    short nAiParam5[3];                     // 0xA8
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x8];
    unsigned char nDifficulty;              // 0x38
};
void sub_00000001403D47E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001403D47E0
int AITACTICS_MoveToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the third argument is the unit to walk to, passed whole in r8

inline void AITACTICS_WalkToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
void sub_00000001402EEF70(D2GameStrc* pGame, D2UnitStrc* pUnit, AiCommand* pCommand);   // 0x00000001402EEF70
// iblis: differs the same command record, seen through the type this unit names

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    union
    {
        unsigned long long lSeed;
        D2SeedStrc tSeed;
    } tValue;
    tValue.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tValue.tSeed.nHighSeed;
    pSeed->nLowSeed = tValue.tSeed.nLowSeed;
    return pSeed->nLowSeed;
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    void* pReserved20;                      // 0x20
    void* pReserved28;                      // 0x28
};
void sub_000000014038CB80(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x000000014038C4A0

inline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, &tModeChange);
    tModeChange.target = pTarget;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}

inline int AIUTIL_IsGettingHit(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return 0;
    const int nAiState = pUnit->pMonsterData->nState;
    return nAiState == 3 || nAiState == 19;
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline int UNIT_GetType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline unsigned int UNIT_GetId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFF;
    return pUnit->dwUnitId;
}

inline void AIGENERAL_CallMinions(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2UnitStrc* pTarget)
{
    AiCommand tCommand;
    tCommand.nCommand = 1;
    tCommand.nTargetType = UNIT_GetType(pTarget);
    tCommand.y = UNIT_GetId(pTarget);
    sub_00000001402EEF70(pGame, pUnit, &tCommand);
}

// The turn of a leader: when it is hit it calls its followers onto the target; near the target it strikes, else it walks up,
// each by chance, and otherwise it waits.
// 0x000000014045D640
void sub_000000014045D640(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* const pTarget = pAiTickParam->pTarget;
    D2SeedStrc* const pSeed = UNITS_GetSeed(pUnit);
    const D2MonStatsTxt* const pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    if (AIUTIL_IsGettingHit(pUnit))
    {
        AIGENERAL_CallMinions(pGame, pUnit, pTarget);
        if (bCombat)
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    if (bCombat)
    {
        if (SEED_RollLimitedRandomNumber(pSeed, 100) < pMonStatsTxt->nAiParam1[nDifficulty])
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        sub_00000001403D47E0(pGame, pUnit, pMonStatsTxt->nAiParam3[nDifficulty]);
        return;
    }
    if (SEED_RollLimitedRandomNumber(pSeed, 100) < pMonStatsTxt->nAiParam2[nDifficulty])
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    sub_00000001403D47E0(pGame, pUnit, pMonStatsTxt->nAiParam4[nDifficulty]);
}
