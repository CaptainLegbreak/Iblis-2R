#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_1400698E0
{
    unsigned char aUnknown00[0x28];
    int nState;                              // +0x28
    unsigned char aUnknownEnd[0x30 - 0x28 - 4];
};

struct Array_0000000140C8C600
{
    Slot_1400698E0* pEntries;                         // +0x00
    unsigned long long nCount;               // +0x08
};

void Array_0000000140C8C600_Grow(Array_0000000140C8C600* pArray, unsigned long long nCount);   // 0x000000014006ABD0

struct Owner_1400698E0
{
    void* pUnknown;
    Array_0000000140C8C600 tSlots;
    unsigned char aUnk18[0x1A8 - 0x18];
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
    bool bActive;

    void EnsureSlots()
    {
        if (!tSlots.nCount)
            Array_0000000140C8C600_Grow(&tSlots, 8);
    }
};

// Lazily initialize and activate the next slot under the exclusive lock.
// 0x00000001400698E0
Slot_1400698E0* sub_00000001400698E0(Owner_1400698E0* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->EnsureSlots();
    Slot_1400698E0* pSlot;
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
