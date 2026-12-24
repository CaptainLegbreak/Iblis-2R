#include "D2Assert.h"

struct Inner_00000001404257C0
{
    char unk0x00[0x24];
    int nLow;                               // 0x24
    int nHigh;                              // 0x28
};

struct Data_00000001404257C0
{
    char unk0x00[0x18];
    Inner_00000001404257C0* pInner;         // 0x18
};

struct Unit_00000001404257C0
{
    char unk0x00[0x100];
    Data_00000001404257C0* pData;           // 0x100
};

// 0x00000001404257C0
int sub_00000001404257C0(void* pGame, Unit_00000001404257C0* pUnit)
{
    D2_ASSERT(pUnit);
    Data_00000001404257C0* pData = pUnit->pData;
    if (pData)
    {
        Inner_00000001404257C0* pInner = pData->pInner;
        if (pInner)
        {
            pInner->nLow = 0;
            pInner->nHigh = 0;
            return 1;
        }
    }
    return 0;
}
