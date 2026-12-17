// Source/D2Game/Objects/ObjMode.cpp
// Runs 0x140436240 with the same arguments, then refills the unit's stamina (stat 10) to its maximum. Written from
// the disassembly.

struct D2UnitStrc;
struct D2StatListStrc;

void sub_0000000140436240(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x0000000140436240
int STATLIST_GetMaxStaminaFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4F20
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10

// 0x0000000140594FD0
void sub_0000000140594FD0(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList)
{
    sub_0000000140436240(nDataSet, pUnit, nState, pStatList);
    const int nMaxStamina = STATLIST_GetMaxStaminaFromUnit(pUnit);
    STATLIST_SetUnitStat(pUnit, 10, nMaxStamina, 0);
}
