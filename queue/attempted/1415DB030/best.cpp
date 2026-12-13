// At exit: drops the global shared pointer's reference: destroys the object when the last use goes, and the
// control block when the last weak reference goes.
extern "C" long _InterlockedDecrement(long volatile* pValue);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1415DB030
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();      // 0x10
    virtual void DeleteThis();   // 0x18
    long nUses;                  // 0x08
    long nWeaks;                 // 0x0C
};

extern RefCount_1415DB030* g_0000000142622090;   // 0x0000000142622090

// 0x00000001415DB030
void sub_00000001415DB030()
{
    RefCount_1415DB030* pRep = g_0000000142622090;
    if (pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            if (_InterlockedDecrement(&pRep->nWeaks) == 0)
                pRep->DeleteThis();
        }
    }
}
