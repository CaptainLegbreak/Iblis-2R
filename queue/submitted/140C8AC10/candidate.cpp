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

struct RingSlot_140C8AC10 : Slot
{
    unsigned char aUnk08[0x58 - 8];
    unsigned int nState;                    // 0x58
    unsigned int nUnknown;
};

struct Pool140C8ACD0
{
    RingSlot_140C8AC10* pData;
    unsigned long long nCapacity;
};

void sub_00000001400866D0(Pool140C8ACD0* pArray, long long nCapacity);   // 0x00000001400866D0

struct Ring_140C8AC10
{
    void* pUnknown;
    Pool140C8ACD0 tSlots;
    unsigned char aUnk18[0x80 - 0x18];
    unsigned long long nCurrent;
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
};

// Return the current slot to the pool, reset it, and advance unless the ring is empty.
// 0x0000000140C8AC10
void sub_0000000140C8AC10(Ring_140C8AC10* pRing)
{
    AcquireSRWLockExclusive(&pRing->tLock);
    if (!pRing->tSlots.nCapacity)
        sub_00000001400866D0(&pRing->tSlots, 1);

    RingSlot_140C8AC10* pSlot = &pRing->tSlots.pData[pRing->nCurrent];
    sub_0000000140C792A0(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x5087A8, pSlot);
    pSlot->nState = 0;
    pSlot->Reset();

    if (pRing->nCurrent != pRing->nNext)
    {
        unsigned long long nIndex = 0;
        if (pRing->tSlots.nCapacity != 1)
            nIndex = (pRing->nCurrent + 1) % pRing->tSlots.nCapacity;
        pRing->nCurrent = nIndex;
    }
    ReleaseSRWLockExclusive(&pRing->tLock);
}
