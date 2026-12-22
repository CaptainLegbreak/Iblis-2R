#include "D2Assert.h"

struct Skill_1401C27A0
{
    char unk0x00[0x14];
    int nFlags;                             // 0x14
};
struct Skills_1401C27A0
{
    char unk0x00[0x18];
    Skill_1401C27A0* pUsedSkill;            // 0x18
};
struct D2UnitStrc
{
    char unk0x00[0x4C];
    int n4C;                      // 0x4C
    int n50;                          // 0x50
    char unk0x54[0x100 - 0x54];
    Skills_1401C27A0* pHolder;              // 0x100
    char unk0x108[0x1BD - 0x108];
    unsigned char tableIndex;               // 0x1BD, the data version
};
struct SkillsTxt_1401C27A0
{
    char unk0x00[0x190];
    int dwCalc1;                            // 0x190
    int dwCalc2;                            // 0x194
};
struct Object_1402019A0;
void* sub_000000014006CD90(unsigned char, int);   // 0x000000014006CD90
// iblis: differs this unit's own view of the types; same registers and sizes
int sub_00000001402C1610(unsigned char, Object_1402019A0*, int, int, int);   // 0x00000001402C1610

inline unsigned char UNITS_GetVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}
inline Skill_1401C27A0* UNITS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pHolder ? pUnit->pHolder->pUsedSkill : nullptr;
}
inline void UNITS_SetFrame(D2UnitStrc* pUnit, int nFrame)
{
    pUnit->n4C = (nFrame << 8) + (unsigned char)pUnit->n4C;
    pUnit->n50 = pUnit->n4C;
}

// Sets the animation frame of a unit that uses the skill to the record's first formula, or to the second one (once) when
// the used skill's flag 2 is set.
// 0x00000001401C27A0
int sub_00000001401C27A0(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    SkillsTxt_1401C27A0* pRecord = (SkillsTxt_1401C27A0*)sub_000000014006CD90(nVersion, nSkillId);
    if (!pRecord)
        return 0;
    Skill_1401C27A0* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
        return 0;
    if (pSkill->nFlags & 2)
    {
        pSkill->nFlags = 0;
        UNITS_SetFrame(pUnit, sub_00000001402C1610(nVersion, (Object_1402019A0*)pUnit, pRecord->dwCalc2, nSkillId, nSkillLevel));
        return 1;
    }
    UNITS_SetFrame(pUnit, sub_00000001402C1610(nVersion, (Object_1402019A0*)pUnit, pRecord->dwCalc1, nSkillId, nSkillLevel));
    return 1;
}
