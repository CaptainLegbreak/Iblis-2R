#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_140069A60
{
    unsigned char aUnknown00[0x80];
    int nState;                              // +0x80
    unsigned char aUnknownEnd[0x88 - 0x80 - 4];
};

struct SlotArray_140069A60
{
    Slot_140069A60* pSlots;                         // +0x00
    unsigned long long nCount;               // +0x08
};

void sub_000000014006B040(SlotArray_140069A60* pSlots, unsigned long long nCount);   // 0x000000014006B040

struct Owner_140069A60
{
    void* pUnknown;
    SlotArray_140069A60 tSlots;
    unsigned char aUnk18[0xB0 - 0x18];
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
    bool bActive;

    void EnsureSlots()
    {
        if (!tSlots.nCount)
            sub_000000014006B040(&tSlots, 1);
    }
};

// Lazily initialize and activate the next slot under the exclusive lock.
// 0x0000000140069A60
Slot_140069A60* sub_0000000140069A60(Owner_140069A60* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->EnsureSlots();
    Slot_140069A60* pSlot;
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
