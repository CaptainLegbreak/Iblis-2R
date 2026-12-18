// 0x000000014057DD90  (D2R)
// A monster skill that sets three unit flags (0x14034DB10, 0x14034E5A0, 0x14034EE20).
struct D2GameStrc;
struct D2UnitStrc;

void UNITS_SetUnitFlag04(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DB10
void sub_000000014034E5A0(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E5A0
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20

// 0x000000014057DD90
int sub_000000014057DD90(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    UNITS_SetUnitFlag04(pUnit, 1);
    sub_000000014034E5A0(pUnit, 1);
    sub_000000014034EE20(pUnit, 1);
    return 1;
}
