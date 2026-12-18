// Unique-monster callback: a monster in mode 0 (death) gets state 0x6B set. Written from the disassembly.

struct D2GameStrc;
struct D2UnitStrc;

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0

// 0x00000001404A1E20
void sub_00000001404A1E20(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitMode(pUnit) == 0)
    {
        STATES_ToggleState(pUnit, 0x6B, 1);
    }
}
