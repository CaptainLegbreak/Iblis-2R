#include "D2Assert.h"

struct Data_1401FD290
{
    unsigned char pad0[0x24];
    int nX;         // 0x24
    int nY;         // 0x28
    int nZ;         // 0x2C
};

struct Inner_1401FD290
{
    unsigned char pad0[0x18];
    Data_1401FD290* pData;   // 0x18
};

struct Unit_1401FD290
{
    unsigned char pad0[0x100];
    Inner_1401FD290* pInner;   // 0x100
};

int sub_00000001401FCE50(Unit_1401FD290* pUnit, int nArg, int nArg2, int nX, int nY, int nZ);   // 0x00000001401FCE50

// Asserts the unit, then forwards its three data values to the worker.
// 0x00000001401FD290
int sub_00000001401FD290(Unit_1401FD290* pUnit, int nArg, int nArg2)
{
    D2_ASSERT(pUnit);
    if (pUnit->pInner && pUnit->pInner->pData)
    {
        Data_1401FD290* pData = pUnit->pInner->pData;
        int nY = pData->nY;
        int nZ = pData->nZ;
        return sub_00000001401FCE50(pUnit, nArg, nArg2, pData->nX, nY, nZ);
    }
    return 0;
}
