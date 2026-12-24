#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x170 - 0x107];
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
    char unk0x00[0x1A];
    unsigned short nTypeFlags;              // 0x1A
    char unk0x1C[0x2A - 0x1C];
    short nBaseClassId;                     // 0x2A
    char unk0x2C[0x38 - 0x2C];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2PathInfoStrc* pPathInfo;         // 0x40
    char unk0x48[0x70 - 0x48];
    int nState;                             // 0x70
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x10 - 0x08];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char unk0x14[0x70 - 0x14];
    struct D2UnitStrc* pTargetUnit;         // 0x70
};
struct D2SkillListStrc
{
    struct D2SkillStrc* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                                 // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x88 - 0x40];
    struct D2StatListStrc* stats;           // 0x88
    char unk0x90[0xF0 - 0x90];
    int nLastAttackerType;                                // 0xF0
    int nLastAttackerId;                                // 0xF4
    char unk0xF8[0x100 - 0xF8];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNodeType;                          // 0x130
    char unk0x134[0x148 - 0x134];
    struct UnitEvent* pLinkedUnits;         // 0x148
    char unk0x150[0x1BD - 0x150];
    unsigned char nVersion;                 // 0x1BD
};
struct AiCommand
{
    AiCommand* pNext;                       // 0x00
    AiCommand* pPrevious;                   // 0x08
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
    void* unk0x28;                          // 0x28
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x38 - 0x01];
    UnitEvent* pNext;                       // 0x38
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0x68 - 0x20];
    D2StatListStrc* pPrevLink;              // 0x68
    char unk0x70[0xD0 - 0x70];
    D2StatListStrc* first;                  // 0xD0
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x1C4 - 0xC0];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x44 - 0x04];
    int dwAiParam[3];                       // 0x44
    struct AiCommand* pCommands;            // 0x50
    char unk0x58[0x60 - 0x58];
    struct D2GameStrc* pGame;               // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2MonStats2Txt
{
    char unk0x00[0x0E];
    unsigned char nMeleeRng;                // 0x0E
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x20 - 0x18];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    D2MonStats2Txt* pMonstats2Txt;          // 0x30
    char unk0x38[0x3C - 0x38];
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
struct SlotState_1403E5120;
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x00000001403E4A40
__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTargetUnit)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, (SlotState_1403E5120*)&tModeChange);
    tModeChange.target = pTargetUnit;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}
