// 0x000000014057E6D0  D2Game\src\Skills\SkillMonst.cpp  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvSt43_MaggotEgg (1.14d): D2R clears the three unit flags through their setters
// (0x14034DB10, 0x14034E5A0, 0x14034EE20), then gives the egg its dead collision (0x140341600).
struct D2GameStrc;
struct D2UnitStrc;

void UNITS_SetUnitFlag04(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DB10
void sub_000000014034E5A0(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E5A0
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20
void sub_0000000140341600(D2UnitStrc* pUnit, int bSet);   // 0x0000000140341600

// 0x000000014057E6D0
int sub_000000014057E6D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    UNITS_SetUnitFlag04(pUnit, 0);
    sub_000000014034E5A0(pUnit, 0);
    sub_000000014034EE20(pUnit, 0);
    sub_0000000140341600(pUnit, 1);
    return 1;
}
