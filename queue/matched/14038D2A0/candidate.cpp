// An object unit whose object type has flag bit 0 set at +0x127: runs 0x140262540 on it, sets unit flag bit 0,
// calls 0x140238380 with 0, then clears the object data's +0x18 to -1.
#include "D2Assert.h"

struct ObjectTxt_14038D2A0
{
    char pad000[0x127];
    unsigned char nFlags127;   // +0x127
};

struct ObjectData_14038D2A0
{
    ObjectTxt_14038D2A0* pObjectTxt;   // +0x00
    char pad008[0x10];
    int n18;                           // +0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    char pad004[0xC];
    ObjectData_14038D2A0* pObjectData;      // +0x10
    char pad018[0x10C];
    unsigned int dwFlagEx;                  // +0x124
};

void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void sub_0000000140238380(D2UnitStrc*, int); // 0x140238380
// iblis: differs the same unit struct, named D2UnitStrc in this unit and Unit in the others

// 0x000000014038D2A0
void sub_000000014038D2A0(void* pGame, D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 2 || !(pUnit->pObjectData->pObjectTxt->nFlags127 & 1))
        return;

    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 1;
    sub_0000000140238380(pUnit, 0);
    D2_ASSERT(pUnit->dwUnitType == 2);
    pUnit->pObjectData->n18 = -1;
}
