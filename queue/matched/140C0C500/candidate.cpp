struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

class Slot_140C0C5C0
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

struct Vector_140C17490
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C17490
    Slot_140C0C5C0* pSlots;                       // +0x00
    unsigned long long nCount;              // +0x08
};

struct Owner_140C0C500
{
    unsigned char aUnknown00[0x08];
    Vector_140C17490 tSlots;                      // +0x08
    unsigned char aUnknown18[0xE8];
    unsigned long long nCurrent;            // +0x100
    unsigned long long nNext;               // +0x108
    _RTL_SRWLOCK tLock;                     // +0x110
};

struct Slot;
void sub_0000000140BFDD10(void*,Slot*);   // 0x0000000140BFDD10

// Under the lock: creates the slots on first use, hands the current slot back to the manager's pool, resets it, then
// moves the current index on (around the ring) unless it has caught up with the next one.
// 0x0000000140C0C500
void sub_0000000140C0C500(Owner_140C0C500* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tSlots.nCount == 0)
        (&pOwner->tSlots)->Resize(2);
    Slot_140C0C5C0* pSlot = &pOwner->tSlots.pSlots[pOwner->nCurrent];
    sub_0000000140BFDD10((char*)((Manager*)sub_0000000140B8B7B0()) + 0x508778, (Slot*)pSlot);
    pSlot->nState = 0;
    pSlot->Reset();
    if (pOwner->nCurrent != pOwner->nNext)
        pOwner->nCurrent = pOwner->tSlots.nCount == 1 ? 0 : (pOwner->nCurrent + 1) % pOwner->tSlots.nCount;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
