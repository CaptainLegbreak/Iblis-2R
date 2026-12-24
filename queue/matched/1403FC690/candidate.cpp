#include "D2Assert.h"

struct sub_1403FC690_Data
{
    unsigned char pad0[0x24];
    int nValue;
};

struct sub_1403FC690_Inner
{
    unsigned char pad0[0x18];
    sub_1403FC690_Data* pData;
};

struct sub_1403FC690_Unit
{
    unsigned char pad0[0x100];
    sub_1403FC690_Inner* pInner;
};

// 0x00000001403FC690
int sub_00000001403FC690(void* pGame, sub_1403FC690_Unit* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pInner && pUnit->pInner->pData)
    {
        pUnit->pInner->pData->nValue = 0;
        return 1;
    }
    return 0;
}
