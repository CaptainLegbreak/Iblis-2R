#include "D2Assert.h"
// Fills a unit's status record: life, mana and stamina with their maxima (stats 6 to 11), then the skill id and the
// +0x44 value of the unit's left and right skills (0 and -1 where no skill is set).
struct StatList;
struct StatRecord;
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10

struct Skill_14031B620
{
    const short* pSkillTxt;                 // 0x00
    char unk0x08[0x3C];
    int nValue44;                           // 0x44
};
struct SkillHolder_14031B620
{
    void* pFirst;                           // 0x00
    Skill_14031B620* pLeftSkill;                  // 0x08
    Skill_14031B620* pRightSkill;                 // 0x10
};
struct D2UnitStrc
{
    char gap00[0x88];
    StatList* stats;                        // 0x88
    char gap90[0x100 - 0x90];
    SkillHolder_14031B620* pHolder;                // 0x100
    char gap108[0x1BD - 0x108];
    unsigned char tableIndex;               // 0x1BD
};
struct Vitals_14031B620
{
    int nLife;                              // 0x00
    int nMaxLife;                           // 0x04
    int nMana;                              // 0x08
    int nMaxMana;                           // 0x0C
    int nStamina;                           // 0x10
    int nMaxStamina;                        // 0x14
    int nRightSkillId;                        // 0x18
    int nLeftSkillId;                         // 0x1C
    int nRightValue;                           // 0x20
    int nLeftValue;                            // 0x24
};

inline int GetStat_14031B620(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = (StatRecord*)sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, nStat << 16, pRecord);
}

// 0x000000014031B620
void sub_000000014031B620(D2UnitStrc* pUnit, Vitals_14031B620* pOut)
{
    pOut->nLife = GetStat_14031B620(pUnit, 6);
    pOut->nMaxLife = GetStat_14031B620(pUnit, 7);
    pOut->nMana = GetStat_14031B620(pUnit, 8);
    pOut->nMaxMana = GetStat_14031B620(pUnit, 9);
    pOut->nStamina = GetStat_14031B620(pUnit, 10);
    pOut->nMaxStamina = GetStat_14031B620(pUnit, 11);
    D2_ASSERT(pUnit);
    Skill_14031B620* pLeftSkill = pUnit->pHolder->pLeftSkill;
    if (pLeftSkill)
    {
        pOut->nLeftValue = pLeftSkill->nValue44;
        pOut->nLeftSkillId = *pLeftSkill->pSkillTxt;
    }
    else
    {
        pOut->nLeftValue = -1;
        pOut->nLeftSkillId = 0;
    }
    Skill_14031B620* pRightSkill = pUnit->pHolder->pRightSkill;
    if (pRightSkill)
    {
        pOut->nRightValue = pRightSkill->nValue44;
        pOut->nRightSkillId = *pRightSkill->pSkillTxt;
    }
    else
    {
        pOut->nRightSkillId = 0;
        pOut->nRightValue = -1;
    }
}
