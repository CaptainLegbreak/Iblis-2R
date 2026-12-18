// Player.cpp: runs unit action 0x42 on the unit with the id 0x1403B3010 gives for (pArg, fValue, nFlag). Written
// from the disassembly.

struct D2UnitStrc;

unsigned short sub_00000001403B3010(void* pArg, float fValue, unsigned char nFlag);   // 0x00000001403B3010
void UNITMODE_DoUnitAction(int nAction, D2UnitStrc* pUnit, int nType, int nUnitId);   // 0x00000001400FABE0

// 0x00000001400FEFE0
void sub_00000001400FEFE0(D2UnitStrc* pUnit, void* pArg, float fValue, unsigned char nFlag)
{
    UNITMODE_DoUnitAction(0x42, pUnit, sub_00000001403B3010(pArg, fValue, nFlag), 0);
}
