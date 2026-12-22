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

struct RingSlot_140C86D70 : Slot
{
    unsigned char aUnk08[0x40 - 8];
    unsigned int nState;                    // 0x40
    unsigned int nUnknown;
};

struct sub_0000000140C86E30_Array
{
    RingSlot_140C86D70* pData;
    unsigned long long nCount;
};

void sub_000000014006A1A0(sub_0000000140C86E30_Array* pArray, unsigned long long nCount);   // 0x000000014006A1A0

struct Ring_140C86D70
{
    void* pUnknown;
    sub_0000000140C86E30_Array tSlots;
    unsigned char aUnk18[0x2F0 - 0x18];
    unsigned long long nCurrent;
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
};

// Return the current slot to the pool, reset it, and advance unless the ring is empty.
// 0x0000000140C86D70
void sub_0000000140C86D70(Ring_140C86D70* pRing)
{
    AcquireSRWLockExclusive(&pRing->tLock);
    if (!pRing->tSlots.nCount)
        sub_000000014006A1A0(&pRing->tSlots, 10);

    RingSlot_140C86D70* pSlot = &pRing->tSlots.pData[pRing->nCurrent];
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
