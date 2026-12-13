#include "D2Assert.h"

struct sub_1401F6FC0_Data
{
    unsigned char pad0[0x24];
    int nValue;
};

struct sub_1401F6FC0_Inner
{
    unsigned char pad0[0x18];
    sub_1401F6FC0_Data* pData;
};

struct sub_1401F6FC0_Unit
{
    unsigned char pad0[0x100];
    sub_1401F6FC0_Inner* pInner;
};

// 0x00000001401F6FC0
int sub_00000001401F6FC0(sub_1401F6FC0_Unit* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pInner && pUnit->pInner->pData)
    {
        pUnit->pInner->pData->nValue = 0;
        return 1;
    }
    return 0;
}
