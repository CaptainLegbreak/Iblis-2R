struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Manager;
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Slot
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
};

void sub_0000000140C792A0(void* pPool, Slot* pSlot);   // 0x0000000140C792A0

struct RingSlot_140C8CD70 : Slot
{
    unsigned char aUnk08[0x80 - 8];
    unsigned int nState;                    // 0x80
    unsigned int nUnknown;
};

struct MessageVector_14006B040
{
    void Resize(unsigned long long nNewSize);   // 0x000000014006B040
    RingSlot_140C8CD70* pSlots;
    unsigned long long nCount;
};


struct Ring_140C8CD70
{
    void* pUnknown;
    MessageVector_14006B040 tSlots;
    unsigned char aUnk18[0xA8 - 0x18];
    unsigned long long nCurrent;
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
};

// Return the current slot to the pool, reset it, and advance unless the ring is empty.
// 0x0000000140C8CD70
void sub_0000000140C8CD70(Ring_140C8CD70* pRing)
{
    AcquireSRWLockExclusive(&pRing->tLock);
    if (!pRing->tSlots.nCount)
        (&pRing->tSlots)->Resize(1);

    RingSlot_140C8CD70* pSlot = &pRing->tSlots.pSlots[pRing->nCurrent];
    sub_0000000140C792A0(reinterpret_cast<char*>(((Manager*)sub_0000000140C062C0())) + 0x5087A8, pSlot);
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
