// Runs 0x14016C4C0 when the unit is in a mode other than 0, and reports success.

struct D2UnitStrc;

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void sub_000000014016C4C0();   // 0x000000014016C4C0

// 0x00000001401CAB80
bool sub_00000001401CAB80(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitMode(pUnit))
    {
        sub_000000014016C4C0();
    }
    return true;
}
