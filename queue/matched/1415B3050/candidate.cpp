extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_00000001415B3050
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;               // 0x08
    long volatile nWeaks;              // 0x0C
};

extern RefCount_00000001415B3050* g_0000000141E15420;   // 0x0000000141E15420

// Releases a global shared pointer's reference at exit.
// 0x00000001415B3050
void sub_00000001415B3050()
{
    RefCount_00000001415B3050* pRep = g_0000000141E15420;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}
