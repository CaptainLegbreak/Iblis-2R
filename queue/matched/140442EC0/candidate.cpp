#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
    char unk0x174[0x20BC];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0xAD0];
    unsigned int aStates[8];            // 0xAF0
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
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
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x24];
    int nVelocity;                          // 0x24
    unsigned char nSteps;                   // 0x28
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x28];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x8];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return static_cast<unsigned int>(lSeed);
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

__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, &tModeChange);
    tModeChange.target = pTarget;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}

struct D2MonStatsTxt
{
    char unk0x00[0x68];
    short nVelocity;                        // 0x68
    short nRun;                             // 0x6A
    char unk0x6C[0x24];
    short nAiParam1[3];                     // 0x90
    short nAiParam2[3];                     // 0x96
    short nAiParam3[3];                     // 0x9C
    short nAiParam4[3];                     // 0xA2
    short nAiParam5[3];                     // 0xA8
    char unk0xAE[0x116];
    short nSkill1;                          // 0x1C4
    short nSkill2;                          // 0x1C6
    char unk0x1C8[0xC];
    unsigned char nSkill1Mode;              // 0x1D4
    unsigned char nSkill2Mode;              // 0x1D5
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x20];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x8];
    unsigned char nDifficulty;              // 0x38
};
// The callee's own verified body, so that the registers it leaves alone are known to the caller.
// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
int sub_00000001403BACE0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001403BACE0
int AIUTIL_HasClearApproachToTarget(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001403BB0D0
D2UnitStrc* AIUTIL_FindAiTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int* pDistance, void* pSearchArgs, unsigned char nFlags);   // 0x00000001403BC8A0
int sub_00000001403D44E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, unsigned long long pTarget);   // 0x00000001403D44E0
void sub_00000001403D47E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001403D47E0
void sub_00000001403D48B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x00000001403D48B0
int AITACTICS_MoveToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the image moves the third argument as a 64-bit pointer here; the units that declare it int pass a constant 0
int sub_0000000140464BF0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nArg4, int nArg5, int nVelocity, unsigned char nArg7);   // 0x0000000140464BF0

struct UnitEvent
{
    unsigned char type;                    // 0x00
    char unk0x01[0x37];
    UnitEvent* pNextUnitEvent;              // 0x38
};
struct D2LevelRecordStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelRecordStrc* pLevel;              // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402818C0
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
struct Game;
struct Unit;
void EVENT_SetEvent(Game* pGame, Unit* pUnit, int type, unsigned int nFrame, int nParam, int nExtra, int nFlags);   // 0x00000001402EC310
int AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x00000001403D5110
int sub_00000001403D5850(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nMove, int nDirection);   // 0x00000001403D5850
int sub_00000001404656A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc* pOwner, int bCombat, int nUnused, int nArg7, int nArg8);   // 0x00000001404656A0

__forceinline int UNITS_GetXPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

__forceinline void EVENT_DeleteEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int type)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNextUnitEvent;
        if (pEvent->type == type)
            sub_00000001402EB5B0(pGame, pEvent);
    }
}

inline void SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int type, int nFrame)
{
    EVENT_SetEvent(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), type, nFrame, 0, 0, 0);
}

inline void AI_SetParam(D2AiTickParamStrc* pAiTickParam, int nParam, int nValue)
{
    pAiTickParam->pAiControl->dwAiParam[nParam] = nValue;
}

inline bool DUNGEON_IsTownLevelId(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    default:
        return false;
    }
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    return pRoom ? pRoom->data->pLevel->nLevelId : 0;
}

inline bool DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return false;
    return DUNGEON_IsTownLevelId(pRoom->data->pLevel->nLevelId);
}

inline int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitId : -1;
}

inline bool UNITS_IsInTown(D2UnitStrc* pUnit)
{
    return DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit));
}

