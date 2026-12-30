#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x69];
    int frame;                              // 0x170
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MonStatsTxt;
struct D2AiControlStrc;
struct D2MonsterDataStrc
{
    char unk0x00[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2PathInfoStrc* pPathInfo;         // 0x40
    void* pField40;                         // 0x40
    char unk0x48[0x20];
    int nState;                             // 0x70
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x68];
    struct D2UnitStrc* pTargetUnit;         // 0x70
    char unk0x78[0x47];
    unsigned char nStepNum;                 // 0xBF
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
    int nVelocity;                          // 0x24
    unsigned char nMaxDistance;             // 0x28
};
struct D2MonStats2Txt
{
    char unk0x00[0xE];
    unsigned char nMeleeRng;                // 0x0E
};
struct D2SkillListStrc
{
    void* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[7];
    struct D2UnitStrc* pUnit;               // 0x08
    char unk0x10[8];
    int nSkillId;                           // 0x18
    char unk0x1C[0x1C];
    UnitEvent* pNext;                       // 0x38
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
    char unk0x30[0x8];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x48];
    struct D2StatListStrc* stats;           // 0x88
    char unk0x90[0x58];
    int nOwnerType;                        // 0xE8
    int nOwnerId;                           // 0xEC
    char unk0xF0[0x10];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;                 // 0x128
    int nCastId;                            // 0x12C
    char unk0x130[0x18];
    struct UnitEvent* pEvents;              // 0x148
    char unk0x150[0x6D];
    unsigned char nVersion;                 // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x00[0x68];
    short nVelocity;                        // 0x68
    short nRun;                             // 0x6A
    char unk0x6C[0x24];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x104];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x40];
    int dwAiParam[3];                       // 0x44
    struct AiCommand* pCommands;            // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int nMinionOwnerType;                   // 0x68
    int nMinionOwnerId;                     // 0x6C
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
    D2MonStats2Txt* pLinkedMonStats;        // 0x30
    unsigned char nDifficulty;              // 0x3C
};
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x, y;                               // 0x18
    unsigned char direction, event;         // 0x20
    unsigned short pad22;
    int velocity;                           // 0x24
    unsigned char distance, pad29;          // 0x28
    unsigned short pad2A;
};
struct SlotState_14038CB80;
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x000000014038C4A0
__forceinline void AITACTICS_ChangeModeAndTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.x = nX;
    tModeChange.y = nY;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
struct Game;
struct Unit;
int AITACTICS_UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    AITACTICS_UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x8];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
inline int PATH_GetXPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nXPos;
}
inline int PATH_GetYPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nYPos;
}
inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;
    default:
        if (pUnit->pPath)
            return PATH_GetXPosition(pUnit->pPath);
        return 0;
    }
}
inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;
    default:
        if (pUnit->pPath)
            return PATH_GetYPosition(pUnit->pPath);
        return 0;
    }
}
inline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nHighSeed;
    nSeed += 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed);
}
inline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed) % 100;
}

__forceinline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + (unsigned long long)pSeed->nHighSeed;
    pSeed->nHighSeed = *(unsigned int*)((char*)&nSeed + 4);
    pSeed->nLowSeed = *(unsigned int*)((char*)&nSeed + 0);
    return pSeed->nLowSeed;
}
__forceinline int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (((unsigned int)nMax - 1) & nMax)
        return SEED_Roll(pSeed) % nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}
inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}
__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTargetUnit)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.target = pTargetUnit;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}
int AITACTICS_MoveToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the same objects under the type names this unit uses
inline D2PathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pPath;
}
inline void PATH_SetStepNum(D2PathStrc* pPath, unsigned char nSteps)
{
    if (!pPath)
        return;
    if (nSteps > 0 && nSteps < 20)
        pPath->nStepNum = nSteps - 1;
    else
        pPath->nStepNum = 0;
}
inline D2PathInfoStrc* MONSTERS_GetPathInfo(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pPathInfo;
}
inline void PATHINFO_Set(D2PathInfoStrc* pPathInfo, int nPathType, int nVelocity, unsigned char nSteps)
{
    if (nPathType)
        pPathInfo->nField20 = nPathType;
    if (nVelocity)
        pPathInfo->nVelocity = nVelocity;
    if (nSteps)
    {
        if (nSteps >= 78)
            nSteps = 77;
        pPathInfo->nMaxDistance = nSteps;
    }
}
inline void AITACTICS_SetVelocity(D2UnitStrc* pUnit, int nPathType, int nVelocity, unsigned char nSteps)
{
    if (nPathType == 1)
        nPathType = 7;
    PATHINFO_Set(MONSTERS_GetPathInfo(pUnit), nPathType, nVelocity, nSteps);
}
__forceinline int AITACTICS_WalkToTargetUnitWithSteps(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps)
{
    if (!nSteps)
        nSteps = 1;
    return AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, nSteps, 0);
}
__forceinline int AITACTICS_RunToTargetUnitWithSteps(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps)
{
    if (!nSteps)
        nSteps = 1;
    return AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 15, 0, 0, nSteps, 0);
}
int sub_00000001403D4E40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, unsigned char nDistance, int nZero, short nFlags);   // 0x00000001403D4E40
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* sub_00000001403BCF90(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x00000001403BCF90
// iblis: differs the same objects under the type names this unit uses
__forceinline int AITACTICS_WalkToTargetWithRandomPathType(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps, int bDeleteEvent)
{
    int nPathType = 6;
    if (SEED_RollLimited(&pUnit->pSeed, 256) < 128)
        nPathType = 5;
    AITACTICS_SetVelocity(pUnit, nPathType, 0, nSteps);
    return AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, bDeleteEvent ? 4 : 0);
}
__forceinline int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps, int bDeleteEvent)
{
    if (!pUnit || !pTarget)
        return 0;
    if (nSteps > 5)
        AITACTICS_SetVelocity(pUnit, 0, 0, nSteps);
    return sub_00000001403D4E40(pGame, pUnit, CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget), nSteps, 1, bDeleteEvent ? 4 : 0);
}
inline int AIUTIL_IsGettingHit(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return 0;
    const int nAiState = pUnit->pMonsterData->nState;
    return nAiState == 3 || nAiState == 19;
}
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
    char unk0x29C[0xF60 - 0x29C];
    int nMonStatsTxtRecordCount;            // 0xF60
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int MONSTERS_ValidateMonsterId(unsigned char nVersion, short nMonsterId)
{
    if (nMonsterId < 0 || nMonsterId >= DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount)
        return -1;
    return nMonsterId;
}
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0xAF0 - 0x20];
    unsigned int aStates[1];                // 0xAF0
};
inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        break;
    }
    if (nState < 0 || nState >= DATATBLS_GetDataTables(UNITS_GetVersion(pUnit))->nStatesTxtRecordCount)
        return 0;
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    if (pStatList->dwFlags >= 0)
        return 0;
    return (pStatList->aStates[nState >> 5] & (1 << (nState & 31))) != 0;
}
void AITHINK_ExecuteAiFn(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int nAiState);   // 0x00000001403F5EB0
// iblis: differs the same objects under the type names this unit uses
struct MonStatsRecord;
MonStatsRecord* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
// iblis: differs the same record under the type name this unit uses
struct MonStats2Record;
MonStats2Record* sub_0000000140067150(unsigned char nVersion, int nId);   // 0x0000000140067150
// iblis: differs the same record under the type name this unit uses
struct MonStatsRecord
{
    char unk0x00[0x3C];
    unsigned char aFlags[4];                // 0x3C
};
struct MonStats2Record
{
    char unk0x00[0xF0];
    unsigned char aFlags[4];                // 0xF0
};
__forceinline int MONSTERS_CheckMonStatsFlag(unsigned char nVersion, int nMonsterId, int nFlag)
{
    MonStatsRecord* pRecord = sub_00000001400670E0(nVersion, nMonsterId);
    if (!pRecord)
        return 0;
    return pRecord->aFlags[nFlag >> 3] & (1 << (nFlag & 7));
}
__forceinline int MONSTERS_CheckMonStats2Flag(unsigned char nVersion, int nMonsterId, int nFlag)
{
    MonStats2Record* pRecord = sub_0000000140067150(nVersion, nMonsterId);
    if (!pRecord)
        return 0;
    return pRecord->aFlags[nFlag >> 3] & (1 << (nFlag & 7));
}
inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
inline UnitEvent* UNITS_GetEvents(D2UnitStrc* pUnit)
{
    return pUnit->pEvents;
}
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, int nArg5, int nArg6, int nArg7);   // 0x00000001402EC310
inline void EVENT_DeleteThinkEvents(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pEvents; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNext;
        if (pEvent->type == 2)
            sub_00000001402EB5B0(pGame, pEvent);
    }
}
inline void AIGENERAL_ClearField40(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    if (pUnit->pMonsterData)
        pUnit->pMonsterData->pField40 = nullptr;
}
int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x00000001403D5110
__forceinline int AITACTICS_WalkCloseTo(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps, int nZero, int bDeleteEvent)
{
    if (!pUnit || !pTarget)
        return 0;
    if (nSteps > 5)
        AITACTICS_SetVelocity(pUnit, 0, 0, nSteps);
    return sub_00000001403D4E40(pGame, pUnit, CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget), nSteps, nZero, bDeleteEvent ? 4 : 0);
}

