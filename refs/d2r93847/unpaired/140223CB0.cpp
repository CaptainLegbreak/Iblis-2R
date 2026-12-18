// D2Client monster skills: resets the unit's sequence speed and reports success.

struct D2UnitStrc;

void UNITS_SetSequenceSpeed(D2UnitStrc* pUnit, int nSpeed);   // 0x000000014034D9E0

// 0x0000000140223CB0
int sub_0000000140223CB0(D2UnitStrc* pUnit)
{
    UNITS_SetSequenceSpeed(pUnit, 0);
    return 1;
}
