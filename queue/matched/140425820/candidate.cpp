// iblis: std:c++17
// D2Game\src\Skills\SkillBar.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo009_Frenzy (1.14d 0x005D8E00). D2R counts the swings in the used skill (+0x28),
// steps its own frame counter (+0x24) by the unit's animation speed, re-picks the target after the first swing, and
// applies the frenzy stats only when the damage helper (0x140568010) reports a hit.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2AnimSeqTxt;
struct D2DynamicPathStrc;
struct D2GameStrc;
struct D2SkillListStrc;
struct D2SkillStrc;
struct D2UnitStrc;

struct D2SkillStrc
{
    char unk0x00[0x24];
    int nParam1;                            // 0x24
    int nParam2;                            // 0x28
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    char unk0x04[0x4];
    int id;                           // 0x08
    char unk0x0C[0x2C];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    D2AnimSeqTxt* pAnimSeq;                 // 0x40
    char unk0x48[0xC];
    unsigned int dwSeqSpeed;                // 0x54
    char unk0x58[0x10];
    short nAnimationSpeed;                  // 0x68
    char unk0x6A[0x96];
    D2SkillListStrc* pHolder;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlagEx;                   // 0x124
};

struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};

struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};

int sub_000000014024EE60(const D2UnitStrc* pUnit, int nFrame);   // 0x000000014024EE60
// iblis: differs the same object under the type this unit uses
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
int sub_000000014023BB60(D2UnitStrc* pUnit);   // 0x000000014023BB60
D2UnitStrc* sub_00000001403625B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nMonsterId, void* pCallback);   // 0x00000001403625B0
void Drain(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014034FC30
// iblis: differs the same object under the type this unit uses
void sub_00000001403383A0(D2GameStrc*, D2UnitStrc*);   // 0x00000001403383A0
// iblis: differs the same object under the type this unit uses
void PLRMODE_BreakDepletedWeapons(D2GameStrc*, D2UnitStrc*);   // 0x00000001403384C0
// iblis: differs the same object under the type this unit uses
struct GamePrefix;
int sub_0000000140425270(GamePrefix* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel);   // 0x0000000140425270
void sub_0000000140425500(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, D2SkillStrc* pSkill);   // 0x0000000140425500

inline D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* pList)
{
    return pList ? pList->pUsedSkill : nullptr;
}

inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return SKILLS_GetUsedSkillFromSkillList(pUnit->pHolder);
}

inline void SKILLS_AdvanceFrameCounter(int nFrame, int nSpeed, int* pCounter)
{
    while (*pCounter < nFrame << 8)
        *pCounter += nSpeed;
}

inline void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet)
{
    D2_ASSERT(pUnit);
    if (pUnit)
    {
        unsigned int dwFlagEx = pUnit->dwFlagEx;
        if (bSet)
           pUnit->dwFlagEx = dwFlagEx | 0x40;
        else
           pUnit->dwFlagEx = dwFlagEx & ~0x40u;
    }
}

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int)
{
    D2_ASSERT(pUnit);
    if (pUnit)
        return pUnit->id;
    return -1;
}

// 0x0000000140425820
int sub_0000000140425820(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nCurrent = pSkill->nParam1 >> 8;
    ++pSkill->nParam2;
    const int nFrame = sub_000000014024EE60(pUnit, nCurrent);
    SKILLS_AdvanceFrameCounter(nFrame, pUnit->pAnimSeq ? pUnit->dwSeqSpeed : pUnit->nAnimationSpeed, &pSkill->nParam1);
    if (sub_000000014024EE60(pUnit, nFrame) <= nFrame)
    {
        UNITS_SetUnitFlag40(pUnit, 1);
    }

    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (pSkill->nParam2 != 1 || !pTarget)
    {
        const int nAuraRange = sub_000000014023BB60(pUnit) + 4;

        const int nTargetGUID = pTarget ? UNITS_GetUnitId(pTarget, "", 0) : -1;
        pTarget = sub_00000001403625B0(pGame, pUnit, 0, 0, nAuraRange, 0x100003, nTargetGUID, nullptr);
        if (!pTarget)
        {
            return 0;
        }
    }

    Drain(pGame, pUnit, pTarget, 0, true);
    sub_00000001403383A0(pGame, pUnit);
    PLRMODE_BreakDepletedWeapons(pGame, pUnit);
    if (sub_0000000140425270((GamePrefix*)pGame, pUnit, pTarget, nSkillId, nSkillLevel))
    {
        sub_0000000140425500(pGame, pUnit, nSkillId, nSkillLevel, pSkill);
    }

    return 1;
}
