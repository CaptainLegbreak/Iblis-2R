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
bool AssertSkill(const bool* pCheck, ...); // 0x0000000140336CC0

// 0x000000014033CC10
int SKILLS_GetOwnerGUID(const D2SkillStrc* pSkill)
{
    if (!pSkill)
    {
        const bool bValid = pSkill != nullptr;
        if (AssertSkill(&bValid))
            __debugbreak();
    }
    return pSkill->nOwnerGUID;
}
