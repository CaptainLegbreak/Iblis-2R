struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_140C86B60
{
    unsigned char aUnknown00[0xA8];
    int nState;                              // +0xA8
    unsigned char aUnknownEnd[0xB0 - 0xA8 - 4];
};

struct SlotArray_140C86B60
{
    Slot_140C86B60* pSlots;                         // +0x00
    unsigned long long nCount;               // +0x08
};

struct Owner_140C86B60
{
    unsigned char aUnknown00[0x08];
    SlotArray_140C86B60 tSlots;                     // +0x08
    unsigned char aUnknown18[0x700 - 0x18];
    unsigned long long nCurrent;             // +0x700
    unsigned char aUnknownIdx[0x710 - 0x700 - 8];
    _RTL_SRWLOCK tLock;                      // +0x710
};

void sub_0000000140C92980(SlotArray_140C86B60* pSlots, unsigned long long nCount);   // 0x0000000140C92980

// Reports whether the current slot has reached state 2, creating the slots on first use.
// 0x0000000140C86B60
bool sub_0000000140C86B60(Owner_140C86B60* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tSlots.nCount == 0)
        sub_0000000140C92980(&pOwner->tSlots, 10);
    bool bReady = pOwner->tSlots.pSlots[pOwner->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pOwner->tLock);
    return bReady;
}