void sub_000000014042C5B0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x000000014042C5B0
int sub_000000014042C800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x000000014042C800
// iblis: differs the third argument is the unit to walk to, passed whole in r8
struct Game;
struct Unit;
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
    int nVelocity;                          // 0x24
    unsigned char nMaxDistance;             // 0x28
};
inline int AIUTIL_IsGettingHit(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return 0;
    const int nAiState = pUnit->pMonsterData->nState;
    return nAiState == 3 || nAiState == 19;
}
inline D2PathInfoStrc* MONSTERS_GetPathInfo(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* const& pMonsterData = pUnit->pMonsterData;
    if (pMonsterData)
        return pMonsterData->pPathInfo;
    return nullptr;
}
// How the monster moves next: its path type, speed and distance; 0 leaves one as it is.
inline void MONSTERMODE_SetVelocityParams(D2PathInfoStrc* pPathInfo, int nPathType, int nVelocity, unsigned char nMaxDistance)
{
    if (nPathType)
        pPathInfo->nField20 = nPathType;
    if (nVelocity)
        pPathInfo->nVelocity = nVelocity;
    if (nMaxDistance)
    {
        if (nMaxDistance >= 78)
            nMaxDistance = 77;
        pPathInfo->nMaxDistance = nMaxDistance;
    }
}
inline void AITACTICS_SetAiParam(D2UnitStrc* pUnit, int nParam, int nValue, unsigned char nArg)
{
    MONSTERMODE_SetVelocityParams(MONSTERS_GetPathInfo(pUnit), nParam, nValue, nArg);
}
union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};
__forceinline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}
__forceinline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed);
}
// Walks to the target along one of two kinds of path.
__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollSeed(pSeed) % (unsigned int)nMax;
    return AI_RollSeed(pSeed) & (nMax - 1);
}
inline int AITACTICS_WalkToTargetWithRandomPathType(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nNewDistance, int bDeleteEvent)
{
    int nPathType = 6;
    if ((AI_RollUnitSeed(pUnit) & 0xFF) < 128)
        nPathType = 5;
    AITACTICS_SetAiParam(pUnit, nPathType, 0, nNewDistance);
    return sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, bDeleteEvent ? 4 : 0);
}
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
inline int PATH_GetXPosition(D2PathStrc* pPath)
{
    return pPath->nXPos;
}
inline int PATH_GetYPosition(D2PathStrc* pPath)
{
    return pPath->nYPos;
}
__forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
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
__forceinline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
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
D2UnitStrc* sub_0000000140415470(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x0000000140415470
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
__forceinline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    if (!pUnit)
        return;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent;)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == nType)
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}
struct AiCommandArgs
{
    int nCommand;                           // 0x00
    int nTargetType;                        // 0x04
    int y;                                  // 0x08
    int nKind;                              // 0x0C
    void* unk0x10;                          // 0x10
};
AiCommand* sub_0000000140339860(void* pGame, D2UnitStrc* pUnit);   // 0x0000000140339860
inline AiCommand* AIGENERAL_GetAiCommandFromParam(D2UnitStrc* pUnit, int nCommand)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    if (!pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl)
        return nullptr;
    if (!pAiControl->pCommands)
        return nullptr;
    AiCommand* pCommand = pAiControl->pCommands->pNext;
    while (pCommand->nCommand != nCommand && pCommand != pAiControl->pCommands)
        pCommand = pCommand->pNext;
    return pCommand->nCommand == nCommand ? pCommand : nullptr;
}
inline void AIGENERAL_SetCurrentAiCommand(D2UnitStrc* pUnit, AiCommand* pCommand)
{
    if (pUnit->dwUnitType != 1)
        return;
    if (!pUnit->pMonsterData)
        return;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (pAiControl)
        pAiControl->pCommands = pCommand;
}
inline void AIGENERAL_CopyAiCommand(D2GameStrc* pGame, D2UnitStrc* pUnit, const AiCommand* pArgs)
{
    AiCommand* pCommand = sub_0000000140339860(nullptr, pUnit);
    *reinterpret_cast<AiCommandArgs*>(&pCommand->nCommand) = *reinterpret_cast<const AiCommandArgs*>(&pArgs->nCommand);
    AIGENERAL_SetCurrentAiCommand(pUnit, pCommand);
}
int sub_0000000140413240(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413240
int sub_000000014042D270(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, unsigned char nDistance, int nFlag, unsigned short nFlags);   // 0x000000014042D270
int sub_000000014042CDF0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nDistance, int nFlag);   // 0x000000014042CDF0
__forceinline int AITACTICS_RunToTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY)
{
    return sub_000000014042C800(pGame, pUnit, nullptr, 15, nX, nY, 1, 0);
}
__forceinline int AITACTICS_RunCloseToTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nDistance)
{
    const int nY = CLIENTS_GetUnitY(pTarget);
    const int nX = CLIENTS_GetUnitX(pTarget);
    return sub_000000014042D270(pGame, pUnit, nX, nY, nDistance, 1, 0);
}

