#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct Record_1401B7560
{
    short id;                               // 0x000
    char pad002[0x212];
    short nValue_214;                       // 0x214: the level that the skill asks for
    char pad216[8];
    short aReqSkills[3];                    // 0x21E
};
struct Skill
{
    Record_1401B7560* record;               // 0x00
    Skill* pNextSkill;                            // 0x08
    char pad10[0x30];
    int nSkillLevel;                              // 0x40
    char pad44[8];
    int nOwnerGUID;                              // 0x4C
};
struct Skills
{
    Skill* first;                           // 0x00
};
struct Unit
{
    char pad000[0x88];
    StatList* stats;                    // 0x088
    char pad090[0x70];
    Skills* skills;                         // 0x100
    char pad108[0xB5];
    unsigned char version;                  // 0x1BD
};
Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
int sub_000000014024B630(Unit* unit, int id);   // 0x000000014024B630

inline unsigned char UNITS_GetVersion(const Unit* pUnit)
{
    return pUnit ? pUnit->version : 0;
}
inline Record_1401B7560* SKILLS_GetUnitRecord(Unit* pUnit, int nSkillId)
{
    return sub_0000000140067390(!pUnit ? (unsigned char)0 : pUnit->version, nSkillId);
}
inline Skill* SKILLS_GetSkillByIdAndOwner(Skills* pSkills, int nSkillId, int nOwner)
{
    if (!pSkills)
        return nullptr;
    Skill* pSkill = pSkills->first;
    if (!pSkill)
        return nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
        if (pSkill->record->id == nSkillId && pSkill->nOwnerGUID == nOwner)
            return pSkill;
    return nullptr;
}
inline Skill* SKILLS_GetSkillById(Unit* pUnit, int nSkillId, int nOwner)
{
    D2_ASSERT(pUnit);
    return SKILLS_GetSkillByIdAndOwner(pUnit->skills, nSkillId, nOwner);
}
inline Skill* SKILLS_GetFirstSkill(Skills* pSkills)
{
    if (!pSkills)
        return nullptr;
    return pSkills->first;
}
__forceinline int SKILLS_HasSkill(Unit* pUnit, const Record_1401B7560* pRecord)
{
    D2_ASSERT(pUnit);
    Skill* pSkill = SKILLS_GetFirstSkill(pUnit->skills);
    D2_ASSERT(pSkill);
    while (pSkill)
    {
        if (pSkill->record == pRecord)
            return 1;
        pSkill = pSkill->pNextSkill;
    }
    return 0;
}
inline int SKILLS_GetSkillLevel(Unit* pUnit, int nSkillId)
{
    if (!pUnit)
        return 0;
    Skill* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
    if (!pSkill)
        return 0;
    return pSkill->nSkillLevel;
}
inline int SKILLS_GetRequiredLevel(Unit* pUnit, int nSkillId)
{
    Record_1401B7560* pRecord = sub_0000000140067390(UNITS_GetVersion(pUnit), nSkillId);
    if (!pRecord)
        return 0x7FFFFFFF;
    int nRequired = pRecord->nValue_214;
    Skill* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
    if (pSkill)
        nRequired += pSkill->nSkillLevel;
    return nRequired;
}
inline int UNITS_GetTotalStat(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->version, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStatList, nStat << 16, pRecord);
}

// Says whether a unit may learn a skill: its level is high enough and it has the skills that come before.
// 0x000000014024B6E0
int sub_000000014024B6E0(Unit* pUnit, int nSkillId)
{
    Record_1401B7560* pRecord = sub_0000000140067390(UNITS_GetVersion(pUnit), nSkillId);
    if (!pRecord)
        return 0;
    const int nLevel = UNITS_GetTotalStat(pUnit, 12);
    if (SKILLS_GetRequiredLevel(pUnit, nSkillId) > nLevel)
        return 0;
    if (pRecord->aReqSkills[0] < 0)
    {
        if (sub_000000014024B630(pUnit, nSkillId) > nLevel)
            return 0;
    }
    else
    {
        const int nReqSkill = pRecord->aReqSkills[0];
        Record_1401B7560* pReqRecord = SKILLS_GetUnitRecord(pUnit, nReqSkill);
        if (!pReqRecord)
            return 0;
        if (!SKILLS_HasSkill(pUnit, pReqRecord))
            return 0;
        if (SKILLS_GetSkillLevel(pUnit, pRecord->aReqSkills[0]) <= 0)
            return 0;
    }
    if (pRecord->aReqSkills[1] >= 0)
    {
        const int nReqSkill = pRecord->aReqSkills[1];
        Record_1401B7560* pReqRecord = SKILLS_GetUnitRecord(pUnit, nReqSkill);
        if (!pReqRecord)
            return 0;
        if (!SKILLS_HasSkill(pUnit, pReqRecord))
            return 0;
        if (SKILLS_GetSkillLevel(pUnit, pRecord->aReqSkills[1]) <= 0)
            return 0;
    }
    if (pRecord->aReqSkills[2] >= 0)
    {
        const int nReqSkill = pRecord->aReqSkills[2];
        Record_1401B7560* pReqRecord = SKILLS_GetUnitRecord(pUnit, nReqSkill);
        if (!pReqRecord)
            return 0;
        if (!SKILLS_HasSkill(pUnit, pReqRecord))
            return 0;
        if (SKILLS_GetSkillLevel(pUnit, pRecord->aReqSkills[2]) <= 0)
            return 0;
    }
    return 1;
}
