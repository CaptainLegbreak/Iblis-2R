#include "D2Assert.h"
struct Record_14025BCE0 { char unknown[0x80]; int nValue; char tail[0x1C0-0x84]; };
struct D2UnitStrc { int dwUnitType; int dwClassId; char unknown[0x1BD-8]; unsigned char tableIndex; };
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex); // 0x000000014025BCE0
// 0x000000014026E470
int sub_000000014026E470(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 4);
    auto* pRecord = sub_000000014025BCE0(pUnit->tableIndex, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    return pRecord->nValue;
}
