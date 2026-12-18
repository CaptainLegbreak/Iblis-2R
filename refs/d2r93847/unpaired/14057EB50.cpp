// 0x000000014057EB50  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvSt48_SwarmMove (1.14d 0x005CBBF0, SkillMonst.cpp). D2R reads the path through
// an accessor (0x14034AE80) and its path compute takes 1 as its last argument.
struct D2GameStrc;
struct D2UnitStrc;
struct D2SkillStrc;
struct D2DynamicPathStrc;

D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
void sub_0000000140342860(D2DynamicPathStrc* pPath, unsigned char nDistance);   // 0x0000000140342860
void sub_0000000140342A70(D2DynamicPathStrc* pPath, int nType);   // 0x0000000140342A70
void sub_0000000140340E70(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nParam1, int nParam2);   // 0x0000000140340E70
int sub_0000000140341AC0(D2DynamicPathStrc* pPath);   // 0x0000000140341AC0
void SKILLS_SetFlags(D2SkillStrc* ptSkill, int nValue);   // 0x000000014033EC20

// 0x000000014057EB50
int sub_000000014057EB50(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!SKILLS_GetTargetUnit(pGame, pUnit))
    {
        return 0;
    }

    D2DynamicPathStrc* pDynamicPath = sub_000000014034AE80(pUnit);
    if (!pDynamicPath)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    sub_0000000140342860(pDynamicPath, 5);
    sub_0000000140342A70(pDynamicPath, 2);
    sub_0000000140340E70(pDynamicPath, pUnit, 0, 1);
    if (!sub_0000000140341AC0(pDynamicPath))
    {
        sub_0000000140342A70(pDynamicPath, 1);
        sub_0000000140340E70(pDynamicPath, pUnit, 0, 1);
        if (!sub_0000000140341AC0(pDynamicPath))
        {
            return 0;
        }
    }

    SKILLS_SetFlags(pSkill, 1);
    return 1;
}
