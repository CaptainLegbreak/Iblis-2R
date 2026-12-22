struct D2SkillStrc;
struct D2SkillListStrc
{
    char pad00[0x18];
    D2SkillStrc* pUsedSkill;                // +0x18
};
// 93847: 0x000000014033E090 (no function here; every other marker is this build's)
D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* pList)
{
    return pList ? pList->pUsedSkill : nullptr;
}
