extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14053CBF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Element_14053CBF0
{
    void* pObject;                  // 0x00
    RefCount_14053CBF0* pRep;       // 0x08
    char aData10[0x10];          // 0x10

    ~Element_14053CBF0()
    {
        RefCount_14053CBF0* pCount = pRep;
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

// Destroys every 0x20-byte element in [pFirst, pLast), dropping each one's shared reference at 0x08.
// 0x000000014053CBF0
void sub_000000014053CBF0(Element_14053CBF0* pFirst, Element_14053CBF0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_14053CBF0();
    }
}
