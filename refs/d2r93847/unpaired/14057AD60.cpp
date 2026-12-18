// 0x000000014057AD60  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo083_FireHit (1.14d): drain the attacker's item durability against the target,
// free the attacker/defender combat list, then start the skill.
struct D2GameStrc;
struct D2UnitStrc;

D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0
void sub_000000014044BF50(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender);   // 0x000000014044BF50
int sub_000000014043B3E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bForce);   // 0x000000014043B3E0

// 0x000000014057AD60
int sub_000000014057AD60(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    sub_000000014044BF50(pGame, pUnit, pTarget);
    return sub_000000014043B3E0(pGame, pUnit, nSkillId, nSkillLevel, 0);
}
