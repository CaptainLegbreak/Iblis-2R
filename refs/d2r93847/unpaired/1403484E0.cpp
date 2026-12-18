// True when 0x140348510 accepts the unit and no restricting state is on it. Written from the disassembly.

struct D2UnitStrc;

int sub_0000000140348510(D2UnitStrc* pUnit);   // 0x0000000140348510
int STATES_CheckStateMaskRestrictOnUnit(D2UnitStrc* pUnit);   // 0x0000000140336250

// 0x00000001403484E0
bool sub_00000001403484E0(D2UnitStrc* pUnit)
{
    if (sub_0000000140348510(pUnit) && !STATES_CheckStateMaskRestrictOnUnit(pUnit))
    {
        return true;
    }

    return false;
}
