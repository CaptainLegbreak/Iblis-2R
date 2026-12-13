extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Manager;
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0

struct SharedSlot_140C04170
{
    int nState;                                // +0x554408
    char pad0C[0x34];
    void* pObject;                             // +0x554440
    RefCount_0000000140847080* pRefCount;      // +0x554448
};

// Clears the manager's shared slot and drops the reference it held.
// 0x0000000140C04170
void sub_0000000140C04170()
{
    SharedSlot_140C04170* pSlot = (SharedSlot_140C04170*)((char*)sub_0000000140C062C0() + 0x554408);
    RefCount_0000000140847080* pCount = pSlot->pRefCount;
    pSlot->nState = 0;
    pSlot->pObject = 0;
    pSlot->pRefCount = 0;
    if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        pCount->Destroy();
        if (_InterlockedDecrement(&pCount->nWeaks) == 0)
            pCount->DeleteThis();
    }
}
