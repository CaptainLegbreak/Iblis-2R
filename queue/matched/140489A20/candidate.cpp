// Scalar deleting destructor. Release the shared reference at +0x10 before freeing the object.
#include "D2R/Allocator.h"
#include <intrin.h>

struct RefCount_140755AD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Object_140489A20
{
    char aUnk00[0x10];
    RefCount_140755AD0* pRep;   // 0x10
};

// 0x0000000140489A20
Object_140489A20* sub_0000000140489A20(Object_140489A20* pObject, unsigned int nFlags)
{
    RefCount_140755AD0* pRep = pObject->pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
