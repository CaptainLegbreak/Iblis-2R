// D2Game\src\Skills\SkillBar.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo070_DoubleSwing (1.14d 0x005D8470). D2R alternates by the sequence frame's
// parity, picks the second target through the aura-target search with the first target's id, and both swings go
// through the shared attack helper 0x140567070 with the skill's hit class (+0x24D, 0x80 when unset).

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2GameStrc;
struct D2SkillsTxt;
struct D2UnitStrc;

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;                 // 0x106
};

struct D2SkillsTxt
{
    char unk0x00[0x24D];
    unsigned char nHitClass;                // 0x24D
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    char unk0x04[0x4];
    unsigned int id;                  // 0x08
    char unk0x0C[0x2C];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0xC];
    int n4C;                   // 0x4C
    char unk0x50[0xD4];
    unsigned int dwFlagEx;                   // 0x124
};

struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};

const D2SkillsTxt* sub_000000014006CD90(unsigned char nItemsTxtVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
int sub_0000000140282B00(D2UnitStrc* pUnit);   // 0x0000000140282B00
D2UnitStrc* sub_00000001403AE2C0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nMonsterId, void* pCallback);   // 0x00000001403AE2C0
void sub_000000014027EC60(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014027EC60
// iblis: differs the same object under the type this unit uses
void GenericAttack(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, void*, int, int, int, unsigned char, bool);   // 0x000000014046E940
// iblis: differs the same object under the type this unit uses
void Drain(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014039B150
// iblis: differs the same object under the type this unit uses

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline int UNITS_GetSequenceFrame(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->n4C >> 8;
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

inline int UNITS_GetAttackRange(D2UnitStrc* pUnit)
{
    return sub_0000000140282B00(pUnit) + 4;
}

inline unsigned int UNITS_GetUnitId(const D2UnitStrc* pUnit, const char* szFile, int nLine)
{
    return pUnit ? pUnit->id : 0xFFFFFFFFu;
}

// 0x000000014046F890
int sub_000000014046F890(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (UNITS_GetSequenceFrame(pUnit) & 1)
    {
        UNITS_SetUnitFlag40(pUnit, 1);

        const int nAuraRange = UNITS_GetAttackRange(pUnit);
        unsigned int nTargetGUID = 0xFFFFFFFF;
        if (pTarget)
        {
            nTargetGUID = UNITS_GetUnitId(pTarget, "", 0);
        }

        pTarget = sub_00000001403AE2C0(pGame, pUnit, 0, 0, nAuraRange, 0x100003, nTargetGUID, nullptr);
        if (!pTarget)
        {
            return 0;
        }

        sub_000000014027EC60(pUnit, pTarget);
    }
    else if (!pTarget)
    {
        return 0;
    }

    GenericAttack(pGame, pUnit, pTarget, (void*)pSkillsTxtRecord, nSkillId, nSkillLevel, 0, pSkillsTxtRecord->nHitClass ? pSkillsTxtRecord->nHitClass : 0x80, false);
    Drain(pGame, pUnit, pTarget, 0, true);
    return 1;
}
