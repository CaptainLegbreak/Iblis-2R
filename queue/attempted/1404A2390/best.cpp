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
    char unk0x12C[0x148 - 0x12C];
    struct UnitEvent* pLinkedUnits;         // 0x148
    char unk0x150[0x1BD - 0x150];
    unsigned char nVersion;                 // 0x1BD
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
    void* unk0x28;                          // 0x28
};
struct UnitEvent
{
    unsigned char nType;                    // 0x00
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
inline void AITACTICS_WalkToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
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
__forceinline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed;
    nSeed = nSeed * 0x6AC690C5ull + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)nSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    return (unsigned int)nSeed;
}
__forceinline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed);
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
int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x000000014042CEE0
int sub_0000000140281450(D2UnitStrc* pUnit);   // 0x0000000140281450
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
int sub_0000000140282EB0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMask);   // 0x0000000140282EB0
D2UnitStrc* sub_00000001404A2210(D2GameStrc* pGame, D2UnitStrc* pUnit, D2MonStatsTxt* pMonStatsTxt, D2UnitStrc* pTarget, unsigned char nDifficulty);   // 0x00000001404A2210
int sub_000000014042D400(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nDistance, short nFlags);   // 0x000000014042D400
int sub_000000014042D620(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nMaxDistance, int nSteps);   // 0x000000014042D620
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
__forceinline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    if (!pUnit)
        return;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent;)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->nType == nType)
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}
// AITHINK_Fn050_Mephisto: keeps near its victim, casts in bursts of three to five, strikes in melee, and turns bolder with every fifth of its life lost.
// 0x00000001404A2390
void sub_00000001404A2390(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nDistance = pAiTickParam->nTargetDistance;
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2SeedStrc* pSeed = &pUnit->pSeed;
    const int nLife = sub_0000000140281450(pUnit);
    int nInjury = (100 - nLife) / 5;
    if (nInjury < 0)
        nInjury = 0;
    int nState = pAiControl->dwAiParam[2];
    if (bCombat)
    {
        if ((int)(AI_RollSeed(pSeed) % 100) > pMonStatsTxt->wAiParam[0][nDifficulty])
        {
            nState = 3;
        }
        else
        {
            nState = 2;
            pAiControl->dwAiParam[0] = (int)(AI_RollSeed(pSeed) % 3) + 3;
        }
    }
    else if (nDistance > 20)
    {
        nState = 4;
    }
    else
    {
    lAgain:
    if (nState == 0)
    {
        if (nLife <= 20 && nDistance < 5 && (int)(AI_RollSeed(pSeed) % 100) < 40)
        {
            nState = 1;
        }
        else if ((int)(AI_RollSeed(pSeed) % 100) < nInjury + 50)
        {
            nState = 2;
            pAiControl->dwAiParam[0] = (int)(AI_RollSeed(pSeed) % 3) + 3;
        }
        else
        {
            if (nState)
                goto lAgain;
            goto lDefault;
        }
    }
    }
    switch (nState)
    {
    case 0:
        nState = 4;
        sub_000000014042C5B0(pGame, pUnit, 5);
        break;
    case 1:
        nState = 0;
        AITACTICS_SetAiParam(pUnit, 0, 50, 0);
        if (AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 8, 1))
            break;
    case 2:
        if (--pAiControl->dwAiParam[0] == 0)
            nState = 0;
        if (pAiControl->dwAiParam[1])
        {
            ++pAiControl->dwAiParam[1];
            D2UnitStrc* pVictim = sub_00000001404A2210(pGame, pUnit, pMonStatsTxt, pTarget, nDifficulty);
            int nCount = 0;
            for (int i = 0; i < 8; ++i)
            {
                if (pMonStatsTxt->nSkill[i] < 0)
                    break;
                ++nCount;
            }
            if (nCount > 0)
            {
                const int nPercent = 100 / nCount;
                const int nRoll = (int)(AI_RollSeed(pSeed) % 100);
                if (nDifficulty > 0 && (pVictim && sub_0000000140282EB0(pUnit, pVictim, 4) || nDistance > 30))
                    AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[5], pMonStatsTxt->nSkill[5], pVictim, 0, 0);
                else if (nDistance < 15 && nRoll < nPercent && nDifficulty > 0)
                    AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[4], pMonStatsTxt->nSkill[4], pVictim, 0, 0);
                else if (nRoll < 2 * nPercent)
                    AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[3], pMonStatsTxt->nSkill[3], pVictim, 0, 0);
                else if (nRoll < 3 * nPercent)
                    AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pVictim, 0, 0);
                else
                    AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pVictim, 0, 0);
            }
            else
            {
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 6);
            }
            if ((int)(AI_RollSeed(pSeed) % 100) < 50 - nInjury)
                pAiControl->dwAiParam[1] = 0;
        }
        else
        {
            pAiControl->dwAiParam[1] = 2;
            if (!AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 1))
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 12);
        }
        break;
    case 3:
        nState = 0;
        if ((int)(AI_RollSeed(pSeed) % 100) < nInjury + 80)
        {
            if ((int)(AI_RollSeed(pSeed) % 100) < 80 - nInjury)
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            else
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[2], pMonStatsTxt->nSkill[2], pTarget, 0, 0);
        }
        else
        {
            AITACTICS_SetAiParam(pUnit, 0, 50, 0);
            if (!AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 1))
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 12);
        }
        break;
    case 4:
        nState = 0;
        AITACTICS_SetAiParam(pUnit, 0, 50, 0);
        if (!sub_000000014042D400(pGame, pUnit, pTarget, 6, 0))
        {
            D2GAME_EVENTS_Delete(pGame, pUnit, 2);
            if (!sub_000000014042D620(pGame, pUnit, pTarget, 2, 12, 6))
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 12);
        }
        break;
    default:
    lDefault:
        nState = 0;
        if ((int)(AI_RollSeed(pSeed) % 100) < 65)
        {
            if ((int)(AI_RollSeed(pSeed) % 100) < 65 || nDistance > 5)
            {
                AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
            }
            else
            {
                AITACTICS_SetAiParam(pUnit, 0, 0, 4);
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
            }
        }
        else
        {
            sub_000000014042C5B0(pGame, pUnit, 10);
        }
        break;
    }
    pAiControl->dwAiParam[2] = nState;
}
