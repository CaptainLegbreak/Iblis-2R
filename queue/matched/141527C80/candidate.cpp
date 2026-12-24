extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_0000000141527C80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;               // 0x08
    long volatile nWeaks;              // 0x0C
};

extern RefCount_0000000141527C80* g_0000000141D39D40;   // 0x0000000141D39D40

// Releases a global shared pointer's reference at exit.
// 0x0000000141527C80
void sub_0000000141527C80()
{
    RefCount_0000000141527C80* pRep = g_0000000141D39D40;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}
