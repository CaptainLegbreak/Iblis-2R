extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_141459540
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_141459540
{
    void* pObject;                          // 0x00
    RefCount_141459540* pRep;               // 0x08

    ~SharedPtr_141459540()
    {
        RefCount_141459540* pCount = pRep;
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
// 0x0000000141459540
void sub_0000000141459540(SharedPtr_141459540* pFirst, SharedPtr_141459540* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~SharedPtr_141459540();
    }
}
