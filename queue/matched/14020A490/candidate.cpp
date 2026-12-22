struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610

struct SkillDesc_14020A490;
struct Skill_14020A490
{
    short nSkillId;                         // 0x000
    char unk0x002[0x190 - 0x02];
    int nCalc;                              // 0x190
};

typedef void (*DescLine_14020A490)();
void sub_0000000140208460();   // 0x0000000140208460

void sub_0000000140207340(unsigned char nVersion, Object_1402019A0* pOwner, SkillDesc_14020A490* pDesc,
                          Skill_14020A490* pSkill, int nLevel, DescLine_14020A490 pfnLine, int nValue, int nExtra,
                          void* pArg1, void* pArg2, void* pArg3, void* pArg4, bool bFlag);   // 0x0000000140207340

// Evaluates the skill's description formula at the level and writes the description line with that value.
// 0x000000014020A490
void sub_000000014020A490(unsigned char nVersion, Object_1402019A0* pOwner, SkillDesc_14020A490* pDesc,
                          Skill_14020A490* pSkill, int nLevel, void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    int nValue = sub_00000001402C1610(nVersion, pOwner, pSkill->nCalc, pSkill->nSkillId, nLevel);
    sub_0000000140207340(nVersion, pOwner, pDesc, pSkill, nLevel, sub_0000000140208460, nValue, 0,
                         pArg1, pArg2, pArg3, pArg4, true);
}
