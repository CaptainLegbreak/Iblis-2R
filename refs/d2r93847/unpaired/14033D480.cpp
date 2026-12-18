struct D2SkillsTxt
{
    unsigned char pad0000[0x228];
    unsigned char nManaShift;
    unsigned char pad0229;
    short nMana;
    short nLevelMana;
};
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId); // 0x0000000140097790
bool AssertSkillRecord(const bool* pCheck, ...); // 0x0000000140336C60
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x000000014033D480
int SKILLS_GetManaCosts(unsigned char nDataSet, int nSkillId, int nLevel)
{
    const auto* pRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pRecord)
    {
        const bool bValid = pRecord != nullptr;
        if (AssertSkillRecord(&bValid))
            __debugbreak();
    }
    const int nCost = ((pRecord->nLevelMana * (nLevel - 1) + pRecord->nMana) << pRecord->nManaShift) >> 8;
    return nCost >= 0 ? nCost : 0;
}
