// 0x00000001402F7920  Source/D2Common/Stats/Stats.cpp
// Reads the unit's data-table set and forwards to 0x1402F6E50 (hooked by D2RCore).

struct D2UnitStrc;

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int sub_00000001402F6E50(unsigned char nDataFlag, void* pArg); // 0x00000001402F6E50

// 0x00000001402F7920
int sub_00000001402F7920_Forward(D2UnitStrc* pUnit, void* pArg)
{
    return sub_00000001402F6E50(UNITS_GetDataSet(pUnit), pArg);
}
