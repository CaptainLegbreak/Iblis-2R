#include "D2Assert.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Info_1403E47F0
{
    unsigned char aUnknown000[0x208];
    unsigned char nLevel;           // 0x208
};

struct Holder_1403E47F0
{
    unsigned char aUnknown00[0x18];
    Info_1403E47F0** ppInfo;        // 0x18
};

struct Object_1403E47F0
{
    unsigned char aUnknown000[0x40];
    void* pOverride;                // 0x40
    unsigned char aUnknown048[0x04];
    int nPacked;                    // 0x4C
    int nCurrent;                   // 0x50
    unsigned char aUnknown054[0xAC];
    Holder_1403E47F0* pHolder;      // 0x100
};

// Sets the high part of the packed value (keeping its low byte) unless overridden or the info level is 0 or 1.
// 0x00000001403E47F0
void sub_00000001403E47F0(Object_1403E47F0* pObject, unsigned int nHigh)
{
    D2_ASSERT(pObject);
    Info_1403E47F0* pInfo = pObject->pHolder && pObject->pHolder->ppInfo ? *pObject->pHolder->ppInfo : nullptr;
    if (!pObject->pOverride && (!pInfo || pInfo->nLevel > 1))
    {
        int nValue = (unsigned char)pObject->nPacked;
        // non-original: compiler barrier, keeps the sum in the register of the low byte
        _ReadWriteBarrier();
        nValue += nHigh << 8;
        pObject->nPacked = nValue;
        pObject->nCurrent = nValue;
    }
}
