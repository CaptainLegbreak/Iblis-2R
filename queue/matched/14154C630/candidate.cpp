extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_000000014154C630
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;               // 0x08
    long volatile nWeaks;              // 0x0C
};

extern RefCount_000000014154C630* g_0000000141DCE1E0;   // 0x0000000141DCE1E0

// Releases a global shared pointer's reference at exit.
// 0x000000014154C630
void sub_000000014154C630()
{
    RefCount_000000014154C630* pRep = g_0000000141DCE1E0;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}
