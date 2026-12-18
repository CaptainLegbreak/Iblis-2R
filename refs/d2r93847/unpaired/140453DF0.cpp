// 0x0000000140453DF0  Source/D2Game/Missiles/MissMode.cpp
// A missile server damage function D2R added: when the missile's owner passes 0x14034FBA0's test negatively, the
// hit unit gets 0x14034F010(unit, 1).
struct D2GameStrc;
struct D2UnitStrc;
struct D2DamageStrc;

D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_000000014034FBA0(D2UnitStrc* pUnit);   // 0x000000014034FBA0
void sub_000000014034F010(D2UnitStrc* pUnit, int nValue);   // 0x000000014034F010

// 0x0000000140453DF0
void sub_0000000140453DF0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage)
{
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (pOwner && !sub_000000014034FBA0(pOwner) && pUnit)
    {
        sub_000000014034F010(pUnit, 1);
    }
}
