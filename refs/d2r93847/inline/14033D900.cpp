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
bool AssertSkillData(const bool* pCheck, ...); // 0x0000000140336BD0

// 0x000000014033D900
int SKILLS_GetSkillMode(D2SkillStrc* pData)
{
    if (!pData)
    {
        const bool bValid = pData != nullptr;
        if (AssertSkillData(&bValid))
            __debugbreak();
        return 0;
    }
    return pData->nMode;
}
