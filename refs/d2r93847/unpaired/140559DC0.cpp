// 0x0000000140559DC0  D2Game\src\Skills\SkillNec.cpp  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo055_CorpseExplosion (1.14d), with D2R's inlined corpse check: a selectable
// corpse target is exploded by 0x14055DA50.
struct D2GameStrc;
struct D2UnitStrc;

D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int sub_000000014033A4F0_IsCorpseSelectable(D2UnitStrc* pUnit, unsigned char nValue);   // 0x000000014033A4F0
int sub_000000014055DA50(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, int, bool);   // 0x000000014055DA50

// 0x0000000140559DC0
int sub_0000000140559DC0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget || !sub_000000014033A4F0_IsCorpseSelectable(pTarget, 0))
    {
        return 0;
    }

    return sub_000000014055DA50(pGame, pUnit, pTarget, nSkillId, nSkillLevel, false);
}
