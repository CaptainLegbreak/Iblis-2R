
#include <intrin.h>

struct RefCount_1405A4B90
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

struct Target_1405A4B90
{
    char pad00[0x38];
    int n38;                                // 0x38
};

struct SharedPtr_1405A4B90
{
    Target_1405A4B90* pObject;
    RefCount_1405A4B90* pRep;

    __forceinline ~SharedPtr_1405A4B90()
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

struct WeakPtr_1405A4B90
{
    Target_1405A4B90* pObject;
    RefCount_1405A4B90* pRep;

    __forceinline SharedPtr_1405A4B90 Lock() const
    {
        SharedPtr_1405A4B90 tShared;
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

struct Owner_1405A4B90
{
    char pad00[0x40];
    WeakPtr_1405A4B90* pItems;              // 0x40
    unsigned long long nItems;              // 0x48
};

// Reads the first item's value at 0x38 through a locked reference; false when there are no items.
// 0x1405A4B90
bool sub_00000001405A4B90(Owner_1405A4B90* pThis, int nUnused, int* pOut)
{
    if (pThis->nItems > 0)
    {
        SharedPtr_1405A4B90 tItem = pThis->pItems[0].Lock();
        *pOut = tItem.pObject->n38;
        return true;
    }
    return false;
}
