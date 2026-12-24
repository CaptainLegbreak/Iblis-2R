#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_140064390
{
    unsigned char aUnknown00[0x28];
    int nState;                              // +0x28
    unsigned char aUnknownEnd[0x30 - 0x28 - 4];
};

struct MessageVector_1400655A0
{
    void Resize(unsigned long long nNewSize);   // 0x00000001400655A0
    Slot_140064390* pEntries;                         // +0x00
    unsigned long long nCount;               // +0x08
};


struct Owner_140064390
{
    void* pUnknown;
    MessageVector_1400655A0 tSlots;
    unsigned char aUnk18[0x1A8 - 0x18];
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
    bool bActive;

    void EnsureSlots()
    {
        if (!tSlots.nCount)
            (&tSlots)->Resize(8);
    }
};

// Lazily initialize and activate the next slot under the exclusive lock.
// 0x0000000140064390
Slot_140064390* sub_0000000140064390(Owner_140064390* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->EnsureSlots();
    Slot_140064390* pSlot;
    if (pOwner->bActive)
        pSlot = &pOwner->tSlots.pEntries[pOwner->nNext];
    else
    {
        pOwner->EnsureSlots();
        pSlot = &pOwner->tSlots.pEntries[pOwner->nNext];
        _ReadWriteBarrier(); // Finish selecting the slot before publishing the active flag.
        pOwner->bActive = true;
        pSlot->nState = 1;
    }
    ReleaseSRWLockExclusive(&pOwner->tLock);
    return pSlot;
}