// AITHINK of a mercenary's charge: a unit without the state goes back to its ordinary behaviour. With it the unit runs up to
// the target, a little faster by its monster's walk and run speeds, and strikes when it is there.
// 0x0000000140438AA0
void sub_0000000140438AA0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    const int nDistance = pAiTickParam->nTargetDistance;
    const int bCombat = pAiTickParam->bCombat;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    if (!STATES_CheckState(pUnit, 56))
    {
        AITHINK_ExecuteAiFn(pGame, pUnit, pAiControl, 0);
        EVENT_DeleteThinkEvents(pGame, pUnit);
        EVENT_SetEvent(pGame, pUnit, 2, pGame->frame + 1, 0, 0, 0);
        return;
    }
    int nMaxDistance = pAiControl->dwAiParam[0];
    if (!nMaxDistance)
        nMaxDistance = 30;
    if (nDistance > nMaxDistance)
    {
        sub_00000001403D47E0(pGame, pUnit, 10);
        return;
    }
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    int nVelocity = 0;
    if (pMonStatsTxt->nVelocity > 0)
        nVelocity = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity;
    if (nVelocity < 100)
        nVelocity = 0;
    else
        nVelocity -= 100;
    if (nVelocity > 120)
        nVelocity = 120;
    if (!pAiControl->dwAiParam[2])
    {
        pAiControl->dwAiParam[2] = 1;
        AIGENERAL_ClearField40(pUnit);
        EVENT_DeleteThinkEvents(pGame, pUnit);
        AITACTICS_SetVelocity(pUnit, 2, nVelocity, 0);
        if (MONSTERS_CheckMonStats2Flag(pGame->nVersion, UNITS_GetClassId(pUnit), 15))
            AITACTICS_WalkCloseTo(pGame, pUnit, pTarget, 30, 1, 0);
        else
            AITACTICS_WalkCloseTo(pGame, pUnit, pTarget, 30, 0, 0);
        return;
    }
    if (bCombat && !MONSTERS_CheckMonStatsFlag(pGame->nVersion, UNITS_GetClassId(pUnit), 9)
        && MONSTERS_CheckMonStats2Flag(pGame->nVersion, UNITS_GetClassId(pUnit), 4))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    AITACTICS_SetVelocity(pUnit, 2, nVelocity, 0);
    if (MONSTERS_CheckMonStats2Flag(pGame->nVersion, UNITS_GetClassId(pUnit), 15))
    {
        if (AITACTICS_WalkCloseTo(pGame, pUnit, pTarget, 30, 1, 1))
            return;
    }
    else if (AITACTICS_WalkCloseTo(pGame, pUnit, pTarget, 30, 0, 1))
        return;
    AITACTICS_WalkCloseToUnit(pGame, pUnit, 6);
}
