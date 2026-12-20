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

    SharedPtr_140548190& operator=(SharedPtr_140548190&& tOther)
    {
        void* pNewObject = tOther.pObject;
        RefCount_140548190* pNewRep = tOther.pRep;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
        pObject = pNewObject;
        RefCount_140548190* pOld = pRep;
        pRep = pNewRep;
        if (pOld)
        {
            if (_InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
            {
                pOld->Destroy();
                if (_InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
                    pOld->DeleteThis();
            }
        }
        return *this;
    }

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

void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

struct Owner_140955D40
{
    char pad000[0x168];
    SharedPtr_140548190* pItems;            // 0x168
    unsigned long long nCount;              // 0x170

    void Remove(SharedPtr_140548190 tItem);
};

// Removes the entry that shares tItem's object (the later ones move down one place), then drops tItem.
// 0x0000000140955D40
void Owner_140955D40::Remove(SharedPtr_140548190 tItem)
{
    SharedPtr_140548190* pEnd = pItems + nCount;
    SharedPtr_140548190* pFound = pItems;
    for (; pFound != pEnd; ++pFound)
    {
        if (pFound->pObject == tItem.pObject)
            break;
    }
    if (pFound != pEnd)
    {
        SharedPtr_140548190* pOut = pFound;
        for (SharedPtr_140548190* pNext = pFound + 1; pNext != pEnd; ++pNext, ++pOut)
            *pOut = static_cast<SharedPtr_140548190&&>(*pNext);
        sub_0000000140548190(pOut, pItems + nCount);
        --nCount;
    }
}
