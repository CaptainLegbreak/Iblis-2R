extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1405B7050
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Element_1405B7050
{
    void* pObject;                          // 0x00
    RefCount_1405B7050* pRep;               // 0x08
    char aData10[0x08];                     // 0x10

    ~Element_1405B7050()
    {
        RefCount_1405B7050* pCount = pRep;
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
// 0x00000001405B7050
void sub_00000001405B7050(Element_1405B7050* pFirst, Element_1405B7050* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_1405B7050();
    }
}
