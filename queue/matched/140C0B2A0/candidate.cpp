#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_140C0B230
{
    unsigned char aUnknown00[0xA8];
    int nState;                              // +0xA8
    unsigned char aUnknownEnd[0xB0 - 0xA8 - 4];
};

struct SlotArray_140C0B230
{
    Slot_140C0B230* pSlots;                         // +0x00
    unsigned long long nCount;               // +0x08
};

void sub_0000000140C17050(SlotArray_140C0B230* pSlots, unsigned long long nCount);   // 0x0000000140C17050

struct Owner_140C0B2A0
{
    void* pUnknown;
    SlotArray_140C0B230 tSlots;
    unsigned char aUnk18[0x708 - 0x18];
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
    bool bActive;

    void EnsureSlots()
    {
        if (!tSlots.nCount)
            sub_0000000140C17050(&tSlots, 10);
    }
};

// Lazily initialize and activate the next slot under the exclusive lock.
// 0x0000000140C0B2A0
Slot_140C0B230* sub_0000000140C0B2A0(Owner_140C0B2A0* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->EnsureSlots();
    Slot_140C0B230* pSlot;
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
