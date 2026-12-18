struct D2SkillStrc
{
    const void* pSkillsTxt;
    D2SkillStrc* pNextSkill;
    int nMode;
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;
};
void __debugbreak();
#pragma intrinsic(__debugbreak)
bool AssertSkillData(const bool* pCheck, ...); // 0x0000000140337120

// 0x000000014033D450
D2SkillStrc* SKILLS_GetFirstSkillFromSkillList(D2SkillListStrc* pData)
{
    if (!pData)
    {
        const bool bValid = pData != nullptr;
        if (AssertSkillData(&bValid))
            __debugbreak();
        return 0;
    }
    return pData->pFirstSkill;
}
