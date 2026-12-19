struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Manager;
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0

class Slot_140C89F20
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

struct Pool140C89FE0
{
    Slot_140C89F20* pData;                      // +0x00
    unsigned long long nCapacity;              // +0x08
};

struct Owner_140C89F20
{
    unsigned char aUnknown00[0x08];
    Pool140C89FE0 tSlots;                      // +0x08
    unsigned char aUnknown18[0x70];
    unsigned long long nCurrent;            // +0x88
    unsigned long long nNext;               // +0x90
    _RTL_SRWLOCK tLock;                     // +0x98
};

void sub_0000000140C94090(Pool140C89FE0* pData, long long nCapacity);   // 0x0000000140C94090
void sub_0000000140C792A0(void* pPool, Slot_140C89F20* pSlot);   // 0x0000000140C792A0

// Under the lock: creates the slots on first use, hands the current slot back to the manager's pool, resets it, then
// moves the current index on (around the ring) unless it has caught up with the next one.
// 0x0000000140C89F20
void sub_0000000140C89F20(Owner_140C89F20* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tSlots.nCapacity == 0)
        sub_0000000140C94090(&pOwner->tSlots, 1);
    Slot_140C89F20* pSlot = &pOwner->tSlots.pData[pOwner->nCurrent];
    sub_0000000140C792A0((char*)sub_0000000140C062C0() + 0x5087A8, pSlot);
    pSlot->nState = 0;
    pSlot->Reset();
    if (pOwner->nCurrent != pOwner->nNext)
        pOwner->nCurrent = pOwner->tSlots.nCapacity == 1 ? 0 : (pOwner->nCurrent + 1) % pOwner->tSlots.nCapacity;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
