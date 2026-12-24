extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140CDB4E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct WeakPtr_140CDB4E0
{
    void* pObject;                          // 0x00
    RefCount_140CDB4E0* pRep;               // 0x08

    WeakPtr_140CDB4E0& operator=(const WeakPtr_140CDB4E0& other)
    {
        RefCount_140CDB4E0* pNew = other.pRep;
        void* pNewObject = other.pObject;
        if (pNew)
            _InterlockedExchangeAdd(&pNew->nWeaks, 1);
        pObject = pNewObject;
        RefCount_140CDB4E0* pOld = pRep;
        pRep = pNew;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
        return *this;
    }
};

// Copies the weak references [pFirst, pLast) over pDest and returns the end of the copied range.
// 0x0000000140CDB4E0
WeakPtr_140CDB4E0* sub_0000000140CDB4E0(const WeakPtr_140CDB4E0* pFirst, const WeakPtr_140CDB4E0* pLast, WeakPtr_140CDB4E0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}
