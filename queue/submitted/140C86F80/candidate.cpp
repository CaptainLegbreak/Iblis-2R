struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Manager;
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0

class Slot_140C87040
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

struct SlotArray_140C87040
{
    Slot_140C87040* pSlots;                      // +0x00
    unsigned long long nCount;              // +0x08
};

struct Owner_140C86F80
{
    unsigned char aUnknown00[0x08];
    SlotArray_140C87040 tSlots;                      // +0x08
    unsigned char aUnknown18[0x238];
    unsigned long long nCurrent;            // +0x250
    unsigned long long nNext;               // +0x258
    _RTL_SRWLOCK tLock;                     // +0x260
};

void sub_000000014006A3D0(SlotArray_140C87040* pSlots, unsigned long long nCount);   // 0x000000014006A3D0
void sub_0000000140C792A0(void* pPool, Slot_140C87040* pSlot);   // 0x0000000140C792A0

// Under the lock: creates the slots on first use, hands the current slot back to the manager's pool, resets it, then
// moves the current index on (around the ring) unless it has caught up with the next one.
// 0x0000000140C86F80
void sub_0000000140C86F80(Owner_140C86F80* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tSlots.nCount == 0)
        sub_000000014006A3D0(&pOwner->tSlots, 10);
    Slot_140C87040* pSlot = &pOwner->tSlots.pSlots[pOwner->nCurrent];
    sub_0000000140C792A0((char*)sub_0000000140C062C0() + 0x5087A8, pSlot);
    pSlot->nState = 0;
    pSlot->Reset();
    if (pOwner->nCurrent != pOwner->nNext)
        pOwner->nCurrent = pOwner->tSlots.nCount == 1 ? 0 : (pOwner->nCurrent + 1) % pOwner->tSlots.nCount;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
