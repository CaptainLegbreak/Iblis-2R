// Sets a unit's own level of a skill: 0 either takes the skill away or keeps it at level 0, anything else adds the
// skill when it's missing. The unit's skill data is refreshed afterwards.
#include "D2Assert.h"

static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char p10[0x30];
    int nSkillLevel;                        // 0x40
    char p44[8];
    int nOwnerGUID;                         // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    char p000[0x100];
    D2SkillListStrc* pSkills;               // 0x100
};
void sub_0000000140248B10(D2UnitStrc* pUnit, int nSkillId, int bDecrement, const char* szFile, int nLine);   // 0x0000000140248B10
D2SkillStrc* sub_0000000140248D50(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140248D50
void sub_0000000140248460(D2UnitStrc* pUnit, int nSkillId, int bRemove);   // 0x0000000140248460

inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    while (pSkill && !(pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID))
        pSkill = pSkill->pNextSkill;
    return pSkill;

}

inline void SetLevel(D2SkillStrc* pSkill, int nSkillLevel)
{
    if (pSkill)
        pSkill->nSkillLevel = nSkillLevel;
}

// 0x0000000140248F70
void sub_0000000140248F70(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bRemove)
{
    if (!nSkillLevel)
    {
        if (bRemove)
        {
            sub_0000000140248B10(pUnit, nSkillId, 0, nullptr, 0);
        }
        else
        {
            D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
            if (pSkill)
                SetLevel(pSkill, 0);
            else
            {
                sub_0000000140248D50(pUnit, nSkillId);
                pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
                if (!pSkill)
                    return;
                SetLevel(pSkill, 0);
            }
        }
    }
    else
    {
        D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
        if (!pSkill)
        {
            D2SkillStrc* pNew = sub_0000000140248D50(pUnit, nSkillId);
            pSkill = pNew;
        }
        if (pSkill)
            SetLevel(pSkill, nSkillLevel);
    }
    sub_0000000140248460(pUnit, nSkillId, 0);
}
