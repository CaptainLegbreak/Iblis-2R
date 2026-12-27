#include "D2Assert.h"
struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char pad08[0x0C];
    unsigned int nFlags;                    // 0x14
    char pad18[0x34];
    int nOwnerGUID;                         // 0x4C
};
struct D2SkillListStrc
{
    char pad00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char pad00C[0xF4];
    D2SkillListStrc* pSkills;               // 0x100
    char pad108[0x1C];
    unsigned int dwFlags;                   // 0x124
    char pad128[0x95];
    unsigned char nDataSet;                 // 0x1BD
};
extern unsigned int g_0000000141C79000[8];   // 0x0000000141C79000
extern unsigned int g_0000000141DCF2F0[8];   // 0x0000000141DCF2F0
extern unsigned int g_0000000141DD2360;   // 0x0000000141DD2360
int SKILLS_GetBonusSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs the same objects, seen through the types this unit names
D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140067390
// iblis: differs the same objects, seen through the types this unit names
int sub_0000000140183300(D2UnitStrc* pUnit);   // 0x0000000140183300
inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit) { return pUnit->pSkills ? pUnit->pSkills->pUsedSkill : nullptr; }

inline bool IsDue_1400D81B0(unsigned int nUnitId)
{
    unsigned int* pEnd = g_0000000141C79000 + 8;
    unsigned int* p = g_0000000141C79000;
    for (; p != pEnd; ++p)
        if (*p == nUnitId)
            break;
    if (p == pEnd)
        return false;
    return g_0000000141DD2360 >= g_0000000141DCF2F0[p - g_0000000141C79000];
}
inline void Prepare_1400D81B0(D2UnitStrc* pUnit)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
        return;
    const int nSkillId = pSkill->pSkillsTxt->nSkillId;
    if (pSkill->nOwnerGUID == -1)
        SKILLS_GetBonusSkillLevel(pUnit, pSkill, 0);
    D2_ASSERT(pUnit->nDataSet >= 1 && pUnit->nDataSet <= 3);
    SKILLS_GetSkillsTxtRecord(pUnit->nDataSet, nSkillId);
}

// 0x00000001400D81B0
void sub_00000001400D81B0(D2UnitStrc* pUnit, int bSilent)
{
    D2_ASSERT(pUnit);
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
        return;
    unsigned int nFlags = pSkill->nFlags;
    if (IsDue_1400D81B0(pUnit->dwUnitId))
        nFlags |= 0x8000;
    if (nFlags & 1)
        nFlags |= 2;
    pSkill->nFlags = nFlags;
    if (nFlags & 0x8000)
        Prepare_1400D81B0(pUnit);
    const unsigned int nHeld = nFlags & 1;
    const bool bShow = !bSilent && !(pUnit->dwFlags & 0x40);
    if (nHeld || bShow)
        sub_0000000140183300(pUnit);
}
