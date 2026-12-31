#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct D2SkillsTxt
{
    short nSkillId;                         // 0x000
    char unk0x02[0x23];
    unsigned char nFlags25;                 // 0x025
    char unk0x26[0x1EE];
    short wReqLevel;                        // 0x214
    short nReqStr;                          // 0x216
    short nReqDex;                          // 0x218
    short nReqInt;                          // 0x21A
    short nReqVit;                          // 0x21C
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x30];
    int nSkillLevel;                        // 0x40
    char unk0x44[8];
    int nOwnerGUID;                         // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x84];
    StatList* stats;                        // 0x088
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0xB5];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
// iblis: differs the same object, seen through the types this unit names
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70

inline unsigned char UNITS_GetItemsTxtVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

inline int GetTotal(StatList* pStats, unsigned char nVersion, int nStat)
{
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, nStat << 16, pRecord);
}

inline int STATLIST_GetUnitStat(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, nStat << 16, pRecord);


}

inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, const int& nSkill, unsigned int nOwnerGUID)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkill && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
    }
    return nullptr;

}

inline int SKILLS_GetRequiredLevel(D2UnitStrc* pUnit, const int& nSkill)
{
    D2SkillsTxt* pSkillsTxt = sub_0000000140067390(UNITS_GetItemsTxtVersion(pUnit), nSkill);
    if (!pSkillsTxt)
        return 0x7FFFFFFF;
    int nLevel = pSkillsTxt->wReqLevel;
    D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkill, -1);
    if (pSkill)
        nLevel += pSkill->nSkillLevel;
    return nLevel;

}

inline bool HasLevel(D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    return SKILLS_GetRequiredLevel(pUnit, nSkill) <= nLevel;
}

// Whether a player's level and attributes allow one more point in a skill.
// 0x000000014024BAA0
int sub_000000014024BAA0(D2UnitStrc* pUnit, int nSkill)
{
    D2SkillsTxt* pSkillsTxt = sub_0000000140067390(UNITS_GetItemsTxtVersion(pUnit), nSkill);
    if (!pSkillsTxt)
        return 0;
    if (!(pSkillsTxt->nFlags25 & 4))
        return 0;
        if (!HasLevel(pUnit, nSkill, STATLIST_GetUnitStat(pUnit, 12)))
        return 0;
    const int nStr = STATLIST_GetUnitStat(pUnit, 0);
    if (pSkillsTxt->nReqStr > nStr)
        return 0;
    const int nDex = STATLIST_GetUnitStat(pUnit, 2);
    if (pSkillsTxt->nReqDex > nDex)
        return 0;
    const int nInt = STATLIST_GetUnitStat(pUnit, 1);
    if (pSkillsTxt->nReqInt > nInt)
        return 0;
    const int nVit = STATLIST_GetUnitStat(pUnit, 3);
    if (pSkillsTxt->nReqVit > nVit)
        return 0;
    return 1;
}
