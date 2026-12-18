struct D2GameStrc;
struct D2UnitStrc;
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*, D2UnitStrc*); // 0x000000014048FE20
int SKILLS_IsFindItemCorpse(D2UnitStrc*); // 0x000000014033A510
int STATES_CheckState(D2UnitStrc*, int); // 0x00000001403351B0
// 0x0000000140569BB0
int SKILLBAR_CheckFindItemTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    const int bAllowed = SKILLS_IsFindItemCorpse(pTarget);
    if (bAllowed && STATES_CheckState(pTarget, 0x76))
        return 0;
    return bAllowed;
}
