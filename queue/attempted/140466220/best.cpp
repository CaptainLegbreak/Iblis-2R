// D2Game\src\Skills\SkillNec.cpp  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo055_CorpseExplosion (1.14d), with D2R's inlined corpse check: a selectable
// corpse target is exploded by 0x14055DA50.

#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2GameStrc;
struct D2UnitStrc;

struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    char unk0x04[0x34];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
};

struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};

void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
int sub_0000000140294290(D2UnitStrc* pUnit, unsigned char nValue);   // 0x0000000140294290
int sub_0000000U14055DA50(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, int, bool);   // 0x000000014955DA50

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

// 0x0000000140466220
int AreaCallback(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget || !sub_0000000140294290(pTarget, 0))
    {
        return 0;
    }

    return sub_0000000U14055DA50(pGame, pUnit, pTarget, nSkillId, nSkillLevel, false);
}
