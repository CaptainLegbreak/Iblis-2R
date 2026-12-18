struct D2UnitStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0

// 0x0000000140194F60
int sub_0000000140194F60(D2UnitStrc* pUnit)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 2:
        return 1;
    }

    return 0;
}
