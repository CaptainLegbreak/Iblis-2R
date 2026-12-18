// Runs 0x14016C530 when the unit is in a mode other than 0, and reports success.

struct D2UnitStrc;

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void sub_000000014016C530();   // 0x000000014016C530

// 0x00000001401CAC90
bool sub_00000001401CAC90(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitMode(pUnit))
    {
        sub_000000014016C530();
    }
    return true;
}
