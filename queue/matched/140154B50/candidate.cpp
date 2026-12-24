extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140154B50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;               // 0x08
    long volatile nWeaks;              // 0x0C
};

struct Holder_140154B50
{
    void* pUnused;                     // 0x00
    RefCount_140154B50* pRep;          // 0x08
};

// Releases the shared pointer's reference held by a context.
// 0x0000000140154B50
void sub_0000000140154B50(void* pUnused, Holder_140154B50* pHolder)
{
    RefCount_140154B50* pRep = pHolder->pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}
