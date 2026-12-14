struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_140C89530
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Reset();       // 0x18
    void* _unk08[7];            // 0x08
    int nState;                 // 0x40
};

struct SlotArray_140C89530
{
    Slot_140C89530* pData;
    unsigned long long nSize;

    Slot_140C89530* begin() { return pData; }
    Slot_140C89530* end() { return pData + nSize; }
};

struct Pool_140C89530
{
    void* _unk000;                  // 0x000
    SlotArray_140C89530 tSlots;     // 0x008
    char _unk018[0x248];            // 0x018
    void* pPending;                 // 0x260
    void* pActive;                  // 0x268
    _RTL_SRWLOCK tLock;             // 0x270
    bool bBusy;                     // 0x278
};

// 0x0000000140C89530
void sub_0000000140C89530(Pool_140C89530* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    pThis->pPending = 0;
    pThis->pActive = 0;
    pThis->bBusy = false;
    for (Slot_140C89530& tSlot : pThis->tSlots)
    {
        tSlot.nState = 0;
        tSlot.Reset();
    }
    ReleaseSRWLockExclusive(&pThis->tLock);
}
