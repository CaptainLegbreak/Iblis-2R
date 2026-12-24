struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240

struct SkillDesc_1401C7500;
struct Skill_1401C7500
{
    short nSkillId;                         // 0x000
    char unk0x002[0x190 - 0x02];
    int nCalc;                              // 0x190
};

typedef void (*DescLine_1401C7500)();
void sub_00000001401C54D0();   // 0x00000001401C54D0

void sub_00000001401C44A0(unsigned char nVersion, Object_1401B5340* pOwner, SkillDesc_1401C7500* pDesc,
                          Skill_1401C7500* pSkill, int nLevel, DescLine_1401C7500 pfnLine, int nValue, int nExtra,
                          void* pArg1, void* pArg2, void* pArg3, void* pArg4, bool bFlag);   // 0x00000001401C44A0

// Evaluates the skill's description formula at the level and writes the description line with that value.
// 0x00000001401C7500
void sub_00000001401C7500(unsigned char nVersion, Object_1401B5340* pOwner, SkillDesc_1401C7500* pDesc,
                          Skill_1401C7500* pSkill, int nLevel, void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    int nValue = sub_000000014028D240(nVersion, pOwner, pSkill->nCalc, pSkill->nSkillId, nLevel);
    sub_00000001401C44A0(nVersion, pOwner, pDesc, pSkill, nLevel, sub_00000001401C54D0, nValue, 0,
                         pArg1, pArg2, pArg3, pArg4, true);
}
