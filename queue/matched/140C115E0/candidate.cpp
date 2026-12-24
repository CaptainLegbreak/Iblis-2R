// Ported by tools/clone_port.py from the verified 0x0000000140C0D070 (sub_0000000140C0D070): the same code once relocations are masked.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

class Slot_140C0D070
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

struct Pool140C0D130
{
    Slot_140C0D070* pData;                      // +0x00
    unsigned long long nCapacity;              // +0x08
};

struct Owner_140C0D070
{
    unsigned char aUnknown00[0x08];
    Pool140C0D130 tSlots;                      // +0x08
    unsigned char aUnknown18[0x1C8];
    unsigned long long nCurrent;            // +0x1E0
    unsigned long long nNext;               // +0x1E8
    _RTL_SRWLOCK tLock;                     // +0x1F0
};

void Resize(Pool140C0D130* pData, long long nCapacity);   // 0x00000001406207E0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
void sub_0000000140BFDD10(void* pPool, Slot_140C0D070* pSlot);   // 0x0000000140BFDD10
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// Under the lock: creates the slots on first use, hands the current slot back to the manager's pool, resets it, then
// moves the current index on (around the ring) unless it has caught up with the next one.
// 0x0000000140C115E0
void sub_0000000140C115E0(Owner_140C0D070* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tSlots.nCapacity == 0)
        Resize(&pOwner->tSlots, 8);
    Slot_140C0D070* pSlot = &pOwner->tSlots.pData[pOwner->nCurrent];
    sub_0000000140BFDD10((char*)((Manager*)sub_0000000140B8B7B0()) + 0x5087A8, pSlot);
    pSlot->nState = 0;
    pSlot->Reset();
    if (pOwner->nCurrent != pOwner->nNext)
        pOwner->nCurrent = pOwner->tSlots.nCapacity == 1 ? 0 : (pOwner->nCurrent + 1) % pOwner->tSlots.nCapacity;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
