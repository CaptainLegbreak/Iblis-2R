struct D2GameStrc;
struct D2UnitStrc;
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
int sub_000000014034C2C0(D2UnitStrc*); // 0x000000014034C2C0
int sub_000000014034F5A0(D2UnitStrc*); // 0x000000014034F5A0
int sub_000000014048E460(D2GameStrc*, D2UnitStrc*, D2UnitStrc*); // 0x000000014048E460
// 0x0000000140597840
int AIUTIL_CheckLivingTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    switch (UNITS_GetUnitType(pTarget))
    {
    case 0:
    case 1:
        if (!sub_000000014034C2C0(pTarget) && sub_000000014034F5A0(pTarget))
            return sub_000000014048E460(pGame, pUnit, pTarget);
        break;
    }
    return 0;
}
