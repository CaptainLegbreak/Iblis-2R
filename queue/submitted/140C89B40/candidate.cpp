struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_140C89B40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
    char unk0x08[0x58];
    int nState;                                 // 0x60
    char unk0x64[4];
};

struct SlotArray_140C89B40
{
    Slot_140C89B40* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08

    Slot_140C89B40* begin() { return pData; }
    Slot_140C89B40* end() { return pData + nCount; }
};

struct Pool_140C89B40
{
    void* pUnknown;                             // 0x000
    SlotArray_140C89B40 slots;                  // 0x008
    char unk0x18[0x70];
    unsigned long long nUnknown88;              // 0x088
    unsigned long long nUnknown90;              // 0x090
    _RTL_SRWLOCK lock;                          // 0x098
    bool bUnknownA0;                            // 0x0A0
};

// Under the pool's lock: clears its counters and flag, then zeroes and resets every slot.
// 0x0000000140C89B40
void sub_0000000140C89B40(Pool_140C89B40* pPool)
{
    AcquireSRWLockExclusive(&pPool->lock);
    pPool->nUnknown88 = 0;
    pPool->nUnknown90 = 0;
    pPool->bUnknownA0 = false;
    for (Slot_140C89B40& slot : pPool->slots)
    {
        slot.nState = 0;
        slot.Reset();
    }
    ReleaseSRWLockExclusive(&pPool->lock);
}
