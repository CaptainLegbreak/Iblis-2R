struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Manager;
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

class Slot_140C899B0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reset();                   // +0x18
    unsigned char aUnknown08[0x58];
    int nState;                             // +0x60
    unsigned char aUnknown64[0x4];
};

struct MessageVector_140C93E30
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C93E30
    Slot_140C899B0* pData;                      // +0x00
    unsigned long long nCapacity;              // +0x08
};

struct Owner_140C899B0
{
    unsigned char aUnknown00[0x08];
    MessageVector_140C93E30 tSlots;                      // +0x08
    unsigned char aUnknown18[0x348];
    unsigned long long nCurrent;            // +0x360
    unsigned long long nNext;               // +0x368
    _RTL_SRWLOCK tLock;                     // +0x370
};

struct Slot;
void sub_0000000140C792A0(void*,Slot*);   // 0x0000000140C792A0

// Under the lock: creates the slots on first use, hands the current slot back to the manager's pool, resets it, then
// moves the current index on (around the ring) unless it has caught up with the next one.
// 0x0000000140C899B0
void sub_0000000140C899B0(Owner_140C899B0* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tSlots.nCapacity == 0)
        (&pOwner->tSlots)->Resize(8);
    Slot_140C899B0* pSlot = &pOwner->tSlots.pData[pOwner->nCurrent];
    sub_0000000140C792A0((char*)((Manager*)sub_0000000140C062C0()) + 0x5087A8, (Slot*)pSlot);
    pSlot->nState = 0;
    pSlot->Reset();
    if (pOwner->nCurrent != pOwner->nNext)
        pOwner->nCurrent = pOwner->tSlots.nCapacity == 1 ? 0 : (pOwner->nCurrent + 1) % pOwner->tSlots.nCapacity;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
