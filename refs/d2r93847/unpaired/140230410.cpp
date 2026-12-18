// True when the unit's skill target passes SKILLS_IsFindItemCorpse.
struct D2UnitStrc;

D2UnitStrc* sub_000000014009A570_GetSkillTarget(D2UnitStrc* pUnit);   // 0x000000014009A570
int SKILLS_IsFindItemCorpse(D2UnitStrc* pUnit);   // 0x000000014033A510

// 0x0000000140230410
int sub_0000000140230410(D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = sub_000000014009A570_GetSkillTarget(pUnit);
    if (pTarget && SKILLS_IsFindItemCorpse(pTarget))
    {
        return 1;
    }

    return 0;
}
