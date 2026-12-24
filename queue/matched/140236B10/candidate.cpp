#include "D2Assert.h"

struct Data_140236B10
{
    char aUnk0[0x8];
    unsigned char nValue;   // 0x08
};
struct D2UnitStrc_140236B10
{
    int dwUnitType;              // 0x00
    char aUnk04[0xC];
    Data_140236B10* pData;       // 0x10
};

struct Unit;

// 0x0000000140236B10
unsigned char sub_0000000140236B10(Unit* pArg1)
{
    D2UnitStrc_140236B10* pUnit = (D2UnitStrc_140236B10*)pArg1;
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 2);
    return pUnit->pData->nValue;
}
