// Ported from D2R 93847 0x0000000140594FD0 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// Source/D2Game/Objects/ObjMode.cpp
// Runs 0x140436240 with the same arguments, then refills the unit's stamina (stat 10) to its maximum. Written from
// the disassembly.

struct D2UnitStrc;
struct D2StatListStrc;

void sub_00000001403AEE60(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x00000001403AEE60
int STATLIST_GetMaxStaminaFromUnit(D2UnitStrc* pUnit);   // 0x00000001402562D0
// iblis: differs D2UnitStrc is D2MOO's name for the unit; the verified definition uses a placeholder struct
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
// iblis: differs D2MOO's STATLIST_SetUnitStat takes a 16-bit layer (verified in 93847 with identical code); other units declare int

// 0x00000001403EA9D0
void sub_00000001403EA9D0(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList)
{
    sub_00000001403AEE60(nDataSet, pUnit, nState, pStatList);
    const int nMaxStamina = STATLIST_GetMaxStaminaFromUnit(pUnit);
    STATLIST_SetUnitStat(pUnit, 10, nMaxStamina, 0);
}