__forceinline void AITACTICS_TeleportToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2MonStatsTxt* pMonStatsTxt, D2UnitStrc* pTarget)
{
    AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkill2Mode, pMonStatsTxt->nSkill2, nullptr, UNITS_GetXPosition(pTarget), UNITS_GetYPosition(pTarget), 0);
}

D2UnitStrc* SKILLS_FindUseableCorpse(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nRange);   // 0x000000014041ACA0
int UNITS_IsInMeleeRange(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0

__forceinline int STATES_CheckState(const D2UnitStrc* pUnit, int nState)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount)
        return 0;
    if (!pUnit->stats)
        return 0;
    if (pUnit->stats->dwFlags >= 0)
        return 0;
    return pUnit->stats->aStates[nState >> 5] & (1 << (nState & 31));
}

inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_000000014032BC80(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (ppUnit)
    {
        for (D2UnitStrc* pUnit = *ppUnit; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->dwUnitId == nUnitId)
                return pUnit;
        }
    }
    return nullptr;
}

inline int MONSTERS_GetRunVelocityBonus(const D2MonStatsTxt* pMonStatsTxt)
{
    int nBonus = 100;
    if (pMonStatsTxt->nVelocity > 0)
        nBonus = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity - 100;
    return nBonus;
}

inline D2PathInfoStrc* MONSTERS_GetPathInfo(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pPathInfo;
    return nullptr;
}

inline void AITACTICS_SetVelocity(D2UnitStrc* pUnit, int nVelocity)
{
    D2PathInfoStrc* pPathInfo = MONSTERS_GetPathInfo(pUnit);
    if (nVelocity)
        pPathInfo->nVelocity = nVelocity;
}

