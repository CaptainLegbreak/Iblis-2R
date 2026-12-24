struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

class Slot_140C0BAA0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reset();                   // +0x18
    unsigned char aUnknown08[0x28];
    int nState;                             // +0x30
    unsigned char aUnknown34[0x4];
};

struct Array_1400651A0
{
    void Resize(unsigned long long nNewSize);   // 0x00000001400651A0
    Slot_140C0BAA0* pSlots;                      // +0x00
    unsigned long long nCount;              // +0x08
};

struct Owner_140C0B9E0
{
    unsigned char aUnknown00[0x08];
    Array_1400651A0 tSlots;                      // +0x08
    unsigned char aUnknown18[0x238];
    unsigned long long nCurrent;            // +0x250
    unsigned long long nNext;               // +0x258
    _RTL_SRWLOCK tLock;                     // +0x260
};

struct Slot;
void sub_0000000140BFDD10(void*,Slot*);   // 0x0000000140BFDD10

// Under the lock: creates the slots on first use, hands the current slot back to the manager's pool, resets it, then
// moves the current index on (around the ring) unless it has caught up with the next one.
// 0x0000000140C0B9E0
void sub_0000000140C0B9E0(Owner_140C0B9E0* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tSlots.nCount == 0)
        (&pOwner->tSlots)->Resize(10);
    Slot_140C0BAA0* pSlot = &pOwner->tSlots.pSlots[pOwner->nCurrent];
    sub_0000000140BFDD10((char*)((Manager*)sub_0000000140B8B7B0()) + 0x508778, (Slot*)pSlot);
    pSlot->nState = 0;
    pSlot->Reset();
    if (pOwner->nCurrent != pOwner->nNext)
        pOwner->nCurrent = pOwner->tSlots.nCount == 1 ? 0 : (pOwner->nCurrent + 1) % pOwner->tSlots.nCount;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
