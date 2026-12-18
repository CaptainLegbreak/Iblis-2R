struct D2GameStrc;
struct D2UnitStrc;
void sub_000000014034E790(D2UnitStrc*, int); // 0x000000014034E790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*, D2UnitStrc*); // 0x000000014048FE20
void sub_000000014044B2B0(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, bool); // 0x000000014044B2B0
// 0x000000014055CC50
int SKILLNEC_QueueTargetHit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014034E790(pUnit, 1);
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    return 1;
}
