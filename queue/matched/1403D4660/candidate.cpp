// Source/D2Game/src/Ai/AiTactics.cpp
#include "D2Assert.h"

struct D2GameStrc
{
    char p000[0x16C];
    unsigned int nSkillUseCounter;                   // 0x16C
};

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char p10[0x3C];
    int nOwnerGUID;                         // 0x4C
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    char p08[0x10];
    D2SkillStrc* pUsedSkill;                // 0x18
};

struct D2DynamicPathStrc
{
    char p00[0xBF];
    unsigned char nBF;                 // 0xBF
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0x34];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char p040[0xC0];
    D2SkillListStrc* pSkills;               // 0x100
    char p108[0x1C];
    unsigned int dwFlags;                   // 0x124
    char p128[4];
    unsigned int dwOwnerGUID;                      // 0x12C
};

struct D2ModeChangeStrc
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* pTargetUnit;                // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    unsigned char nDirection;               // 0x20
    unsigned char nEvent;                   // 0x21
    unsigned short nUnk0x22;                // 0x22
    int nVelocity;                          // 0x24
    unsigned char nDistance;                // 0x28
    unsigned char bDone;                    // 0x29
    unsigned short nUnk0x2A;                // 0x2A
};

void sub_000000014038CB80(D2UnitStrc* pUnit, int nMode, D2ModeChangeStrc* pModeChange);   // 0x000000014038CB80
// iblis: differs the same object under the type this unit uses
int D2GAME_ModeChange(D2GameStrc* pGame, D2ModeChangeStrc* pModeChange, int bForce);   // 0x000000014038C4A0
// iblis: differs the same object under the type this unit uses
void sub_00000001403D47E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x00000001403D47E0

inline unsigned int GAME_NextSkillContext(D2GameStrc* pGame)
{
    if (!pGame)
        return ~0u;
    pGame->nSkillUseCounter = pGame->nSkillUseCounter == 0x7FFFFFFEu ? 1u : pGame->nSkillUseCounter + 1;
    return pGame->nSkillUseCounter;
}

inline D2SkillStrc* SKILLLIST_Get(D2SkillListStrc* pSkills, int nSkillId, int nOwnerGUID)
{
    if (!pSkills)
        return nullptr;
    for (D2SkillStrc* pSkill = pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
    }
    return nullptr;
}
inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    return SKILLLIST_Get(pUnit->pSkills, nSkillId, nOwnerGUID);
}

inline void UNITS_SetSkillContext(D2UnitStrc* pUnit, unsigned int nContext)
{
    pUnit->dwFlags |= 0x40;
    pUnit->dwOwnerGUID = nContext;
}

inline void SKILLLIST_SetUsed(D2SkillListStrc* pSkills, D2SkillStrc* pSkill)
{
    if (!pSkills)
        return;
    pSkills->pUsedSkill = pSkill;
}

inline void UNITS_SetUsedSkill(D2UnitStrc* pUnit, D2SkillStrc* pSkill, unsigned int nContext)
{
    D2_ASSERT(pUnit);
    SKILLLIST_SetUsed(pUnit->pSkills, pSkill);
    UNITS_SetSkillContext(pUnit, nContext);
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline void PATH_SetStepNum(D2DynamicPathStrc* pPath, unsigned char nSteps)
{
    if (!pPath)
        return;
    if (nSteps >= 1 && nSteps <= 19)
        pPath->nBF = nSteps - 1;
    else
        pPath->nBF = 0;
}

// Puts a monster in a mode with a skill as the one in use, or lets it idle when the mode change fails.
// 0x00000001403D4660
int sub_00000001403D4660(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY, unsigned char bDone)
{
    if (nMode >= 16)
        return 0;

    D2ModeChangeStrc tModeChange;
    sub_000000014038CB80(pUnit, nMode, &tModeChange);
    unsigned int nContext = GAME_NextSkillContext(pGame);
    D2_ASSERT(pUnit);
    D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
    UNITS_SetUsedSkill(pUnit, pSkill, nContext);
    PATH_SetStepNum(UNITS_GetDynamicPath(pUnit), 1);
    tModeChange.pTargetUnit = pTarget;
    tModeChange.nX = nX;
    tModeChange.nY = nY;
    tModeChange.bDone = bDone;
    if (D2GAME_ModeChange(pGame, &tModeChange, 0))
        return 1;

    sub_00000001403D47E0(pGame, pUnit, 10);
    return 0;
}
