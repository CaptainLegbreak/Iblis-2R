struct SkillsTxt_1401C9E80 { short nSkillId; };
struct Skill_1401C9E80 { SkillsTxt_1401C9E80* pSkillsTxt; };
struct SkillsRecord_1401C9E80{short skillId;};
struct Record_14006E6C0 { char pad00[0x14]; int nCalc1; int nCalc2; };
Record_14006E6C0* sub_000000014006E6C0(unsigned char nType, int nId);   // 0x000000014006E6C0
// iblis: differs only the two calc offsets at 0x14 and 0x18 are read here
struct Unit_14023D4E0;
bool sub_000000014023D4E0(Unit_14023D4E0* pUnit);   // 0x000000014023D4E0
struct Object_1401B5340;
int sub_000000014028D340(unsigned char version, Object_1401B5340* unit, int offset, int id, int level);   // 0x000000014028D340
void sub_00000001401C4BA0(unsigned char,void*,Skill_1401C9E80*,SkillsRecord_1401C9E80*,int,int*,int*,int*,int*); // 0x00000001401C4BA0
typedef void (*SkillDamageFn_1401C4E80)(unsigned char, void*, Skill_1401C9E80*, SkillsRecord_1401C9E80*, int, int*, int*, int*, int*);
void sub_00000001401C43F0(unsigned char, void*, Skill_1401C9E80*, SkillsRecord_1401C9E80*, int, int*, int*, int*, int*);   // 0x00000001401C43F0
void sub_00000001401C44A0(unsigned char nVersion, void* pUnit, Skill_1401C9E80* pSkill, SkillsRecord_1401C9E80* pRecord, int nLevel,
                          SkillDamageFn_1401C4E80 pfnEvaluate, int nValue1, int nValue2, int* pMin, int* pMax, int* pColor, int* pOther, bool bDual);   // 0x00000001401C44A0

// Skill description damage: for a unit that can dual wield, both calc values go to the per-weapon builder, otherwise the plain one.
// 0x00000001401C4E80
void sub_00000001401C4E80(unsigned char nVersion, void* pUnit, Skill_1401C9E80* pSkill, SkillsRecord_1401C9E80* pRecord, int nLevel,
                          int* pMin, int* pMax, int* pColor, int* pOther)
{
    if (!pSkill)
        return;
    if (!pRecord)
        return;
    Record_14006E6C0* pDesc = sub_000000014006E6C0(nVersion, pRecord->skillId);
    if (!pDesc)
        return;
    if (sub_000000014023D4E0((Unit_14023D4E0*)pUnit))
    {
        const int nValue1 = sub_000000014028D340(nVersion, (Object_1401B5340*)pUnit, pDesc->nCalc1, pSkill->pSkillsTxt->nSkillId, nLevel);
        const int nValue2 = sub_000000014028D340(nVersion, (Object_1401B5340*)pUnit, pDesc->nCalc2, pSkill->pSkillsTxt->nSkillId, nLevel);
        sub_00000001401C44A0(nVersion, pUnit, pSkill, pRecord, nLevel, sub_00000001401C43F0, nValue1, nValue2, pMin, pMax, pColor, pOther, true);
    }
    else
    {
        sub_00000001401C4BA0(nVersion, pUnit, pSkill, pRecord, nLevel, pMin, pMax, pColor, pOther);
    }
}
