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
    char unk0x48[0x28];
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
    char unk0x40[0xA8];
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
    char unk0x00[0x90];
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
struct AiCommand
{
    AiCommand* pNext;                       // 0x00
    AiCommand* pPrev;                       // 0x08
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
};
inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}
inline AiCommand* AIGENERAL_GetAiCommandFromParam(D2UnitStrc* pUnit, int nCommand)
{
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
    if (!pAiControl)
        return nullptr;
    if (!pAiControl->pCommands)
        return nullptr;
    AiCommand* pCommand = pAiControl->pCommands->pNext;
    while (pCommand->nCommand != nCommand && pCommand != pAiControl->pCommands)
        pCommand = pCommand->pNext;
    return pCommand->nCommand == nCommand ? pCommand : nullptr;
}
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
inline UnitEvent* UNITS_GetEvents(D2UnitStrc* pUnit)
{
    return pUnit->pEvents;
}
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, int nArg5, int nArg6, int nArg7);   // 0x00000001402EC310
// The body of AITACTICS_IdleInNeutralMode, for the call that the link inlined.
__forceinline void AITACTICS_IdleInline(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    if (!nFrames)
        nFrames = 1;
    if (!pUnit || pUnit->mode != 1)
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 1, pUnit);
    if (pUnit)
    {
        UnitEvent* pNext;
        for (UnitEvent* pEvent = pUnit->pEvents; pEvent; pEvent = pNext)
        {
            pNext = pEvent->pNext;
            if (pEvent->type == 2)
                sub_00000001402EB5B0(pGame, pEvent);
        }
    }
    EVENT_SetEvent(pGame, pUnit, 2, pGame->frame + nFrames, 0, 0, 0);
}
struct Mover_140225230;
void sub_0000000140225230(Mover_140225230* pThis, float fValue);   // 0x0000000140225230
unsigned int sub_00000001403BB020(D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001403BB020
int sub_00000001403D4CA0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001403D4CA0
// iblis: differs the callers use the walk's result
extern int g_0000000141E7D7C4;   // 0x0000000141E7D7C4
inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}
inline int UNITS_GetAnimMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}
inline void PATH_SetDirection(D2PathStrc* pPath, unsigned char nDirection)
{
    sub_0000000140225230(reinterpret_cast<Mover_140225230*>(pPath), nDirection);
}

inline bool AITHINK_IsMode(int nMode)
{
    switch (nMode)
    {
    case 8:
    case 9:
    case 10:
    case 11:
        return true;
    }
    return false;
}
// Carries out what a map's designer or a quest has told a town monster to do: walk to a point for a number of steps, or stand
// at a point, face the way its kind stands there and play a mode. False when there is nothing to do.
// 0x00000001404698E0
bool sub_00000001404698E0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    AiCommand* pCommand = AIGENERAL_GetAiCommandFromParam(pUnit, 4);
    if (pCommand && pCommand->n1C > 0)
    {
        if (pCommand->nTargetType && pCommand->y && sub_00000001403BB020(pUnit, pCommand->nTargetType, pCommand->y) > 3)
        {
            if (g_0000000141E7D7C4 % 4 == 0)
            {
                AITACTICS_SetVelocity(pUnit, 5, 0, 0);
                sub_00000001403D4CA0(pGame, pUnit, pCommand->nTargetType, pCommand->y);
            }
            else
            {
                AITACTICS_SetVelocity(pUnit, 1, 0, 0);
                sub_00000001403D4CA0(pGame, pUnit, pCommand->nTargetType, pCommand->y);
            }
            ++g_0000000141E7D7C4;
            --pCommand->n1C;
            return true;
        }
        sub_00000001403D47E0(pGame, pUnit, pCommand->n20);
        --pCommand->n1C;
        return true;
    }
    pCommand = AIGENERAL_GetAiCommandFromParam(pUnit, 5);
    if (!pCommand || !pCommand->nTargetType)
        return false;
    if (pCommand->nTargetType != 8 && pCommand->nTargetType != 9 && pCommand->nTargetType != 10 && pCommand->nTargetType != 11)
    {
        pCommand->nTargetType = 0;
        sub_00000001403D47E0(pGame, pUnit, 50);
        return true;
    }
    const int nDistance = sub_00000001403BB020(pUnit, pCommand->y, pCommand->n1C);
    if (nDistance > 0)
    {
        if (pCommand->n20 > 0)
        {
            AITACTICS_SetVelocity(pUnit, 7, 0, 0);
            if (!sub_00000001403D4CA0(pGame, pUnit, pCommand->y, pCommand->n1C))
                sub_00000001403D47E0(pGame, pUnit, 25);
            --pCommand->n20;
            return true;
        }
        if (nDistance > 1)
            pCommand->nTargetType = 0;
    }
    if (UNITS_GetClassId(pUnit) == 154)
        PATH_SetDirection(UNITS_GetDynamicPath(pUnit), 56);
    if (UNITS_GetClassId(pUnit) == 155)
        PATH_SetDirection(UNITS_GetDynamicPath(pUnit), 52);
    if (UNITS_GetClassId(pUnit) == 178)
        PATH_SetDirection(UNITS_GetDynamicPath(pUnit), 4);
    if (UNITS_GetClassId(pUnit) == 405)
    {
        if (pCommand->nTargetType == 8)
            PATH_SetDirection(UNITS_GetDynamicPath(pUnit), 52);
        if (pCommand->nTargetType == 9)
            PATH_SetDirection(UNITS_GetDynamicPath(pUnit), 48);
    }
    if (UNITS_GetClassId(pUnit) == 511)
    {
        if (SEED_RollLimited(UNITS_GetSeed(pUnit), 100) > 4)
        {
            pCommand->nTargetType = 0;
            sub_00000001403D47E0(pGame, pUnit, 50);
            return true;
        }
    }
    if (pCommand->nTargetType)
    {
        if (UNITS_GetAnimMode(pUnit) == pCommand->nTargetType)
        {
            AITACTICS_IdleInline(pGame, pUnit, 50);
        }
        else
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, pCommand->nTargetType, pUnit);
            pCommand->nTargetType = 0;
        }
        return true;
    }
    if (UNITS_GetClassId(pUnit) == 178)
    {
        if (SEED_RollLimited(UNITS_GetSeed(pUnit), 100) < 66)
            pCommand->nTargetType = 8;
    }
    return false;
}
