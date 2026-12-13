#include "D2Assert.h"

struct Inner_0000000140470F50
{
    char unk0x00[0x24];
    int nLow;                               // 0x24
    int nHigh;                              // 0x28
};

struct Data_0000000140470F50
{
    char unk0x00[0x18];
    Inner_0000000140470F50* pInner;         // 0x18
};

struct Unit_0000000140470F50
{
    char unk0x00[0x100];
    Data_0000000140470F50* pData;           // 0x100
};

// 0x0000000140470F50
int sub_0000000140470F50(void* pGame, Unit_0000000140470F50* pUnit)
{
    D2_ASSERT(pUnit);
    Data_0000000140470F50* pData = pUnit->pData;
    if (pData)
    {
        Inner_0000000140470F50* pInner = pData->pInner;
        if (pInner)
        {
            pInner->nLow = 0;
            pInner->nHigh = 0;
            return 1;
        }
    }
    return 0;
}
