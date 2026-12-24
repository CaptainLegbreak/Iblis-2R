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

struct RingSlot_140C11440 : Slot
{
    unsigned char aUnk08[0x80 - 8];
    unsigned int nState;                    // 0x80
    unsigned int nUnknown;
};

struct MessageVector_140065A10
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140065A10
    RingSlot_140C11440* pSlots;
    unsigned long long nCount;
};


struct Ring_140C11440
{
    void* pUnknown;
    MessageVector_140065A10 tSlots;
    unsigned char aUnk18[0xA8 - 0x18];
    unsigned long long nCurrent;
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
};

// Return the current slot to the pool, reset it, and advance unless the ring is empty.
// 0x0000000140C11440
void sub_0000000140C11440(Ring_140C11440* pRing)
{
    AcquireSRWLockExclusive(&pRing->tLock);
    if (!pRing->tSlots.nCount)
        (&pRing->tSlots)->Resize(1);

    RingSlot_140C11440* pSlot = &pRing->tSlots.pSlots[pRing->nCurrent];
    sub_0000000140BFDD10(reinterpret_cast<char*>(((Manager*)sub_0000000140B8B7B0())) + 0x5087A8, pSlot);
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
