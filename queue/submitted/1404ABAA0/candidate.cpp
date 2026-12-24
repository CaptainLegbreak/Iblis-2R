#include "D2Assert.h"
struct D2GameStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MonStatsTxt;
struct D2AiControlStrc;
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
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
    char unk0x90[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x148 - 0x12C];
    struct UnitEvent* pLinkedUnits;         // 0x148
    char unk0x150[0x1BD - 0x150];
    unsigned char nVersion;                 // 0x1BD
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
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x20 - 0x18];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x3C - 0x30];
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
inline void AITACTICS_WalkToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
    int nVelocity;                          // 0x24
    unsigned char nMaxDistance;             // 0x28
};
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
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
int sub_000000014042CC10(void* pGame, void* pUnit, int nX, int nY, unsigned char nDistance, int nZero, short nFlags);   // 0x000000014042CC10
D2UnitStrc* sub_0000000140415470(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x0000000140415470
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
void sub_0000000140339930(void* pGame, D2UnitStrc* pUnit);   // 0x0000000140339930
struct AiCommand
{
    AiCommand* pNext;                       // 0x00
    AiCommand* pPrev;                       // 0x08
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    int nNext;                              // 0x20
    int n24;                                // 0x24
    void* p28;                              // 0x28
};
inline D2PathInfoStrc* MONSTERS_GetPathInfo(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    if (pUnit->pMonsterData)
        return pUnit->pMonsterData->pPathInfo;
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
__forceinline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
__forceinline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed);
}
__forceinline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed) % 100;
}
// Walks to the target along one of two kinds of path.
inline int AITACTICS_WalkToTargetWithRandomPathType(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nNewDistance, int bDeleteEvent)
{
    int nPathType = 6;
    if ((AI_RollUnitSeed(pUnit) & 0xFF) < 128)
        nPathType = 5;
    AITACTICS_SetAiParam(pUnit, nPathType, 0, nNewDistance);
    return sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, bDeleteEvent ? 4 : 0);
}
// Walks away from the target, at most so many steps.
__forceinline int AITACTICS_WalkAwayFromTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nMaxDistance, int bDeleteEvent)
{
    if (!pUnit || !pTarget)
        return 0;
    if (nMaxDistance > 5)
        AITACTICS_SetAiParam(pUnit, 0, 0, nMaxDistance);
    const short nFlags = bDeleteEvent ? 4 : 0;
    const int nY = CLIENTS_GetUnitY(pTarget);
    const int nX = CLIENTS_GetUnitX(pTarget);
    return sub_000000014042CC10(pGame, pUnit, nX, nY, nMaxDistance, 0, nFlags);
}
__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollSeed(pSeed) % (unsigned int)nMax;
    return AI_RollSeed(pSeed) & (nMax - 1);
}
inline void AITACTICS_WalkToTargetWithParams(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nVelocity, int nNewDistance)
{
    AITACTICS_SetAiParam(pUnit, nPathType, nVelocity, nNewDistance);
    AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
}
__forceinline void AITACTICS_WalkToTargetWithParams2(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags, int nPathType, int nVelocity, int nNewDistance)
{
    AITACTICS_SetAiParam(pUnit, nPathType, nVelocity, nNewDistance);
    sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
inline int AITACTICS_WalkUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    if (!pTarget)
        return 0;
    AITACTICS_SetAiParam(pUnit, 13, 50, 0);
    return sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
__forceinline void AITACTICS_WalkToTargetWithSpeedF(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nVelocity)
{
    D2UnitStrc* pTo = pTarget;
    AITACTICS_SetAiParam(pUnit, 13, nVelocity, 0);
    sub_000000014042C800(pGame, pUnit, pTo, 2, 0, 0, 1, 0);
}
inline int SEED_RollRange(D2SeedStrc* pSeed, int nMin, int nMax)
{
    return nMin < nMax ? nMin + SEED_RollLimitedRandomNumber(pSeed, nMax - nMin) : nMin;
}
inline int SEED_RollRange2(D2SeedStrc* pSeed, int nMin, int nMax)
{
    if (nMax <= nMin)
        return nMin;
    return nMin + SEED_RollLimitedRandomNumber(pSeed, nMax - nMin);
}
__forceinline AiCommand* AIGENERAL_GetCurrentAiCommandFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData || !pUnit->pMonsterData->pAiControl)
        return nullptr;
    return pUnit->pMonsterData->pAiControl->pCommands;
}
void sub_000000014042D400(void* pGame, void* pSource, D2UnitStrc* pUnit, unsigned char nFlag, unsigned short nArg5);   // 0x000000014042D400

