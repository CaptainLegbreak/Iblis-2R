// D2Game AI: true when the unit is not in state 0x36.

struct D2UnitStrc;

int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0

// 0x00000001404A37D0
bool sub_00000001404A37D0(D2UnitStrc* pUnit)
{
    return STATES_CheckState(pUnit, 0x36) == 0;
}
