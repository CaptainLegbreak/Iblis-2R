#include "D2Assert.h"

struct sub_140447CA0_Data
{
    unsigned char pad0[0x24];
    int nValue;
};

struct sub_140447CA0_Inner
{
    unsigned char pad0[0x18];
    sub_140447CA0_Data* pData;
};

struct sub_140447CA0_Unit
{
    unsigned char pad0[0x100];
    sub_140447CA0_Inner* pInner;
};

// 0x0000000140447CA0
int sub_0000000140447CA0(void* pGame, sub_140447CA0_Unit* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pInner && pUnit->pInner->pData)
    {
        pUnit->pInner->pData->nValue = 0;
        return 1;
    }
    return 0;
}
