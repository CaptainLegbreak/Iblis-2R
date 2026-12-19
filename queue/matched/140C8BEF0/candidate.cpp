struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Manager;
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0

class Slot_140C8BFB0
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

struct Array_140C8BFB0
{
    Slot_140C8BFB0* pData;                      // +0x00
    unsigned long long nCapacity;              // +0x08
};

struct Owner_140C8BEF0
{
    unsigned char aUnknown00[0x08];
    Array_140C8BFB0 tSlots;                      // +0x08
    unsigned char aUnknown18[0x78];
    unsigned long long nCurrent;            // +0x90
    unsigned long long nNext;               // +0x98
    _RTL_SRWLOCK tLock;                     // +0xA0
};

void sub_00000001404E9500(Array_140C8BFB0* pData, unsigned long long nCapacity);   // 0x00000001404E9500
void sub_0000000140C792A0(void* pPool, Slot_140C8BFB0* pSlot);   // 0x0000000140C792A0

// Under the lock: creates the slots on first use, hands the current slot back to the manager's pool, resets it, then
// moves the current index on (around the ring) unless it has caught up with the next one.
// 0x0000000140C8BEF0
void sub_0000000140C8BEF0(Owner_140C8BEF0* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tSlots.nCapacity == 0)
        sub_00000001404E9500(&pOwner->tSlots, 2);
    Slot_140C8BFB0* pSlot = &pOwner->tSlots.pData[pOwner->nCurrent];
    sub_0000000140C792A0((char*)sub_0000000140C062C0() + 0x5087A8, pSlot);
    pSlot->nState = 0;
    pSlot->Reset();
    if (pOwner->nCurrent != pOwner->nNext)
        pOwner->nCurrent = pOwner->tSlots.nCapacity == 1 ? 0 : (pOwner->nCurrent + 1) % pOwner->tSlots.nCapacity;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
