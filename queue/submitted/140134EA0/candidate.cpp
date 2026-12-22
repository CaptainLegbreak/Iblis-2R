#include "D2Assert.h"

struct D2DynamicPathStrc
{
    char pad00[0x50];
    int nSkillId;                                      // +0x50
    char pad54[0xBD - 0x54];
    unsigned char nLevel;                              // +0xBD
};

struct D2UnitStrc
{
    int dwUnitType;                                    // +0x00
    int dwClassId;                                     // +0x04
    unsigned int id;                                      // +0x08
    char pad0C[0x38 - 0x0C];
    D2DynamicPathStrc* pDynamicPath;                   // +0x38
};

union EventArg_140134EA0
{
    int nValue;
    void* pValue;
};

struct UnitEvent_140134EA0
{
    EventArg_140134EA0 aArgs[7];
};

void sub_00000001400D1BF0(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400D1BF0

// Raises unit event 0 with a target unit (none: type 6, id -1) and the unit's path values.
// 0x0000000140134EA0
void sub_0000000140134EA0(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    UnitEvent_140134EA0 tEvent;
    tEvent.aArgs[0].nValue = pTarget == nullptr ? 6 : pTarget->dwUnitType;
    tEvent.aArgs[1].nValue = pTarget == nullptr ? -1 : pTarget->id;
    tEvent.aArgs[2].pValue = nullptr;
    tEvent.aArgs[3].nValue = pPath->nSkillId;
    tEvent.aArgs[4].nValue = 6;
    tEvent.aArgs[5].nValue = pPath->nLevel;
    sub_00000001400D1BF0(0, pUnit, &tEvent, 0);
}
