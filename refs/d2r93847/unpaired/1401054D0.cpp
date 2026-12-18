// True for a hireling (MONSTERS_GetHirelingAct) that 0x1403AE5E0 accepts with 0. Written from the disassembly.

struct D2UnitStrc;

unsigned int MONSTERS_GetHirelingAct(D2UnitStrc* pUnit);   // 0x00000001403AF240
bool sub_00000001403AE5E0(D2UnitStrc* pUnit, int nArg);   // 0x00000001403AE5E0

// 0x00000001401054D0
bool sub_00000001401054D0(D2UnitStrc* pUnit)
{
    return MONSTERS_GetHirelingAct(pUnit) && sub_00000001403AE5E0(pUnit, 0);
}
