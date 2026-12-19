extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
extern "C" long _InterlockedCompareExchange(long volatile* pValue, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_140613B80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    __forceinline bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Target_140613B80
{
    char pad00[0x38];
    int n38;                                // 0x38
};

struct SharedPtr_140613B80
{
    Target_140613B80* pObject;
    RefCount_140613B80* pRep;

    __forceinline ~SharedPtr_140613B80()
    {
        if (pRep)
        {
            if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
            {
                pRep->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRep->DeleteThis();
            }
        }
    }
};

struct WeakPtr_140613B80
{
    Target_140613B80* pObject;
    RefCount_140613B80* pRep;

    __forceinline SharedPtr_140613B80 Lock() const
    {
        SharedPtr_140613B80 tShared;
        tShared.pRep = pRep;
        tShared.pObject = pObject;
        if (pRep)
        {
            if (!pRep->IncrefNz())
                tShared.pObject = nullptr;
        }
        return tShared;
    }
};

struct Owner_140613B80
{
    char pad00[0x40];
    WeakPtr_140613B80* pItems;              // 0x40
    unsigned long long nItems;              // 0x48
};

// Reads the first item's value at 0x38 through a locked reference; false when there are no items.
// 0x140613B80
bool sub_0000000140613B80(Owner_140613B80* pThis, int nUnused, int* pOut)
{
    if (pThis->nItems > 0)
    {
        SharedPtr_140613B80 tItem = pThis->pItems[0].Lock();
        *pOut = tItem.pObject->n38;
        return true;
    }
    return false;
}
