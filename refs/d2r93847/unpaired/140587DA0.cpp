// 0x0000000140587DA0  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvSt61_SelfResurrect (1.14d). D2R takes the unit type without a null check, clears
// the three unit flags through their setters, and gives the unit footprint collision mask 0x100.
struct D2GameStrc;
struct D2UnitStrc;
struct D2DynamicPathStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int SKILLS_ResurrectUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001405784D0
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20
void UNITS_SetUnitFlag04(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DB10
void sub_000000014034E5A0(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E5A0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void PATH_SetFootprintCollisionMask(D2DynamicPathStrc* pDynamicPath, int nCollisionMask);   // 0x0000000140342670

// 0x0000000140587DA0
int sub_0000000140587DA0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (UNITS_GetUnitType(pUnit) != 1)
    {
        return 0;
    }

    SKILLS_ResurrectUnit(pGame, pUnit);
    sub_000000014034EE20(pUnit, 0);
    UNITS_SetUnitFlag04(pUnit, 0);
    sub_000000014034E5A0(pUnit, 0);
    PATH_SetFootprintCollisionMask(sub_000000014034AE80(pUnit), 0x100);
    return 1;
}
