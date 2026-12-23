struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Manager;
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

class Slot_140C8A2E0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reset();                   // +0x18
    unsigned char aUnknown08[0x60];
    int nState;                             // +0x68
    unsigned char aUnknown6C[0x4];
};

struct SlotArray_140C8A2E0
{
    Slot_140C8A2E0* pSlots;                      // +0x00
    unsigned long long nCount;              // +0x08
};

struct Owner_140C8A2E0
{
    unsigned char aUnknown00[0x08];
    SlotArray_140C8A2E0 tSlots;                      // +0x08
    unsigned char aUnknown18[0x78];
    unsigned long long nCurrent;            // +0x90
    unsigned long long nNext;               // +0x98
    _RTL_SRWLOCK tLock;                     // +0xA0
};

struct MessageVector_1400F8B60
{
    void Resize(unsigned long long nNewSize);   // 0x00000001400F8B60
};
struct Slot;
void sub_0000000140C792A0(void*,Slot*);   // 0x0000000140C792A0

// Under the lock: creates the slots on first use, hands the current slot back to the manager's pool, resets it, then
// moves the current index on (around the ring) unless it has caught up with the next one.
// 0x0000000140C8A2E0
void sub_0000000140C8A2E0(Owner_140C8A2E0* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tSlots.nCount == 0)
        ((MessageVector_1400F8B60*)(&pOwner->tSlots))->Resize(1);
    Slot_140C8A2E0* pSlot = &pOwner->tSlots.pSlots[pOwner->nCurrent];
    sub_0000000140C792A0((char*)((Manager*)sub_0000000140C062C0()) + 0x5087A8, (Slot*)pSlot);
    pSlot->nState = 0;
    pSlot->Reset();
    if (pOwner->nCurrent != pOwner->nNext)
        pOwner->nCurrent = pOwner->tSlots.nCount == 1 ? 0 : (pOwner->nCurrent + 1) % pOwner->tSlots.nCount;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
