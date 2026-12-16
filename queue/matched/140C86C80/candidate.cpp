struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_140C86C80
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Reset();       // 0x18
    void* _unk08[7];            // 0x08
    int nState;                 // 0x40
};

struct SlotArray_140C86C80
{
    Slot_140C86C80* pData;
    unsigned long long nSize;

    Slot_140C86C80* begin() { return pData; }
    Slot_140C86C80* end() { return pData + nSize; }
};

struct Pool_140C86C80
{
    void* _unk000;                  // 0x000
    SlotArray_140C86C80 tSlots;     // 0x008
    char _unk018[0x2d8];            // 0x018
    void* pPending;                 // 0x2f0
    void* pActive;                  // 0x2f8
    _RTL_SRWLOCK tLock;             // 0x300
    bool bBusy;                     // 0x308
};

// 0x0000000140C86C80
void sub_0000000140C86C80(Pool_140C86C80* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    pThis->pPending = 0;
    pThis->pActive = 0;
    pThis->bBusy = false;
    for (Slot_140C86C80& tSlot : pThis->tSlots)
    {
        tSlot.nState = 0;
        tSlot.Reset();
    }
    ReleaseSRWLockExclusive(&pThis->tLock);
}
