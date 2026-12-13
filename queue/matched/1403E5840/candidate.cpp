// An object unit whose object type has flag bit 0 set at +0x127: runs 0x1402AA2B0 on it, sets unit flag bit 0,
// calls 0x14027F320 with 0, then clears the object data's +0x18 to -1.
#include "D2Assert.h"

struct ObjectTxt_1403E5840
{
    char pad000[0x127];
    unsigned char nFlags127;   // +0x127
};

struct ObjectData_1403E5840
{
    ObjectTxt_1403E5840* pObjectTxt;   // +0x00
    char pad008[0x10];
    int n18;                           // +0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    char pad004[0xC];
    ObjectData_1403E5840* pObjectData;      // +0x10
    char pad018[0x10C];
    unsigned int dwFlagEx;                  // +0x124
};

void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_000000014027F320(D2UnitStrc*, int); // 0x14027F320
// iblis: differs the same unit struct, named D2UnitStrc in this unit and Unit in the others

// 0x00000001403E5840
void sub_00000001403E5840(void* pGame, D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 2 || !(pUnit->pObjectData->pObjectTxt->nFlags127 & 1))
        return;

    sub_00000001402AA2B0(pUnit);
    pUnit->dwFlagEx |= 1;
    sub_000000014027F320(pUnit, 0);
    D2_ASSERT(pUnit->dwUnitType == 2);
    pUnit->pObjectData->n18 = -1;
}
