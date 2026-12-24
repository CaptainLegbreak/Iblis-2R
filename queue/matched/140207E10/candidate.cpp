struct SkillsTxt_14020CE10 { short nSkillId; };
struct Skill_14020CE10 { SkillsTxt_14020CE10* pSkillsTxt; };
struct SkillsRecord_14020CE10{short skillId;};
struct Record_140078600 { char pad00[0x14]; int nCalc1; int nCalc2; };
Record_140078600* sub_0000000140078600(unsigned char nType, int nId);   // 0x0000000140078600
// iblis: differs only the two calc offsets at 0x14 and 0x18 are read here
struct Unit_1402844D0;
bool sub_00000001402844D0(Unit_1402844D0* pUnit);   // 0x00000001402844D0
struct Object_1402019A0;
int sub_00000001402C1710(unsigned char version, Object_1402019A0* unit, int offset, int id, int level);   // 0x00000001402C1710
void sub_0000000140207B30(unsigned char,void*,Skill_14020CE10*,SkillsRecord_14020CE10*,int,int*,int*,int*,int*); // 0x0000000140207B30
typedef void (*SkillDamageFn_140207E10)(unsigned char, void*, Skill_14020CE10*, SkillsRecord_14020CE10*, int, int*, int*, int*, int*);
void sub_0000000140207290(unsigned char, void*, Skill_14020CE10*, SkillsRecord_14020CE10*, int, int*, int*, int*, int*);   // 0x0000000140207290
void sub_0000000140207340(unsigned char nVersion, void* pUnit, Skill_14020CE10* pSkill, SkillsRecord_14020CE10* pRecord, int nLevel,
                          SkillDamageFn_140207E10 pfnEvaluate, int nValue1, int nValue2, int* pMin, int* pMax, int* pColor, int* pOther, bool bDual);   // 0x0000000140207340

// Skill description damage: for a unit that can dual wield, both calc values go to the per-weapon builder, otherwise the plain one.
// 0x0000000140207E10
void sub_0000000140207E10(unsigned char nVersion, void* pUnit, Skill_14020CE10* pSkill, SkillsRecord_14020CE10* pRecord, int nLevel,
                          int* pMin, int* pMax, int* pColor, int* pOther)
{
    if (!pSkill)
        return;
    if (!pRecord)
        return;
    Record_140078600* pDesc = sub_0000000140078600(nVersion, pRecord->skillId);
    if (!pDesc)
        return;
    if (sub_00000001402844D0((Unit_1402844D0*)pUnit))
    {
        const int nValue1 = sub_00000001402C1710(nVersion, (Object_1402019A0*)pUnit, pDesc->nCalc1, pSkill->pSkillsTxt->nSkillId, nLevel);
        const int nValue2 = sub_00000001402C1710(nVersion, (Object_1402019A0*)pUnit, pDesc->nCalc2, pSkill->pSkillsTxt->nSkillId, nLevel);
        sub_0000000140207340(nVersion, pUnit, pSkill, pRecord, nLevel, sub_0000000140207290, nValue1, nValue2, pMin, pMax, pColor, pOther, true);
    }
    else
    {
        sub_0000000140207B30(nVersion, pUnit, pSkill, pRecord, nLevel, pMin, pMax, pColor, pOther);
    }
}