// The turn of a follower that can jump to its owner and has a skill for what lies near it: keeps up with the owner, uses the skill now and then, and otherwise fights.
// 0x0000000140442EC0
void sub_0000000140442EC0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (pOwner)
    {
        pAiControl->dwAiParam[2] = UNITS_GetUnitId(pOwner);
        if (UNITS_IsInTown(pUnit))
        {
            if (!sub_00000001404656A0(pGame, pUnit, nullptr, pOwner, 0, 0, 0, 6))
                sub_00000001403D47E0(pGame, pUnit, 33);
            return;
        }
        const int nRange = pMonStatsTxt->nAiParam4[nDifficulty];
        int nDistance;
        int bCombat;
        D2UnitStrc* pTarget = AIUTIL_FindAiTarget(pGame, pUnit, pAiControl, &nDistance, &bCombat, nDifficulty);
        if (!pTarget || nDistance > nRange)
            pTarget = nullptr;
        {
            int nValue;                     // how far the owner sees its target, then the unit's speed: one place on the stack in the image
            {
                D2UnitStrc* pOwnerTarget = AIUTIL_FindAiTarget(pGame, pOwner, pAiControl, &nValue, &nDistance, nDifficulty);
                if (pTarget && !AIUTIL_HasClearApproachToTarget(pUnit, pTarget))
                    pTarget = nullptr;
                if (!pTarget && pOwnerTarget && nValue < nRange && AIUTIL_HasClearApproachToTarget(pUnit, pOwnerTarget))
                    pTarget = pOwnerTarget;
            }
            const int nOwnerDistance = UNITS_GetDistanceToOtherUnit(pOwner, pUnit);
            if (pTarget && nOwnerDistance > nRange && UNITS_GetDistanceToOtherUnit(pOwner, pTarget) > nRange)
                pTarget = nullptr;
            {
                const int nBonus = MONSTERS_GetRunVelocityBonus(pMonStatsTxt);
                nValue = 100;
                if (nBonus < 100)
                    nValue = nBonus;
                if (pMonStatsTxt->nSkill2 >= 0 && nOwnerDistance > 50)
                {
                    AITACTICS_TeleportToUnit(pGame, pUnit, pMonStatsTxt, pOwner);
                    EVENT_SetEvent(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 0, pGame->dwGameFrame + 2, 0, 0, 0);
                    EVENT_DeleteEvents(pGame, pUnit, 2);
                    EVENT_SetEvent(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 2, pGame->dwGameFrame + 10, 0, 0, 0);
                    return;
                }
                if (nOwnerDistance > pMonStatsTxt->nAiParam5[nDifficulty])
                {
                    sub_0000000140464BF0(pGame, pOwner, pUnit, 0, 1, 100, 0);
                    return;
                }
                const int nOwnerMode = pOwner->mode;
                if (nOwnerDistance > nRange && nOwnerMode == 3)
                {
                    sub_0000000140464BF0(pGame, pOwner, pUnit, 0, 1, 100, 0);
                    return;
                }
                if (nOwnerDistance > nRange && (nOwnerMode == 2 || nOwnerMode == 6))
                {
                    sub_0000000140464BF0(pGame, pOwner, pUnit, 0, 0, 0, 0);
                    return;
                }
                const int bFight = bCombat;
                // the callee never reads its sixth argument and the image doesn't set it: what was passed isn't known
                if (sub_00000001404656A0(pGame, pUnit, pTarget, pOwner, bFight, 0, 1, 6))
                    return;
                const int bHasState = STATES_CheckState(pUnit, 138);
                if (pMonStatsTxt->nSkill1 >= 0 && !bHasState
                    && (static_cast<int>(SEED_RollRandomNumber(&pUnit->pSeed) % 100) < pMonStatsTxt->nAiParam3[nDifficulty] || !pTarget || pAiTickParam->pAiControl->dwAiParam[0]))
                {
                    // the callee never reads its third argument and the image doesn't set it: what was passed isn't known
                    D2UnitStrc* pFound = SKILLS_FindUseableCorpse(pGame, pUnit, nullptr, 10);
                    if (pFound && UNITS_GetDistanceToOtherUnit(pFound, pUnit) < nRange / 2)
                    {
                        if (UNITS_IsInMeleeRange(pUnit, pFound, 0, nullptr))
                        {
                            pAiTickParam->pAiControl->dwAiParam[0] = 0;
                            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkill1Mode, pMonStatsTxt->nSkill1, pFound, 0, 0, 0);
                            return;
                        }
                        if (!bFight)
                        {
                            AITACTICS_MoveToTarget(pGame, pUnit, pFound, 15, 0, 0, 1, 0);
                            AI_SetParam(pAiTickParam, 0, 1);
                            AI_SetParam(pAiTickParam, 1, UNITS_GetUnitId(pFound));
                            return;
                        }
                    }
                }
                else
                {
                    pAiTickParam->pAiControl->dwAiParam[0] = 0;
                }
                if (bFight)
                {
                    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                    sub_00000001403D48B0(pGame, pUnit, pMonStatsTxt->nAiParam1[nDifficulty]);
                }
                else if (pTarget)
                {
                    AITACTICS_SetVelocity(pUnit, nValue);
                    AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 15, 0, 0, 1, 0);
                }
                else if (static_cast<int>(SEED_RollRandomNumber(&pUnit->pSeed) % 100) < pMonStatsTxt->nAiParam2[nDifficulty])
                {
                    AITACTICS_WalkCloseToUnit(pGame, pUnit, 10);
                }
                else
                {
                    sub_00000001403D47E0(pGame, pUnit, 15);
                }
            }
        }
    }
    else if (pAiControl->dwAiParam[2] && (pOwner = SUNIT_GetServerUnit(pGame, 0, pAiControl->dwAiParam[2]), pMonStatsTxt->nSkill2 >= 0 && pOwner))
    {
            AITACTICS_TeleportToUnit(pGame, pUnit, pMonStatsTxt, pOwner);
            EVENT_SetEvent(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 0, pGame->dwGameFrame + 6, 0, 0, 0);
            if (pUnit)
                EVENT_DeleteEvents(pGame, pUnit, 2);
            EVENT_SetEvent(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 2, pGame->dwGameFrame + 8, 0, 0, 0);
    }
    else
    {
        sub_00000001403D47E0(pGame, pUnit, 10);
    }
}
