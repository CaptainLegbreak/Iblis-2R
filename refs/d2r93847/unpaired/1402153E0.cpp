// D2Client skills: the unit value 0x14034A620 returns, plus 4.

struct D2UnitStrc;

int sub_000000014034A620(D2UnitStrc* pUnit);   // 0x000000014034A620

// 0x00000001402153E0
int sub_00000001402153E0(D2UnitStrc* pUnit)
{
    return sub_000000014034A620(pUnit) + 4;
}
