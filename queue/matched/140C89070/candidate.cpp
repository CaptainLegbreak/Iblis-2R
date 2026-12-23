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

struct RingSlot_140C89070 : Slot
{
    unsigned char aUnk08[0x48 - 8];
    unsigned int nState;                    // 0x48
    unsigned int nUnknown;
};

struct Vector_0000000140144AE0
{
    void sub_00000001401449B0(unsigned long long nNewSize);   // 0x00000001401449B0
    RingSlot_140C89070* pData;
    unsigned long long nCount;
};


struct Ring_140C89070
{
    void* pUnknown;
    Vector_0000000140144AE0 tSlots;
    unsigned char aUnk18[0x160 - 0x18];
    unsigned long long nCurrent;
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
};

// Return the current slot to the pool, reset it, and advance unless the ring is empty.
// 0x0000000140C89070
void sub_0000000140C89070(Ring_140C89070* pRing)
{
    AcquireSRWLockExclusive(&pRing->tLock);
    if (!pRing->tSlots.nCount)
        (&pRing->tSlots)->sub_00000001401449B0(4);

    RingSlot_140C89070* pSlot = &pRing->tSlots.pData[pRing->nCurrent];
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
