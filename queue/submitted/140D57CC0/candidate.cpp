// Releases the shared reference whose control block is at +0x28, then the weak reference whose control block is at +0x18.

#include <intrin.h>

struct RefCountBase_140D57CC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;   // 0x08
    long volatile nWeaks;   // 0x0C
};
struct Object_140D57CC0
{
    char unk[0x10];
    void* pWeakPtr;                      // 0x10
    RefCountBase_140D57CC0* pWeakRep;    // 0x18
    void* pSharedPtr;                    // 0x20
    RefCountBase_140D57CC0* pSharedRep;  // 0x28
};

// 0x0000000140D57CC0
void sub_0000000140D57CC0(Object_140D57CC0* pThis)
{
    RefCountBase_140D57CC0* pRep = pThis->pSharedRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
    pRep = pThis->pWeakRep;
    if (pRep)
    {
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}
