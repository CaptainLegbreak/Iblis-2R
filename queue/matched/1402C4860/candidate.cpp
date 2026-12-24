#include "D2Assert.h"

struct Data_1402C4860
{
    char pad0[0x104];
    unsigned char nValue;   // 0x104
};

struct Unit_1402C4860
{
    char pad0[0xD8];
    Data_1402C4860* pData;  // 0xD8
};

// 0x00000001402C4860
int sub_00000001402C4860(void* pContext, Unit_1402C4860* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pData)
        return pUnit->pData->nValue;
    return -1;
}
