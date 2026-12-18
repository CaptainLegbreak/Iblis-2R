// 0x000000014045CE40  D2Game\src\Missiles\MissMode.cpp  (D2R)
// A missile hit that misses its own owner while the owner has state 13; otherwise the default hit result (2).
struct D2GameStrc;
struct D2UnitStrc;

D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0

// 0x000000014045CE40
int sub_000000014045CE40(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    int nResult = 2;
    if (pUnit)
    {
        D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
        if (pOwner && pUnit == pOwner && STATES_CheckState(pOwner, 13))
        {
            nResult = 0;
        }
    }

    return nResult;
}
