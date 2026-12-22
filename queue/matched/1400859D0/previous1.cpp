#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_1400859D0
{
    unsigned char aUnknown00[0x58];
    int nState;                              // +0x58
    unsigned char aUnknownEnd[0x60 - 0x58 - 4];
};

struct Pool140C8ACD0
{
    Slot_1400859D0* pData;                         // +0x00
    long long nCapacity;               // +0x08
};

void sub_00000001400866D0(Pool140C8ACD0* pPool, long long nCount);   // 0x00000001400866D0

struct Owner_1400859D0
{
    void* pUnknown;
    Pool140C8ACD0 tSlots;
    unsigned char aUnk18[0x88 - 0x18];
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
    bool bActive;

    void EnsureSlots()
    {
        if (!tSlots.nCapacity)
            sub_00000001400866D0(&tSlots, 1);
    }
};

// Lazily initialize and activate the next slot under the exclusive lock.
// 0x00000001400859D0
Slot_1400859D0* sub_00000001400859D0(Owner_1400859D0* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->EnsureSlots();
    Slot_1400859D0* pSlot;
    if (pOwner->bActive)
        pSlot = &pOwner->tSlots.pData[pOwner->nNext];
    else
    {
        pOwner->EnsureSlots();
        pSlot = &pOwner->tSlots.pData[pOwner->nNext];
        _ReadWriteBarrier(); // Finish selecting the slot before publishing the active flag.
        pOwner->bActive = true;
        pSlot->nState = 1;
    }
    ReleaseSRWLockExclusive(&pOwner->tLock);
    return pSlot;
}
