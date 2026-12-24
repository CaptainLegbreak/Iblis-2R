#include "D2Assert.h"

struct sub_1401B6590_Data
{
    unsigned char pad0[0x24];
    int nValue;
};

struct sub_1401B6590_Inner
{
    unsigned char pad0[0x18];
    sub_1401B6590_Data* pData;
};

struct sub_1401B6590_Unit
{
    unsigned char pad0[0x100];
    sub_1401B6590_Inner* pInner;
};

// 0x00000001401B6590
int sub_00000001401B6590(sub_1401B6590_Unit* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pInner && pUnit->pInner->pData)
    {
        pUnit->pInner->pData->nValue = 0;
        return 1;
    }
    return 0;
}
