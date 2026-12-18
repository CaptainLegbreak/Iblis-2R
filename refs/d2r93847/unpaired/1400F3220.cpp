// D2Client selection: 1 when the unit (second argument) is a monster (unit type 1), else 0.

struct D2UnitStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0

// 0x00000001400F3220
int sub_00000001400F3220(void* pContext, D2UnitStrc* pUnit)
{
    return UNITS_GetUnitType(pUnit) == 1 ? 1 : 0;
}
