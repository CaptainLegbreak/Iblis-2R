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
    int nCharges;
};
struct D2SkillListStrc { const D2SkillStrc* pFirstSkill; };
D2SkillListStrc* UNITS_GetSkillList(D2UnitStrc* pUnit);   // 0x000000014034B6E0
void __debugbreak();
#pragma intrinsic(__debugbreak)
bool AssertSkill(const bool* pCheck, ...); // 0x0000000140336C30

// 0x000000014033CAA0
int SKILLS_GetSkillInfo(const D2SkillStrc* pSkill, int* pOwnerGUID, int* pSkillId, int* pSkillLevel, int* pCharges)
{
    if (!pSkill)
    {
        const bool bValid = pSkill != nullptr;
        if (AssertSkill(&bValid))
            __debugbreak();
    }
    const int nOwner = pSkill->nOwnerGUID;
    if (nOwner == -1)
        return 0;
    if (pOwnerGUID)
        *pOwnerGUID = nOwner;
    if (pSkillId)
        *pSkillId = pSkill->pSkillsTxt->nSkillId;
    if (pSkillLevel)
        *pSkillLevel = pSkill->nLevel;
    if (pCharges)
        *pCharges = pSkill->nCharges;
    return 1;
}
