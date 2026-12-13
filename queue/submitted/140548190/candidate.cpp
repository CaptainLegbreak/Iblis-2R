extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140548190
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_140548190
{
    void* pObject;                          // 0x00
    RefCount_140548190* pRep;               // 0x08

    ~SharedPtr_140548190()
    {
        RefCount_140548190* pCount = pRep;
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
// 0x0000000140548190
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~SharedPtr_140548190();
    }
}
