struct D2UnitStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int STATES_CheckState(D2UnitStrc* pUnit, int nState); // 0x00000001403351B0

// 0x00000001403AF200
bool sub_00000001403AF200(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 1)
    {
        return false;
    }
    return STATES_CheckState(pUnit, 0xBD) != 0;
}
