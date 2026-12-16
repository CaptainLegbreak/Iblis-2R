struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

class Slot_140C87CB0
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

struct Owner_140C87CB0
{
    unsigned char aUnknown00[0x08];
    struct Slots
    {
        Slot_140C87CB0* pData;
        unsigned long long nCount;
        Slot_140C87CB0* begin() { return pData; }
        Slot_140C87CB0* end() { return pData + nCount; }
    } tSlots;                               // +0x08
    unsigned char aUnknown18[0xE8];
    void* pCurrent;                         // +0x100
    void* pNext;                            // +0x108
    _RTL_SRWLOCK tLock;                     // +0x110
    bool bDirty;                            // +0x118
};

// Clears the current entries and the dirty flag, then resets every slot to state 0, under the lock.
// 0x0000000140C87CB0
void sub_0000000140C87CB0(Owner_140C87CB0* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->pCurrent = nullptr;
    pOwner->pNext = nullptr;
    pOwner->bDirty = false;
    for (Slot_140C87CB0& tSlot : pOwner->tSlots)
    {
        tSlot.nState = 0;
        tSlot.Reset();
    }
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
