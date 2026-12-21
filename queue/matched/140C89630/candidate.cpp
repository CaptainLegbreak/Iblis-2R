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

struct RingSlot_140C89630 : Slot
{
    unsigned char aUnk08[0x40 - 8];
    unsigned int nState;                    // 0x40
    unsigned int nUnknown;
};

struct Table_140C896F0
{
    RingSlot_140C89630* pEntries;
    unsigned long long pEnd;
};

void sub_0000000140183450(Table_140C896F0* pArray, int pEnd);   // 0x0000000140183450

struct Ring_140C89630
{
    void* pUnknown;
    Table_140C896F0 tSlots;
    unsigned char aUnk18[0x260 - 0x18];
    unsigned long long nCurrent;
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
};

// Return the current slot to the pool, reset it, and advance unless the ring is empty.
// 0x0000000140C89630
void sub_0000000140C89630(Ring_140C89630* pRing)
{
    AcquireSRWLockExclusive(&pRing->tLock);
    if (!pRing->tSlots.pEnd)
        sub_0000000140183450(&pRing->tSlots, 8);

    RingSlot_140C89630* pSlot = &pRing->tSlots.pEntries[pRing->nCurrent];
    sub_0000000140C792A0(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x5087A8, pSlot);
    pSlot->nState = 0;
    pSlot->Reset();

    if (pRing->nCurrent != pRing->nNext)
    {
        unsigned long long nIndex = 0;
        if (pRing->tSlots.pEnd != 1)
            nIndex = (pRing->nCurrent + 1) % pRing->tSlots.pEnd;
        pRing->nCurrent = nIndex;
    }
    ReleaseSRWLockExclusive(&pRing->tLock);
}
