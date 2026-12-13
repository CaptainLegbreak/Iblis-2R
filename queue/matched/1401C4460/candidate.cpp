#include "D2Assert.h"

struct sub_1401C4460_Data
{
    unsigned char pad0[0x14];
    int nValue;
};

struct sub_1401C4460_Inner
{
    unsigned char pad0[0x18];
    sub_1401C4460_Data* pData;
};

struct sub_1401C4460_Unit
{
    unsigned char pad0[0x100];
    sub_1401C4460_Inner* pInner;
};

// 0x00000001401C4460
int sub_00000001401C4460(sub_1401C4460_Unit* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pInner && pUnit->pInner->pData)
    {
        pUnit->pInner->pData->nValue = 0;
        return 1;
    }
    return 0;
}
