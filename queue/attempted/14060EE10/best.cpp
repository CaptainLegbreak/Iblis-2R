extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_14060EE10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int n08;
    long volatile nRefs;                    // 0x0C
};

struct Item_14060EE10
{
    unsigned long long n00;                 // 0x00
    Shared_14060EE10* pShared;              // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    double f20;                             // 0x20
    int n28;                                // 0x28
    unsigned char b2C;                      // 0x2C

    Item_14060EE10& operator=(const Item_14060EE10& tOther)
    {
        unsigned long long nNew = tOther.n00;
        Shared_14060EE10* pNew = tOther.pShared;
        if (pNew)
            _InterlockedExchangeAdd(&pNew->nRefs, 1);
        n00 = nNew;
        Shared_14060EE10* pOld = pShared;
        pShared = pNew;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
            pOld->Destroy();
        n10 = tOther.n10;
        n18 = tOther.n18;
        f20 = tOther.f20;
        n28 = tOther.n28;
        b2C = tOther.b2C;
        return *this;
    }
};

// Copies [pFirst, pLast) over pDest by assignment and returns the end of the destination.
// 0x000000014060EE10
Item_14060EE10* sub_000000014060EE10(const Item_14060EE10* pFirst, const Item_14060EE10* pLast, Item_14060EE10* pDest)
{
    while (pFirst != pLast)
        *pDest++ = *pFirst++;
    return pDest;
}
