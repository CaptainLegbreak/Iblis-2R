#include "D2Assert.h"

struct Data_14030D720
{
    char pad0[0x104];
    unsigned char nValue;   // 0x104
};

struct Unit_14030D720
{
    char pad0[0xD8];
    Data_14030D720* pData;  // 0xD8
};

// 0x000000014030D720
int sub_000000014030D720(void* pContext, Unit_14030D720* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pData)
        return pUnit->pData->nValue;
    return -1;
}
