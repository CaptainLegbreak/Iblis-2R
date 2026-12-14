extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

struct RefCount_1415084B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;     // 0x08
    long nWeaks;    // 0x0C
};

struct WeakPtr_1415084B0
{
    char pad00[0x10];
    void* pObject;                  // 0x10
    RefCount_1415084B0* pRep;       // 0x18
};

// Whether the weakly held object is gone: locks it (failing when no strong reference is left), checks the pointer,
// then drops the temporary strong reference.
// 0x00000001415084B0
bool sub_00000001415084B0(WeakPtr_1415084B0* pWeak)
{
    RefCount_1415084B0* pRep = pWeak->pRep;
    if (!pRep)
        return true;
    long nCount;
    do
    {
        nCount = pRep->nUses;
        if (!nCount)
            return true;
    } while (_InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount) != nCount);
    bool bExpired = pWeak->pObject == nullptr;
    if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long n = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (n - 1 == 0)
            pRep->DeleteThis();
    }
    return bExpired;
}
