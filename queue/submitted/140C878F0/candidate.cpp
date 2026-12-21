struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Manager;
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Slot
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
};

void sub_0000000140C792A0(void* pPool, Slot* pSlot);   // 0x0000000140C792A0

struct RingSlot_140C878F0 : Slot
{
    unsigned char aUnk08[0xA8 - 8];
    unsigned int nState;                    // 0xA8
    unsigned int nUnknown;
};

struct SlotArray_140C878F0
{
    RingSlot_140C878F0* pSlots;
    unsigned long long nCount;
};

void sub_0000000140C92BD0(SlotArray_140C878F0* pArray, unsigned long long nCount);   // 0x0000000140C92BD0

struct Ring_140C878F0
{
    void* pUnknown;
    SlotArray_140C878F0 tSlots;
    unsigned char aUnk18[0xD0 - 0x18];
    unsigned long long nCurrent;
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
};

// Return the current slot to the pool, reset it, and advance unless the ring is empty.
// 0x0000000140C878F0
void sub_0000000140C878F0(Ring_140C878F0* pRing)
{
    AcquireSRWLockExclusive(&pRing->tLock);
    if (!pRing->tSlots.nCount)
        sub_0000000140C92BD0(&pRing->tSlots, 1);

    RingSlot_140C878F0* pSlot = &pRing->tSlots.pSlots[pRing->nCurrent];
    sub_0000000140C792A0(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x5087A8, pSlot);
    pSlot->nState = 0;
    pSlot->Reset();

    if (pRing->nCurrent != pRing->nNext)
    {
        unsigned long long nIndex = 0;
        if (pRing->tSlots.nCount != 1)
            nIndex = (pRing->nCurrent + 1) % pRing->tSlots.nCount;
        pRing->nCurrent = nIndex;
    }
    ReleaseSRWLockExclusive(&pRing->tLock);
}
