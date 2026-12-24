// Resets the shared pointer held at +0x25F90: clears it, then drops one use and, on the last, one weak reference.

#include <intrin.h>

struct RefCount_140804120
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();
    virtual void Destroy();
    long volatile nUses;                        // 0x08
    long volatile nWeaks;                       // 0x0C
};
struct Owner_140804120
{
    char aUnk00[0x25F80];
    void* pObject;                              // 0x25F90
    RefCount_140804120* pRefCount;              // 0x25F98
};

// 0x0000000140804120
void sub_0000000140804120(Owner_140804120* pOwner)
{
    RefCount_140804120* pRefCount = pOwner->pRefCount;
    pOwner->pObject = nullptr;
    pOwner->pRefCount = nullptr;
    if (pRefCount)
    {
        if (_InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            pRefCount->Dispose();
            long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRefCount->Destroy();
        }
    }
}
