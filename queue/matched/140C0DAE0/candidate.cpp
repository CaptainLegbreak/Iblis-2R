struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct Slot
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
};

void sub_0000000140BFDD10(void* pPool, Slot* pSlot);   // 0x0000000140BFDD10

struct RingSlot_140C0DAE0 : Slot
{
    unsigned char aUnk08[0x38 - 8];
    unsigned int nState;                    // 0x38
    unsigned int nUnknown;
};

struct MessageVector_14014E8F0
{
    void sub_000000014014E8F0(unsigned long long nNewSize);   // 0x000000014014E8F0
    RingSlot_140C0DAE0* pEntries;
    unsigned long long pEnd;
};


struct Ring_140C0DAE0
{
    void* pUnknown;
    MessageVector_14014E8F0 tSlots;
    unsigned char aUnk18[0x120 - 0x18];
    unsigned long long nCurrent;
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
};

// Return the current slot to the pool, reset it, and advance unless the ring is empty.
// 0x0000000140C0DAE0
void sub_0000000140C0DAE0(Ring_140C0DAE0* pRing)
{
    AcquireSRWLockExclusive(&pRing->tLock);
    if (!pRing->tSlots.pEnd)
        (&pRing->tSlots)->sub_000000014014E8F0(4);

    RingSlot_140C0DAE0* pSlot = &pRing->tSlots.pEntries[pRing->nCurrent];
    sub_0000000140BFDD10(reinterpret_cast<char*>(((Manager*)sub_0000000140B8B7B0())) + 0x5087A8, pSlot);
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
