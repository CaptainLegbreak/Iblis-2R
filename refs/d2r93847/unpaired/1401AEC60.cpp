// Flags a client missile's owner (UNITFLAGEX 0x40000) on hit. Body from Iblis-Codex's MISSILE_CltHitFlagOwner
// (Missile.cpp); D2R sets the flag through UNITS_SetFlag.
struct D2UnitStrc;

D2UnitStrc* CUNIT_GetOwnerUnit(D2UnitStrc* pUnit);   // 0x000000014009A7B0
void UNITS_SetFlag(D2UnitStrc* pItem, int nFlag, int bSet);   // 0x000000014034E140

// 0x00000001401AEC60
int MISSILE_CltHitFlagOwner(D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    D2UnitStrc* pOwner = CUNIT_GetOwnerUnit(pMissile);
    if (pOwner)
    {
        UNITS_SetFlag(pOwner, 0x40000, 1);
    }

    return 1;
}
