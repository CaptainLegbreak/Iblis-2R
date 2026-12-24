extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1413CAF00
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_1413CAF00
{
    void* pObject;                          // 0x00
    RefCount_1413CAF00* pRep;               // 0x08

    ~SharedPtr_1413CAF00()
    {
        RefCount_1413CAF00* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                    pCount->DeleteThis();
            }
        }
    }
};

// Destroys every shared pointer in [pFirst, pLast).
// 0x00000001413CAF00
void sub_00000001413CAF00(SharedPtr_1413CAF00* pFirst, SharedPtr_1413CAF00* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~SharedPtr_1413CAF00();
    }
}
