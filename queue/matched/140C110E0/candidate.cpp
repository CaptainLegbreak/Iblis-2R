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

struct RingSlot_140C110E0 : Slot
{
    unsigned char aUnk08[0x88 - 8];
    unsigned int nState;                    // 0x88
    unsigned int nUnknown;
};

struct EntryArray_0000000140C111A0
{
    RingSlot_140C110E0* pData;
    unsigned long long nCount;
};

void sub_00000001400657C0(EntryArray_0000000140C111A0* pArray, unsigned long long nCount);   // 0x00000001400657C0

struct Ring_140C110E0
{
    void* pUnknown;
    EntryArray_0000000140C111A0 tSlots;
    unsigned char aUnk18[0xB0 - 0x18];
    unsigned long long nCurrent;
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
};

// Return the current slot to the pool, reset it, and advance unless the ring is empty.
// 0x0000000140C110E0
void sub_0000000140C110E0(Ring_140C110E0* pRing)
{
    AcquireSRWLockExclusive(&pRing->tLock);
    if (!pRing->tSlots.nCount)
        sub_00000001400657C0(&pRing->tSlots, 1);

    RingSlot_140C110E0* pSlot = &pRing->tSlots.pData[pRing->nCurrent];
    sub_0000000140BFDD10(reinterpret_cast<char*>(((Manager*)sub_0000000140B8B7B0())) + 0x508778, pSlot);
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
