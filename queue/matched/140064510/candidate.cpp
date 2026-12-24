#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_140064510
{
    unsigned char aUnknown00[0x80];
    int nState;                              // +0x80
    unsigned char aUnknownEnd[0x88 - 0x80 - 4];
};

struct MessageVector_140065A10
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140065A10
    Slot_140064510* pSlots;                         // +0x00
    unsigned long long nCount;               // +0x08
};


struct Owner_140064510
{
    void* pUnknown;
    MessageVector_140065A10 tSlots;
    unsigned char aUnk18[0xB0 - 0x18];
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
    bool bActive;

    void EnsureSlots()
    {
        if (!tSlots.nCount)
            (&tSlots)->Resize(1);
    }
};

// Lazily initialize and activate the next slot under the exclusive lock.
// 0x0000000140064510
Slot_140064510* sub_0000000140064510(Owner_140064510* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->EnsureSlots();
    Slot_140064510* pSlot;
    if (pOwner->bActive)
        pSlot = &pOwner->tSlots.pSlots[pOwner->nNext];
    else
    {
        pOwner->EnsureSlots();
        pSlot = &pOwner->tSlots.pSlots[pOwner->nNext];
        _ReadWriteBarrier(); // Finish selecting the slot before publishing the active flag.
        pOwner->bActive = true;
        pSlot->nState = 1;
    }
    ReleaseSRWLockExclusive(&pOwner->tLock);
    return pSlot;
}
