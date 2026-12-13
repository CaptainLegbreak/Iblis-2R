struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_140C897C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
    char unk0x08[0x58];
    int nState;                                 // 0x60
    char unk0x64[4];
};

struct SlotArray_140C897C0
{
    Slot_140C897C0* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08

    Slot_140C897C0* begin() { return pData; }
    Slot_140C897C0* end() { return pData + nCount; }
};

struct Pool_140C897C0
{
    void* pUnknown;                             // 0x000
    SlotArray_140C897C0 slots;                  // 0x008
    char unk0x18[0x348];
    unsigned long long nUnknown360;             // 0x360
    unsigned long long nUnknown368;             // 0x368
    _RTL_SRWLOCK lock;                          // 0x370
    bool bUnknown378;                           // 0x378
};

// Under the pool's lock: clears its counters and flag, then zeroes and resets every slot.
// 0x0000000140C897C0
void sub_0000000140C897C0(Pool_140C897C0* pPool)
{
    AcquireSRWLockExclusive(&pPool->lock);
    pPool->nUnknown360 = 0;
    pPool->nUnknown368 = 0;
    pPool->bUnknown378 = false;
    for (Slot_140C897C0& slot : pPool->slots)
    {
        slot.nState = 0;
        slot.Reset();
    }
    ReleaseSRWLockExclusive(&pPool->lock);
}
