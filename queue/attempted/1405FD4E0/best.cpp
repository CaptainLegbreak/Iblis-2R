extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1405FD4E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0C
};

struct Owner_1405FD4E0
{
    char aUnk00[0x40];                          // 0x00
    void* pObject;                              // 0x40
    RefCount_1405FD4E0* pRep;                   // 0x48

    bool IsAlive();
};

// 0x00000001405FD4E0
bool Owner_1405FD4E0::IsAlive()
{
    RefCount_1405FD4E0* pCounts = pRep;
    if (!pCounts)
        return false;
    long nCount;
    do
    {
        nCount = pCounts->nUses;
        if (nCount == 0)
            return false;
    } while (_InterlockedCompareExchange(&pCounts->nUses, nCount + 1, nCount) != nCount);
    bool bAlive = pObject != 0;
    if (_InterlockedExchangeAdd(&pCounts->nUses, -1) == 1)
    {
        pCounts->Destroy();
        long n = _InterlockedExchangeAdd(&pCounts->nWeaks, -1);
        if (n - 1 == 0)
            pCounts->DeleteThis();
    }
    return bAlive;
}
