extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140548580
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Element_140548580
{
    void* pObject;                          // 0x00
    RefCount_140548580* pRep;               // 0x08
    char aData10[0x08];                     // 0x10

    ~Element_140548580()
    {
        RefCount_140548580* pCount = pRep;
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

// Destroys every 0x18-byte element in [pFirst, pLast), dropping each one's shared reference at +0x8.
// 0x0000000140548580
void sub_0000000140548580(Element_140548580* pFirst, Element_140548580* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_140548580();
    }
}
