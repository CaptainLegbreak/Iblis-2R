struct D2UnitStrc;
struct D2SkillsTxt { short nSkillId; };
struct D2SkillStrc
{
    const D2SkillsTxt* pSkillsTxt;
    const D2SkillStrc* pNextSkill;
    unsigned char pad0010[0x30];
    int nLevel;
    unsigned char pad0044[8];
    int nOwnerGUID;
};
struct D2SkillListStrc { const D2SkillStrc* pFirstSkill; };
D2SkillListStrc* UNITS_GetSkillList(D2UnitStrc* pUnit);   // 0x000000014034B6E0
void __debugbreak();
#pragma intrinsic(__debugbreak)
bool AssertSkillList(const bool* pCheck, ...); // 0x0000000140336E70

// 0x000000014033D330
int SKILLS_GetNativeSkillLevel(D2UnitStrc* pUnit, int nSkillId)
{
    if (!pUnit)
        return 0;
    const auto* pList = UNITS_GetSkillList(pUnit);
    if (!pList)
    {
        const bool bValid = pList != nullptr;
        if (AssertSkillList(&bValid))
            __debugbreak();
        return 0;
    }
    for (auto* pSkill = pList->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1)
            return pSkill->nLevel;
    }
    return 0;
}
