struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

class Slot_140C0F850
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

struct SlotArray_140C0F850
{
    Slot_140C0F850* pSlots;                      // +0x00
    unsigned long long nCount;              // +0x08
};

struct Owner_140C0F850
{
    unsigned char aUnknown00[0x08];
    SlotArray_140C0F850 tSlots;                      // +0x08
    unsigned char aUnknown18[0x70];
    unsigned long long nCurrent;            // +0x88
    unsigned long long nNext;               // +0x90
    _RTL_SRWLOCK tLock;                     // +0x98
};

struct MessageVector_140C18D50
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C18D50
};
struct Slot;
void sub_0000000140BFDD10(void*,Slot*);   // 0x0000000140BFDD10

// Under the lock: creates the slots on first use, hands the current slot back to the manager's pool, resets it, then
// moves the current index on (around the ring) unless it has caught up with the next one.
// 0x0000000140C0F850
void sub_0000000140C0F850(Owner_140C0F850* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tSlots.nCount == 0)
        ((MessageVector_140C18D50*)(&pOwner->tSlots))->Resize(1);
    Slot_140C0F850* pSlot = &pOwner->tSlots.pSlots[pOwner->nCurrent];
    sub_0000000140BFDD10((char*)((Manager*)sub_0000000140B8B7B0()) + 0x508778, (Slot*)pSlot);
    pSlot->nState = 0;
    pSlot->Reset();
    if (pOwner->nCurrent != pOwner->nNext)
        pOwner->nCurrent = pOwner->tSlots.nCount == 1 ? 0 : (pOwner->nCurrent + 1) % pOwner->tSlots.nCount;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
