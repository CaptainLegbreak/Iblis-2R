#include "D2Assert.h"
struct Record_140214DE0 { char unknown[0x80]; int nValue; char tail[0x1C0-0x84]; };
struct D2UnitStrc { int dwUnitType; int dwClassId; char unknown[0x1BD-8]; unsigned char tableIndex; };
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex); // 0x0000000140214DE0
// 0x00000001402275A0
int sub_00000001402275A0(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 4);
    auto* pRecord = sub_0000000140214DE0(pUnit->tableIndex, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    return pRecord->nValue;
}