// AITHINK_Fn059_BloodRaven: runs home when it strays, raises its dead at a random place near its target, shoots, and keeps its distance.
// 0x00000001404B4560
void sub_00000001404B4560(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    int nDistance = pAiTickParam->nTargetDistance;
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    AiCommand* pCommand = AIGENERAL_GetAiCommandFromParam(pUnit, 7);
    if (!pCommand)
    {
        AiCommand tArgs;
        tArgs.nCommand = 7;
        tArgs.nTargetType = CLIENTS_GetUnitX(pUnit);
        tArgs.y = CLIENTS_GetUnitY(pUnit);
        AIGENERAL_CopyAiCommand(pGame, pUnit, &tArgs);
        pCommand = AIGENERAL_GetAiCommandFromParam(pUnit, 7);
    }
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    int nHomeDistance = 0;
    if (pCommand)
    {
        nHomeDistance = sub_0000000140413240(pTarget, pCommand->nTargetType, pCommand->y);
        if (nDistance > 45)
        {
            sub_000000014042C5B0(pGame, pUnit, 5);
            return;
        }
        if (nHomeDistance >= 50 || (unsigned int)sub_0000000140413240(pUnit, pCommand->nTargetType, pCommand->y) > 50)
        {
            pAiControl->dwAiParam[2] = 1;
            AITACTICS_SetAiParam(pUnit, 7, 100, 0);
            if (AITACTICS_RunToTargetCoordinates(pGame, pUnit, pCommand->nTargetType, pCommand->y))
                return;
            D2GAME_EVENTS_Delete(pGame, pUnit, 2);
        }
        if (pAiControl->dwAiParam[2] && (unsigned int)sub_0000000140413240(pUnit, pCommand->nTargetType, pCommand->y) > 5)
        {
            AITACTICS_SetAiParam(pUnit, 7, 100, 0);
            if (AITACTICS_RunToTargetCoordinates(pGame, pUnit, pCommand->nTargetType, pCommand->y))
                return;
            D2GAME_EVENTS_Delete(pGame, pUnit, 2);
        }
        pAiControl->dwAiParam[2] = 0;
    }
    if (nDistance > 20 && nHomeDistance < 50)
    {
        nDistance >>= 1;
        if (nDistance < 12)
            nDistance = 12;
        AITACTICS_SetAiParam(pUnit, 7, 100, 0);
        if (AITACTICS_RunCloseToTargetUnit(pGame, pUnit, pTarget, nDistance))
            return;
        D2GAME_EVENTS_Delete(pGame, pUnit, 2);
    }
    D2SeedStrc* pSeed = &pUnit->pSeed;
    const int nMax = 2 * nDifficulty + 8;
    pAiControl->dwAiParam[0] += 3;
    if (pMonStatsTxt->nSkill[0] >= 0 && !bCombat && pAiControl->dwAiParam[1] < nMax && (int)SEED_RollLimitedRandomNumber(pSeed, 100) < pAiControl->dwAiParam[0])
    {
        nDistance = SEED_RollLimitedRandomNumber(pSeed, 15) + 5;
        int nX;
        int nY;
        if (AI_RollSeed(pSeed) & 1)
        {
            nX = nDistance;
            nY = SEED_RollLimitedRandomNumber(pSeed, nDistance);
        }
        else
        {
            nX = SEED_RollLimitedRandomNumber(pSeed, nDistance);
            nY = nDistance;
        }
        if (AI_RollSeed(pSeed) & 1)
            nX = -nX;
        if (AI_RollSeed(pSeed) & 1)
            nY = -nY;
        const int nTargetY = CLIENTS_GetUnitY(pTarget) + nY;
        const int nTargetX = CLIENTS_GetUnitX(pTarget) + nX;
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], nullptr, nTargetX, nTargetY);
        ++pAiControl->dwAiParam[1];
        pAiControl->dwAiParam[0] = 0;
        return;
    }
    if (nDistance > 5)
    {
        if ((int)SEED_RollLimitedRandomNumber(pSeed, 100) < 5 && nHomeDistance < 50)
        {
            AITACTICS_SetAiParam(pUnit, 7, 100, 0);
            AITACTICS_RunCloseToTargetUnit(pGame, pUnit, pTarget, 12);
            return;
        }
        int nNewDistance;
        int bNewCombat;
        D2UnitStrc* pNewTarget = sub_0000000140415470(pGame, pUnit, &nNewDistance, &bNewCombat);
        if (pNewTarget && !AIUTIL_IsGettingHit(pUnit) && (int)SEED_RollLimitedRandomNumber(pSeed, 100) < 80)
        {
            const int nChance = 10 * (nDifficulty + 4);
            if (pMonStatsTxt->nSkill[1] >= 0 && (int)SEED_RollLimitedRandomNumber(pSeed, 100) < nChance)
            {
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pNewTarget, 0, 0);
                return;
            }
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pNewTarget);
            return;
        }
        AITACTICS_SetAiParam(pUnit, 0, 50, 0);
        if (AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 1))
            return;
    }
    if ((int)SEED_RollLimitedRandomNumber(pSeed, 100) < 30 && nDistance < 12)
    {
        AITACTICS_SetAiParam(pUnit, 7, 100, 0);
        if (sub_000000014042CDF0(pGame, pUnit, pTarget, 12 - nDistance, 0))
            return;
        D2GAME_EVENTS_Delete(pGame, pUnit, 2);
    }
    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
}
