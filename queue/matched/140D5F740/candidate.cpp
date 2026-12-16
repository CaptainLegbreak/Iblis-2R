extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140D5F740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct WeakPtr_140D5F740
{
    void* pObject;                          // 0x00
    RefCount_140D5F740* pRep;               // 0x08

    WeakPtr_140D5F740& operator=(const WeakPtr_140D5F740& other)
    {
        RefCount_140D5F740* pNew = other.pRep;
        void* pNewObject = other.pObject;
        if (pNew)
            _InterlockedExchangeAdd(&pNew->nWeaks, 1);
        pObject = pNewObject;
        RefCount_140D5F740* pOld = pRep;
        pRep = pNew;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
        return *this;
    }
};

// Copies the weak references [pFirst, pLast) over pDest and returns the end of the copied range.
// 0x0000000140D5F740
WeakPtr_140D5F740* sub_0000000140D5F740(const WeakPtr_140D5F740* pFirst, const WeakPtr_140D5F740* pLast, WeakPtr_140D5F740* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
