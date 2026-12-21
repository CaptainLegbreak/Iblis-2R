#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_1400699A0
{
    unsigned char aUnknown00[0x88];
    int nState;                              // +0x88
    unsigned char aUnknownEnd[0x90 - 0x88 - 4];
};

struct EntryArray_0000000140C8CAD0
{
    Slot_1400699A0* pData;                         // +0x00
    unsigned long long nCount;               // +0x08
};

void sub_000000014006ADF0(EntryArray_0000000140C8CAD0* pArray, unsigned long long nCount);   // 0x000000014006ADF0

struct Owner_1400699A0
{
    void* pUnknown;
    EntryArray_0000000140C8CAD0 tSlots;
    unsigned char aUnk18[0xB8 - 0x18];
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
    bool bActive;

    void EnsureSlots()
    {
        if (!tSlots.nCount)
            sub_000000014006ADF0(&tSlots, 1);
    }
};

// Lazily initialize and activate the next slot under the exclusive lock.
// 0x00000001400699A0
Slot_1400699A0* sub_00000001400699A0(Owner_1400699A0* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->EnsureSlots();
    Slot_1400699A0* pSlot;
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
