#include "D2Assert.h"

struct Data_14027D9A0
{
    char aUnk0[0x8];
    unsigned char nValue;   // 0x08
};
struct D2UnitStrc_14027D9A0
{
    int dwUnitType;              // 0x00
    char aUnk04[0xC];
    Data_14027D9A0* pData;       // 0x10
};

struct Unit;

// 0x000000014027D9A0
unsigned char sub_000000014027D9A0(Unit* pArg1)
{
    D2UnitStrc_14027D9A0* pUnit = (D2UnitStrc_14027D9A0*)pArg1;
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 2);
    return pUnit->pData->nValue;
}
