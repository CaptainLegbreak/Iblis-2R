#include "D2Assert.h"

struct sub_14017E500_Data
{
    unsigned char pad0[0x14];
    int nValue;
};

struct sub_14017E500_Inner
{
    unsigned char pad0[0x18];
    sub_14017E500_Data* pData;
};

struct sub_14017E500_Unit
{
    unsigned char pad0[0x100];
    sub_14017E500_Inner* pInner;
};

// 0x000000014017E500
int sub_000000014017E500(sub_14017E500_Unit* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pInner && pUnit->pInner->pData)
    {
        pUnit->pInner->pData->nValue = 0;
        return 1;
    }
    return 0;
}
