// Resets the shared pointer whose count is at +0x30: clears it, then drops one use and, on the last, one weak reference.

#include <intrin.h>

struct RefCount_140942AB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();
    virtual void Destroy();
    long volatile nUses;                        // 0x08
    long volatile nWeaks;                       // 0x0C
};
struct Owner_140942AB0
{
    char aUnk00[0x28];
    void* p28;                                  // 0x28
    RefCount_140942AB0* pRefCount;              // 0x30
    void* p38;                                  // 0x38
};

// 0x0000000140942AB0
void sub_0000000140942AB0(Owner_140942AB0* pOwner)
{
    RefCount_140942AB0* pRefCount = pOwner->pRefCount;
    pOwner->p38 = nullptr;
    pOwner->p28 = nullptr;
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