// AITHINK_Fn096_FetishBlowgun: obeys an order to shoot or follow; else shoots for a while, strolls, and backs off when its target is close.
// 0x00000001404ABAA0
void sub_00000001404ABAA0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    int bCombat = pAiTickParam->bCombat;
    const int nDistance = pAiTickParam->nTargetDistance;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned int nDifficulty = pAiTickParam->nDifficulty;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2SeedStrc* pSeed = &pUnit->pSeed;
    AiCommand* pCommand = AIGENERAL_GetCurrentAiCommandFromUnit(pUnit);
    if (pCommand)
    {
        
        if (pCommand->nCommand == 1)
        {
            D2UnitStrc* pCmdTarget = sub_00000001403772D0(pGame, pCommand->nTargetType, pCommand->y);
            if (pCmdTarget)
            {
                pAiControl->dwAiParam[0] = 0;
                pAiControl->dwAiParam[1] = 0;
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pCmdTarget);
                sub_0000000140339930(pGame, pUnit);
                return;
            }
        }
        if (pCommand->nCommand == 10)
        {
            D2UnitStrc* o_pCmdTarget = sub_00000001403772D0(pGame, pCommand->nTargetType, pCommand->y);
            D2UnitStrc*& pCmdTarget = o_pCmdTarget;
            if (pCmdTarget)
            {
                pAiControl->dwAiParam[0] = 0;
                pAiControl->dwAiParam[1] = 0;
                AITACTICS_WalkUnit(pGame, pUnit, pCmdTarget, 0);
                sub_0000000140339930(pGame, pUnit);
                return;
            }
        }
        sub_0000000140339930(pGame, pUnit);
    }
    if (!bCombat && nDistance > pMonStatsTxt->wAiParam[0][nDifficulty])
    {
        AITACTICS_SetAiParam(pUnit, 0, 50, 0);
        sub_000000014042D400(pGame, pUnit, pTarget, 6, 0);
        return;
    }
    if ((bCombat || nDistance < 6) && (int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[1][nDifficulty])
        pAiControl->dwAiParam[0] = 2;
    {
    int nSeenDistance;
    D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &nSeenDistance, nullptr);
    switch (pAiControl->dwAiParam[0])
    {
    case 0:
    {
        ++pAiControl->dwAiParam[1];
        if (pAiControl->dwAiParam[1] > SEED_RollRange2(&pUnit->pSeed, 3, 6))
        {
            pAiControl->dwAiParam[0] = 1;
            pAiControl->dwAiParam[1] = 0;
        }
        if (pSeen)
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);
        else
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
        return;
    }
    case 1:
        pAiControl->dwAiParam[0] = 0;
        pAiControl->dwAiParam[1] = 0;
        AITACTICS_SetAiParam(pUnit, 0, 50, 0);
        if (AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 6, 1))
            return;
        break;
    case 2:
        if (nDistance > 12)
        {
            if ((int)(AI_RollSeed(pSeed) % 100) < 20 && AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 1))
                return;
            pAiControl->dwAiParam[0] = 0;
            pAiControl->dwAiParam[1] = 0;
            break;
        }
        AITACTICS_SetAiParam(pUnit, 2, 50, 0);
        if (!AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 14, 1))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);
            pAiControl->dwAiParam[0] = 0;
            pAiControl->dwAiParam[1] = 0;
        }
        return;
    }
}
    sub_000000014042C5B0(pGame, pUnit, 10);
}
