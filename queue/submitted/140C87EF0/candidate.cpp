struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_140C87EF0
{
    unsigned char aUnknown00[0x68];
    int nState;                              // +0x68
    unsigned char aUnknownEnd[0x70 - 0x68 - 4];
};

struct SlotArray_140C87EF0
{
    Slot_140C87EF0* pSlots;                         // +0x00
    unsigned long long nCount;               // +0x08
};

struct Owner_140C87EF0
{
    unsigned char aUnknown00[0x08];
    SlotArray_140C87EF0 tSlots;                     // +0x08
    unsigned char aUnknown18[0x100 - 0x18];
    unsigned long long nCurrent;             // +0x100
    unsigned char aUnknownIdx[0x110 - 0x100 - 8];
    _RTL_SRWLOCK tLock;                      // +0x110
};

void sub_0000000140C92DC0(SlotArray_140C87EF0* pSlots, unsigned long long nCount);   // 0x0000000140C92DC0

// Reports whether the current slot has reached state 2, creating the slots on first use.
// 0x0000000140C87EF0
bool sub_0000000140C87EF0(Owner_140C87EF0* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tSlots.nCount == 0)
        sub_0000000140C92DC0(&pOwner->tSlots, 2);
    bool bReady = pOwner->tSlots.pSlots[pOwner->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pOwner->tLock);
    return bReady;
}
